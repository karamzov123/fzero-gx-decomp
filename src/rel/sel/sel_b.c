#include "minmax.h"
#include "game/emb_projection.h"
#include "game/main_rel/car_types.h"
#include "game/main_rel/car_types.h"
#include "game/game_progress.h"
#include "dolphin/gx/GXStruct.h"
#include "game/rob.h"
#include "game/sel_car.h"
#include "game/machine_record.h"
#include "rel/main_rel/course_background.h"
#include "game/save_data.h"
#include "game/pad_state.h"
#include "game/light.h"
#include "game/name_tables.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/machine_display.h"
#include "version.h"

/* Image ids of the F-ZERO emblem icons: GFZJ01 numbers them one lower than the other releases. */
#define SEL_ICON(id) VERSION_SELECT(id, id, (id) - 1)
/* The one icon GFZJ01 moved: it sits at the end of the numbering and every id above it moved down. */
#define SEL_ICON_MOVED(id, jpn) VERSION_SELECT(id, id, jpn)

/* A value only the PAL release changes; GFZJ01 keeps the USA value (where it differs, the code says
   VERSION_SELECT or tests VERSION_JPN). */
#if VERSION == VERSION_PAL
#define SEL_PAL(usa, pal) (pal)
#else
#define SEL_PAL(usa, pal) (usa)
#endif
#include "types.h"
#include "game/render_view.h"
#include "rel/main_rel/part_display.h"
#include "ppc_intrinsics.h"
#include "rel/sel/globals.h"
#include "rel/customize/toolkit_render.h"
/* sel.h without the objects this TU defines */

#include "types.h"
#include "rel/sel/globals.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sel_static_api.h"
#include "game/language.h"
#include "game/car_id.h"

extern u32 sel_disp_event;

typedef struct {
    s16 id;  // 11 loads, 4 stores
    u8 pad_2[0x2];
    u32 flags;  // 19 loads, 0 stores
} SelCarMapCell;
extern SelCarMapCell sel_car_map[6][19];

extern u32 sel_next_screen;

extern MachineRecord sel_custom_car_records[9];

extern s16 sel_fade_frames;

extern u32 sel_screen_frame_counter;

extern u8 sel_record_course_id;
#include "rel/sel/slot_kind.h"

extern s16 sel_car_map_col_num;

extern s16 sel_car_map_row_num;

extern MachineParts sel_custom_car_models[9];

extern u8 name_entry_pages_japanese[0xA0];

extern u16 sel_course_decide_frames;


extern u8 sel_max_car_num;

extern u8 sel_str_file_sel[0x20];

extern Rob sel_pilots[4];

extern Rob sel_partner_robs[4][2];

extern RenderView sel_rob_views[4];

extern s16 sel_config_car_lod;

extern u8 sel_is_slot_a_garage_loaded;

typedef struct {
    u8 is_slot_b_loaded;  // 2 loads, 2 stores
    u8 pad_1[0xF];
} SelGarageLoadedFlags;
extern SelGarageLoadedFlags sel_garage_loaded_flags;

extern RenderView sel_car_views[4];

extern s8 sel_is_course_selectable[0x70];

typedef struct {
    u32 flags;  // 4 loads, 1 stores
    u8 pad_4[0xC];
} SelAfterMemcardFlags;
extern SelAfterMemcardFlags sel_after_memcard_flags;

extern void *sel_main_event_manager;

extern u16 sel_course_enlarge_timer;

extern u8 sel_course_flash_timer;

extern s16 sel_default_cars;

extern s16 sel_default_car_ids[0x4];

extern s16 sel_car_color;

extern void *sel_cust_load_buffer;

extern u8 sel_game_data_load_started;

extern s16 sel_custom_car_lod;

extern u32 sel_game_data_loaded;


typedef struct {
    u32 event_id;  // 2 loads, 1 stores
    u8 pad_4[0x38];
} SelMemcardLoadEvent;
extern SelMemcardLoadEvent sel_memcard_load_event;


#include "font.h"
#include "rel/main_rel/globals.h"
#include "sofdec/sj.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/shadowmap.h"
#include "psvec.h"
#include "dolphin/types.h"
#include "rel/main_rel/font.h"
#include "runtime/va_list.h"
#include "game/vec3.h"
#include "game/pad.h"
#include "game/rand.h"



/* sel_disp_vs_player_num_menu */
struct SelMenuFrameView {
    u32 frame_count;
};
/* sel_disp_class_menu */
/* sel_disp_class_menu */
/* sel_disp_class_menu */
/* sel_disp_class_menu */
/* sel_disp_class_menu */
/* sel_disp_class_menu */
typedef struct {
    f64 serial;
} SelCardSerial;
/* sel_disp_class_menu */
/* sel_disp_class_menu */
struct SelAcEntry {
    u32 slot;
    u32 player;
    u32 can_join;
    u32 has_card;
    u32 has_entered;
    u8 pad_14[0x10];
    u16 participation_counts[6];
    u16 first_place_counts[6];
    u8 best_ranks[1];
};
/* sel_disp_class_menu */
typedef struct SelVaListState {
    signed char gpr;
    signed char fpr;
    unsigned short reserved;
    char *input_arg_area;
    char *reg_save_area;
} SelVaList[1];
typedef SelVaList Sig_parse_format_va_list;
/* sel_disp_class_menu */
/* sel_disp_class_menu */
/* sel_disp_time_attack_menu */
/* sel_disp_vs_debug_text */
/* sel_disp_vs_debug_text */
/* sel_disp_ac_mode_menu */
/* sel_disp_ac_mode_menu */
/* sel_disp_ac_mode_menu */
/* sel_disp_ac_mode_menu */
/* sel_disp_ac_mode_menu */
/* sel_disp_debug_course_select */
typedef struct CourseSelectPanel {
    u8 pad_0[0x8C];
    s16 cup;
    s16 cup_course;
    s16 course;
    u8 pad_92[0x12];
    u8 *items;
} CourseSelectPanel;
/* SelCourseDisp */
/* sel_disp_car_name_grid */
typedef struct SelNameGridCell {
    s16 id;
    u8 pad_2[0x2];
    u32 flags;
} SelNameGridCell;
/* sel_disp_car_map */
/* sel_disp_car_map */
/* sel_disp_car_map */
/* sel_disp_car_map */
/* sel_disp_car_map */
/* sel_disp_car_map */
struct SelMapCell { s16 id; u8 pad_2[2]; u32 flags; };
/* sel_disp_car_map */
struct SelMapRow { struct SelMapCell entry[19]; };
/* sel_disp_car_pilot_windows */
/* sel_disp_car_map_cells */
typedef struct {
    s16 id;
    u32 flags;
} SelCarMapDispCell;
/* sel_disp_car_map_cells */
/* sel_disp_car_map_cells_ac */
typedef struct {
    u32 serial_hi;
    u32 serial_lo;
} SelCardSerialAc;
/* sel_disp_car_cursors */
/* sel_disp_car_cursors */
typedef struct SelEntry {
    s16 id;
    u8 pad_2[2];
    u32 flags;
} SelEntry;
/* sel_disp_car_cursors */
typedef struct SelRow {
    SelEntry entry[19];
} SelRow;
/* sel_disp_car_cursors */
typedef struct SelSameCarGroup {
    s16 member[4];
    s16 machine;
    s16 count;
} SelSameCarGroup;
/* sel_disp_car_map_view */
typedef struct SelVec {
    f32 x, y, z;
} SelVec;
/* sel_disp_car_map_view */
/* sel_car_map_view_callback */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SelMtxMultArg;
/* sel_car_map_view_callback */
typedef struct SelLookAtVec {
    f32 x;
    f32 y;
    f32 z;
} SelLookAtVec;
/* sel_car_map_view_callback */
typedef struct {
    s16 id;
    u8 pad_2[2];
    u32 flags;
} SelCell;
/* sel_car_map_view_callback */
typedef struct {
    u8 pad_0[0x10];
    s16 state;
    u8 pad_12[0xA];
} SelTblEntry;
/* sel_car_map_view_callback */
typedef struct {
    u8 pad_0[0x14];
    SelTblEntry entries[4];
    u8 pad_84[0x10];
} SelTbl;
/* sel_disp_mode_menu */
struct SelModeIconTable { u32 a[36]; };
/* sel_disp_mode_menu */
struct SelSubmodeView { s16 submode; };
/* sel_disp_mode_menu */
struct SelLanguageView { u32 language; };
/* sel_disp_mode_menu */
struct SelFrameCountView { u32 frame_count; };
/* sel_disp_mode_menu */
struct SelModeIcon {
    s16 mode;
    s16 unread_halfword_02;
    u32 image;
    u32 image_lit;
    s16 icon_cell;
    s16 unread_halfword_0E;
};
/* sel_disp_mode_menu */
/* sel_disp_mode_menu */
/* sel_disp_course_cursor */
/* sel_disp_cup_menu */
/* sel_disp_ac_course_menu */
typedef struct { u8 minutes; u8 seconds; u16 ms; u8 car_id; u8 pad_5[3]; u8 balance; u8 stock_car; u16 max_speed; u8 unused_bytes[3]; u8 max_speed_car; u8 best_lap_car; u8 best_lap_minutes; u8 best_lap_seconds; u8 pad_13; u16 best_lap_ms; u8 pad_16[2]; u16 run_count; u8 pad_1a[6]; } SelAxCourseMenuRecord;
/* sel_disp_ac_course_menu */

/* sel_disp_course_model */
typedef struct { u8 pad[0x90]; s16 course; u16 pad92; u32 flags; } SelCourseModelView;
/* sel_disp_ac_entries */
struct SelAcEntryArgs {
    int slot;
    int player;
    u8 pad[4];
    int has_card;
    int has_entered;
    u8 pad2[0x0e];
    u16 unread_halfword;
    u16 participation_count_0;
    u8 pad3[0x16];
    u8 best_rank_0;
    u8 pad4[6];
    char name[17];
};
/* sel_disp_ac_ghost_choice */
/* sel_disp_left_right_arrows */
typedef struct {
    u16 held_buttons;
    u16 held_analog;
    u8 pad_4[0x4];
    u16 pressed_buttons;
    u8 pad_a[0x6];
    u16 repeat_buttons;
    u16 repeat_analog;
} SelPadButtons;
/* sel_disp_side_arrow */
/* sel_disp_car_view */
/* sel_disp_car_view */
typedef struct SelParam {
    s16 id;
    u8 pad_2[0xA];
    Car *cars;
    MachineParts *custom_cars;
    s16 lod;
    u8 pad_16[0x6];
    void *player_states;
    u8 pad_20[0x18];
    f32 cam_pos_and_intr[6];
    u32 bits[6];
} SelParam;
/* sel_disp_car_view_ac */
typedef struct {
    s16 idx;
    u8 pad_2[0xA];
    Car *cars;
    MachineParts *custom_cars;
    s16 lod;
    u8 pad_16[0x6];
    void *player_states;
    u8 pad_20[0x18];
    f32 cam_pos_x;
    f32 cam_pos_y;
    f32 cam_pos_z;
    f32 cam_intr_x;
    f32 cam_intr_y;
    f32 cam_intr_z;
    u32 flags[5];
    u16 link_index;
    u8 pad_66[2];
} SelCarDesc;
/* sel_disp_pilot_view_ac */
/* sel_pilot_view_callback_ac */
typedef struct {
    s16 angle;
    f32 dist;
    f32 pos_y;
    f32 intr_x;
    f32 intr_y;
} SelPilotViewCamera;
/* sel_window_cover_vertex_callback */
typedef struct { s16 x, y, w, h; } SelRect;
/* SelMagCardDataDisp */
typedef struct { u16 id; u16 pad2; void *a,*b; u32 padc; MachineParts *custom_cars; u8 pad14[0x24]; f32 cam_pos_x,cam_pos_y,cam_pos_z,cam_intr_x,cam_intr_y,cam_intr_z; u8 pad50[0x14]; u16 link_index; u16 pad66; } Config;
/* SelMagCardDataDisp */
struct SelCardDataRow {
    f32 value_width;
    const char *label;
    const char *format;
};
typedef struct SelCardDataRow Text;
/* sel_disp_magcard_data_row */
/* sel_disp_magcard_data_row */
/* sel_disp_magcard_data_row */
/* sel_disp_magcard_data_row */
/* sel_disp_ac_entry */
/* sel_fill_card_all_dialog */
/* sel_disp_card_all_dialog_panel */
typedef struct {
    s32 x;
    s32 y;
    s32 height;
    FontStateView *title;
    const char *message;
    u32 icon;
    u32 icon_y;
    s32 slide_timer;
    s32 choice_state;
} SelDialogPanel;

/* A message dialog: the side it slides in from, its title and up to two choice panels. sel_fill_card_all_dialog fills it by message. */
typedef struct SelectDialog {
    s32 side;
    const char *title;
    SelDialogPanel panels[2];
} SelectDialog;
/* sel_disp_card_all_dialog_panel */
/* sel_disp_card_all_panel_icon */
struct SelLanguageOffsets { s32 a[6]; };
/* sel_disp_record_password_panel */
/* sel_disp_car_cursors (renamed) */
typedef struct {
    u32 serial_hi;
    u32 serial_lo;
} SelCardSerialCursors;
/* sel_car_map_view_callback (renamed) */
typedef struct {
    u32 serial_hi;
    u32 serial_lo;
} SelCardSerialMapView;
/* sel_car_map_view_callback (renamed) */
typedef SelLookAtVec SelCarMapViewVec;
/* sel_car_map_view_callback (renamed) */
typedef struct {
    SelCell cells[19];
} SelCarMapViewRow;
/* sel_disp_ac_course_record (renamed) */
typedef struct {
    u8 minutes;
    u8 seconds;
    u16 ms;
    u8 car_id;
    u8 pad_5[3];
    u8 balance;
    u8 stock_car;
    u16 max_speed;
    u8 unused_bytes[3];
    u8 max_speed_car;
    u8 best_lap_car;
    u8 best_lap_minutes;
    u8 best_lap_seconds;
    u8 pad_13;
    u16 best_lap_ms;
    u8 pad_16[2];
    u16 run_count;
} SelAxCourseRecordView;
/* sel_disp_ac_course_record (renamed) */
/* sel_disp_challenger_common (renamed) */
typedef struct {
    s32 slot;
    s32 player;
    s32 can_join;
    s32 has_card;
    s32 has_entered;
    s32 has_selected_mode;
    s32 unread_word;
    u8 pad_1C[4];
    u16 unread_halfword_20;
    u16 unread_halfword_22;
    u16 participation_count_0;
    u16 participation_count_1;
    u16 participation_count_2;
    u16 participation_count_3;
    u16 participation_count_4;
    u16 participation_count_5;
    u8 pad_30[0xC];
    u8 best_rank_0;
    u8 best_rank_1;
    u8 best_rank_2;
    u8 best_rank_3;
    u8 best_rank_4;
    u8 best_rank_5;
    u8 pad_42;
    char name[0x10];
    u8 name_terminator;
} SelChallengerTestEntry;
/* sel_disp_challenger_common (renamed) */
/* sel_disp_challenger_entry (renamed) */
struct SelChallengerEntry {
    s32 slot;
    s32 player;
    s32 can_join;
    s32 has_card;
    s32 has_entered;
    s32 has_selected_mode;
    u8 pad_18[0xC];
    u16 participation_counts[6];
    u8 pad_30[0xC];
    u8 best_ranks[7];
    u8 name[1];
};
extern f32 mathutil_sin(s32);
extern int sel_count_controllers(void);
extern RenderView sel_car_map_view[1];
extern s32 memcard_enabled;
extern s16 sels_use_normal_car_map;
#include "game/mode.h"



#include "game/rep_memcard_tables.h"
#include "game/game_main.h"



extern void SelMagCardCheckDisp(void);
extern void SelMagCardBuyDisp(void);
extern void SelChallengerWaitDisp(void);
extern void SelMagCardSucceedDisp(void);
extern void stage_draw_select(u32, u32, u32, u32, u32, u32, f32);
extern void SelModeDisp(void);
extern s16 sel_get_screen_step(RaceSelect *self, s32 index);
extern u8 memcard_get_busy_slots(void);
extern int memcard_is_card_inserted(int index);
extern void *sels_get_emb_projection(u8 slot);
extern MachineRecord *game_get_machine_records_ptr(void);
extern int memcard_get_game_card_serial(SelCardSerial *);
extern void SelComDisp(void *task, f32 overwritten_float);
extern u32 game_progress_is_master_class_unlocked(void);
extern void SelChallengerStandbyDisp(void);
extern u32 game_progress_is_diamond_cup_unlocked(void);
extern u32 game_progress_is_ax_cup_unlocked(s32 for_grand_prix);
extern s32 game_progress_is_course_owned(u8);
extern int memcard_get_result(void);
extern s32 memcard_has_succeeded(void);
extern void memcard_forget_game_card(void);
extern void SelSinglecheckDisp(u32 overwritten_value, f32 overwritten_float);
extern void sprite_draw_rect_outline(GXColor color, f32 x, f32 y, f32 z, f32 width, f32 height, f32 thickness);
extern void sels_disp_menu_window(u32 x, u32 y, u32 full_width, u32 full_height, u32 flags, f32 z, f32 alpha);
extern void sel_disp_vs_debug_text(RaceSelect *select);
extern void sel_disp_ac_mode_menu(void);
extern void sel_disp_vs_player_num_menu(void);
extern void sel_disp_class_menu(void);
extern void sel_disp_time_attack_menu(void);
extern void sel_disp_mode_common(void);
extern void SelS_DispSpriteBG(void);
extern void sel_disp_mode_menu(void);
extern void sel_disp_mode_title(void);
extern char *sel_get_message(s16 row, s16 column);
extern void sels_disp_message_bar(void *);
extern void SelS_DispPolygonBG(void *context);
extern void sels_disp_button_guide(u32);
extern void sels_disp_time_left(void);
extern void sels_disp_ac_button_guide(u32 buttons, s32 alternate);
extern void sprite_draw_nine_slice(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
extern void sprite_draw_nine_slice_tiled(void *,u32,u32,u32,u32);
extern void sel_disp_ac_steering_wheel(s32 x_offset, s32 angle);
extern u16 bitmap_get_image_height(u32);
extern void sel_disp_car_map_ac(void);
extern void sel_disp_car_map(void);
extern void sel_disp_car_map_view(void);
extern void sel_disp_car_view_ac(void);
extern void sel_disp_pilot_view_ac(void);
extern void sel_disp_car_cardt(s32 value);
extern void sel_disp_car_cursors(void);
extern void sels_disp_ac_bg_objects(void);
extern void sels_disp_ac_card_icons(void);
extern void sels_disp_ac_card_lights(void);
extern void sel_disp_car_map_cells_ac(void);
extern void sel_disp_car_title(void);
extern void sel_disp_left_right_arrows(const RaceSelect *select, s32 y);
extern void sel_disp_opponent_wait_message(void);
extern void sels_disp_bottom_frame_1p(s32 draw_side_images, s32 alternate, s32 wide_sides, f32 farg0);
extern void sels_disp_car_name_translated(s16 x, s16 y, f32 scale_x, f32 scale_y, s32 type, s16 glyph, s16 id, s16 slot, s32 unavailable);
extern void sels_disp_car_weight(s16 player, s32 unavailable, s32 with_class);
#ifdef __MWERKS__
extern void sels_disp_car_ratings(s16 car, s16 player, s32 unavailable, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#else
extern void sels_disp_car_ratings(s32 car, s16 player, s32 unavailable, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#endif
extern int fade_is_fade_in(void);
extern f32 fade_get_progress(void);
extern void font_get_glyph_size(f32 *x, f32 *y);
extern void *car_get_name(s16 car, s16 language, void *name);
extern void sel_disp_car_name_grid(RaceSelect *select, f32 x, f32 y, f32 sx, f32 sy);
extern void sels_disp_bottom_clasps(void);
extern s16 sel_find_car_cell(s16 *col, s16 *row, s16 id, int mask);
extern void sel_disp_car_pilot_windows(void);
extern void sels_disp_pilot_name(s16 x, s16 y, s32 align, s16 car, s32 unavailable, f32 scale_x, f32 scale_y);
#ifdef __MWERKS__
extern void sels_disp_pilot_name_japanese_fit(s32, s16, s32, s16, s16, u32, s32, f32, f32);
#else
extern void sels_disp_pilot_name_japanese_fit(s16, s16, s32, s16, s16, u32, s32, f32, f32);
#endif
extern void sel_disp_pilot_view(void);
extern void sel_disp_player_windows(void);
extern u8 sels_get_player_order(u8 player);
extern void sel_disp_player_window_covers(s16 player, u8 window);
extern void sel_disp_player_window_car(s16 player, u8 window, s32 unavailable);
extern void sel_disp_player_window_pilots(void);
extern void sel_disp_car_view(void);
extern void sel_disp_car_map_cells(void);
extern void sels_disp_polygon_bg_reduced(void* mode);
extern void sel_disp_player_window_numbers(void);
extern void sprite_draw_tiled(FontDrawPacket *, f32, f32);
extern u8 sel_half_size_views[0x18];
extern s32 sel_car_map_view_callback(SelCarMapViewVec *grid_pos, f32 unused_value);
extern s32 sprite_add_pixels(const FontDrawPacket *, u32, u16, u16, void *);
extern void sprite_set_cell_grid(s16, s16, s16, s16, s16, s16);
extern void sprite_set_cell(FontDrawPacket *, u32, s16, s16);
extern void sprite_draw_text_in_frame(u8 *color, const char *id, f32 x, f32 y, f32 z, f32 s, f32 t);
extern void sel_disp_ac_entry(struct SelAcEntry *entry);
extern void sel_disp_side_arrow(s32 x, s32 y, f32 t, s32 flag);
extern void sel_noise_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices);
extern s32 sel_pilot_view_callback(s16 *id);
extern void sprite_add_mask(void *);
extern void sprite_use_mask(void *obj);
extern s32 sel_pilot_view_callback_ac(s16 *id);
extern f32 sprite_get_wide_x(s32 value);
extern f32 sprite_get_wide_width(s32 value);
extern void sel_window_cover_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices);
extern void sel_circle_cover_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices);
extern void sel_disp_challenger_common(void);
#ifdef __MWERKS__
extern s32 vsprintf(void *s, const void *format, void *args);
#else
extern int vsprintf(char *buf, const char *format, va_list args);
#endif
extern void font_print_fit_width(f32, FontStateView *);
extern u8 link_get_own_index(void);
extern u8 ax_get_course_index(u8 value);
extern char *ordinal_get_suffix(u32 number); /* ordinal suffix of a number: font.c ordinal_lookup_suffix reads it as u32 */
extern void sprite_draw_rank_icon(void *packet, u8 idx);
extern void font_printf_fit_width(f32 x, const char *format, ...);
extern int sel_get_card_all_page(int state, int use_second_page, int is_available);
extern void sel_disp_card_all_heading(const char *text);
extern void sel_disp_card_all_frame(void);
extern void sel_disp_card_all_dialog(s32 page, u32 slide_timer, s32 is_sliding_out, f32 alpha);
extern void sel_disp_card_all_magcard_choice(s32 a, s32 b, s32 c);
extern void sel_disp_card_all_message_box(s32 page, s32 slide_timer, s32 unused_value);
extern void sel_disp_card_all_memcard_status(void);
extern void sel_disp_card_all_magcard_choice_boxes(u32 x_offset, u32 choice_flags, f32 alpha);
extern void sprite_draw_frame(void *color, f32 a, f32 b, f32 c, f32 d, f32 e);
extern u8 sel_is_challenger_standby_done(void);
extern MachineRecord *sels_get_machine_records(void);
extern void sprite_clear_wide_anchor(void);
extern void sprite_save_wide_anchor(void);
extern void sprite_restore_wide_anchor(void);
extern void sels_disp_cup_glow(u8 cup, u32 x, u32 y, u32 z, f32 size_scale);
extern void sels_disp_course_background(u8 course, int is_record, int is_story);
extern void sel_disp_record_navigation(s32 show);
extern void sprite_set_wide_anchor(u32 value);
extern void result_draw_title(s32 mode, u32 index);
extern void sel_disp_record_password(void);
extern void result_draw_list(int, u8 *);
extern void record_draw(void);
extern TimeRecord *ranking_get_top_record(u32 course_id);
extern u64 password_make_player_id(void);
extern void password_set_data(s32 time_ms, u8 car, u8 body, u8 cockpit, u8 booster, u8 balance, u8 course_id, const void *name, u64 player_id, u8 use_ax_car_number);
extern void password_encode(void);
extern void sel_disp_record_password_panel(TimeRecord *record);
extern void sel_disp_cup_title(void);
extern void sel_disp_course_title(void);
extern void sel_disp_ac_course_menu(RaceSelect *select,s32 draw_model);
extern void sel_disp_cup_menu(RaceSelect *state);
extern void sel_disp_course_menu(RaceSelect *input, u32 draw_model);
extern u8 game_progress_is_music_owned(u32);
extern s32 ghost_is_list_requested(void);
extern s32 ghost_count_for_course(void);
extern void ghost_update_select_menu(void);
#ifdef __MWERKS__
extern int sels_get_player_by_order(u32);
#else
extern int sels_get_player_by_order(u8);
#endif
extern u32 car_get_own_player_index(void);
extern u32 game_rand_seed;
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern void car_draw(Car *, s8, Car *, s16, u8, f32);
extern s16 sel_car_lod;
extern MachineParts sel_player_custom_car_models[4];
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void sels_set_unavailable_mul_color(void);
extern void sels_reset_mul_color(void);
extern void parts_set_color_record(MachineRecord *);
extern void CalcSingleLight(void *);
extern void mathutil_mtxA_from_view_look_at_roll(SelLookAtVec *, SelLookAtVec *, s16);
extern s32 game_progress_is_cup_won(u8, u8);
extern int sel_is_course_owned(s16 value);
extern void sel_disp_course_cursor(s32 x, s32 y, s32 w, s32 h, f32 alpha);
extern void sel_disp_course_model(const SelCourseModelView *select, s32 x_offset);
extern void sels_disp_course_difficulty(s16 course);
extern void sels_disp_course_music_toggle(u8 course);
extern void sels_disp_cup_icons(s16, s32, s32);
extern void sels_disp_course_name(s16);
extern void sels_disp_window_deco_5_courses(s32, s32);
extern void sels_disp_window_deco_6_courses(s32, s32);
extern s32 sprite_draw_now(FontDrawPacket *packet);
extern s32 ranking_get_course_records(u32 id, TimeRecord *time, TimeRecord *max_speed, TimeRecord *best_lap);
extern void ax_get_dummy_course_record(u8, SelAxCourseRecordView *);
extern void sel_disp_ac_entries(void);
extern void sel_disp_ac_ghost_choice(s32 blink);
extern void sel_disp_ac_course_record(const RaceSelect *select, s32 x, s32 y);
extern void sels_disp_ax_course_record_window(u32, u32, u32, u32);
extern void sprite_skew_callback(const FontDrawPacket *, FontVertex *);
extern s32 sels_rob_view_callback(void *obj);
extern void sel_car_view_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices);
extern s32 sels_car_view_callback(void *ctx, f32 unused_value);
extern void sels_disp_rob(s16, Vec3 *, Vec3 *, Rob *, Rob *, s32);
extern s32 sel_player_window_pilot_view_callback(s16 *id);
extern u32 sel_magcard_load_state;
extern void sel_disp_magcard_data_message(s16 x, s16 y);
extern void sels_disp_pilot_name_japanese(s16 x, s16 y, f32 scaleX, f32 scaleY, s32 font, s16 machine, s16 language, s32 variant);
extern void sel_disp_magcard_data_row(u32 x, u32 y, const struct SelCardDataRow *row, ...);
extern void sel_disp_challenger_title(void);
extern void sel_disp_challenger_waiting(void);
extern void sel_disp_challenger_entry(struct SelChallengerEntry *entry);
extern u16 sel_own_entry_y;
extern u16 sel_own_entry_x;
extern s32 sel_fill_card_all_dialog(s32 page, SelectDialog *dialog);
extern void sel_disp_card_all_dialog_panel(const SelDialogPanel *dialog, f32 alpha);
extern void sel_disp_card_all_panel_icon(s32 icon, s32 x, s32 y, s32 z, f32 alpha);
extern void sprite_draw_nine_slice_margins(FontDrawPacket *, f32, f32, f32, f32, f32, f32);
extern s32 CARDProbeEx(s32, s32 *, s32 *);
extern int memcard_is_card_available(int);
extern s32 sel_is_game_data_loaded(void);
extern u8 sel_is_game_data_load_started(void);
extern u8 result_show_pilots;
extern u32 result_ranking_left_time;
extern u32 result_ranking_right_time;
extern s32 sel_has_record_course_in_dir(s32 direction);
extern u8 * password_get_string(void);
extern u8 * password_get_player_id_string(void);
/* image ids by font index, read by SelCourseDisp */
const u32 sel_course_image_ids[15] = {
    0, 0xB500, 0xB600, 0xAD00, 0xB300, 0xB800, 0xB200, 0xB100, 0xAE00, 0xB400, 0xB900, 0xB000, 0xAF00, 0xB700, 0,
};

char *sel_b_link_state_names[45] = {
    "NON",
    "MASTER RECV",
    "MASTER SEND",
    "SLAVE SEND",
    "SLAVE RECV",
    "INIT",
    "TEST",
    "TESTEND",
    "SETUP",
    "SETUP_DONE",
    "SETUP_COUNTER",
    "SETUP_CNT_DONE",
    "UNLINK",
    "COIN",
    "ENTRY_WAIT",
    "CHALLENGER",
    "CHALLENGER_OK",
    "ENTRY",
    "ENTRY_OK",
    "SINGLECHECK",
    "SINGLECHECK_OK",
    "COURSE",
    "COURSE_OK",
    "COURSE_DATA",
    "COURSE_DATA_OK",
    "MACHINE",
    "MACHINE_OK",
    "CONFIG",
    "CONFIG_OK",
    "COUNTERADJUST",
    "LINKWAIT",
    "LINKWAITOK",
    "LINKSEL",
    "LINKDELIVERYSTART",
    "LINKDELIVERY",
    "LINKDELIVERYOK",
    "LINKSELOK",
    "COURSEVIEW",
    "COURSEVIEW_OK",
    "LINKREQ",
    "LINKSTANDBY",
    "LINKOK",
    "LINK",
    "PAUSE",
    "ERROR",
};
char *sel_messages[VERSION_SELECT(34, 34, 27)][6] = {
    {"This is your original machine. \nEarn your Pilot Points by playing\nand exchange them for the parts. \nCustomize it in your own way. ", "", "", "", "", "\x82\xA0\x82\xC8\x82\xBD\x82\xBE\x82\xAF\x82\xCC\x83I\x83\x8A\x83W\x83i\x83\x8B\x83}\x83V\x83\x93\x82\xC5\x82\xB7\x81" "B\n\x91\x96\x8Ds\x82\xC5\x82\xE0\x82\xE7\x82\xA6\x82\xE9\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xF0\x8FW\x82\xDF\x82\xE9\x82\xC6\n\x83p\x81[\x83" "c\x82\xCC\x8C\xF0\x8A\xB7\x82\xAA\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B\n\x8E\xA9\x95\xAA\x82\xBE\x82\xAF\x82\xCC\x83}\x83V\x83\x93\x82\xC9\x83J\x83X\x83^\x83}\x83" "C\x83Y\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"Your play data and your machine data. ", "", "", "", "", "\x82\xA0\x82\xC8\x82\xBD\x82\xCC\x83v\x83\x8C\x83" "C\x8F\xEE\x95\xF1\x82\xC6\x83I\x83\x8A\x83W\x83i\x83\x8B\x83}\x83V\x83\x93\x8F\xEE\x95\xF1\x82\xC5\x82\xB7\x81" "B"},
    {"", "", "", "", "", "\x91\xCE\x90\xED\x8E\xD2\x82\xF0\x95\xE5\x8FW\x92\x86\x82\xC5\x82\xB7\x81" "B\x82\xB5\x82\xCE\x82\xE7\x82\xAD\x82\xA8\x91\xD2\x82\xBF\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"Press start.  Waiting for challengers. ", "", "", "", "", "\x91\xCE\x90\xED\x8E\xD2\x82\xF0\x95\xE5\x8FW\x92\x86\x82\xC5\x82\xB7\x81" "B\x83X\x83^\x81[\x83g\x83{\x83^\x83\x93\x82\xF0\x89\x9F\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#if VERSION == VERSION_PAL
    {"Select Game Mode", "W\xE4hle Spiel-Modus!", "Choisissez un mode de jeu.", "Elige un modo de juego.", "Seleziona modalit\xE0 di gioco.", "\x83\x82\x81[\x83h\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#elif VERSION == VERSION_JPN
    {"Select Mode. ", "", "", "", "", "\x83\x82\x81[\x83h\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#else
    {"Select Game Mode. ", "", "", "", "", "\x83\x82\x81[\x83h\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#endif
#if VERSION == VERSION_PAL
    {"Select a Cup", "W\xE4hle einen Cup!", "S\xE9lectionnez une coupe.", "Elige una competici\xF3n.", "Seleziona coppa.", "\x83J\x83" "b\x83v\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#elif VERSION == VERSION_JPN
    {"", "", "", "", "", "\x83J\x83" "b\x83v\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#else
    {"Select a Cup. ", "", "", "", "", "\x83J\x83" "b\x83v\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#endif
#if VERSION == VERSION_PAL
    {"Select Course", "W\xE4hle Strecke!", "S\xE9lectionnez une course.", "Selecciona un circuito.", "Seleziona pista.", "\x83R\x81[\x83X\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#elif VERSION == VERSION_JPN
    {"Select Course. ", "", "", "", "", "\x83R\x81[\x83X\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#else
    {"Select a Course. ", "", "", "", "", "\x83R\x81[\x83X\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#endif
    {"Select Course and Ghost. ", "", "", "", "", "\x83R\x81[\x83X\x82\xCC\x91I\x91\xF0\x82\xC6\x83S\x81[\x83X\x83g\x82\xCC\x90\xDD\x92\xE8\x82\xF0\x8Ds\x82\xC1\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#if VERSION == VERSION_PAL
    {"Select a Machine", "W\xE4hle einen Gleiter!", "S\xE9lectionnez une machine.", "Elige una nave.", "Seleziona vettura.", "\x83}\x83V\x83\x93\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#elif VERSION == VERSION_JPN
    {"Select your machine. ", "", "", "", "", "\x83}\x83V\x83\x93\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#else
    {"Select Your Machine. ", "", "", "", "", "\x83}\x83V\x83\x93\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
#endif
    {"You can select your machine from F-ZERO GX as you use your NINTENDO GAMECUBE Memory Card. ", "", "", "", "", "\x83j\x83\x93\x83" "e\x83\x93\x83h\x81[\x83Q\x81[\x83\x80\x83L\x83\x85\x81[\x83u\x81@\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8Eg\x97p\x82\xB7\x82\xE9\x82\xC6" "F-ZERO GX\x82\xC5\x93o\x98^\x82\xB5\x82\xBD\x83}\x83V\x83\x93\x82\xAA\x91I\x91\xF0\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B"},
    {"You can select the original machine as you purchase the F-ZERO LICENSE CARD. ", "", "", "", "", "F-ZERO\x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xF0\x8Dw\x93\xFC\x82\xB7\x82\xE9\x82\xC6\x81" "A\x83I\x83\x8A\x83W\x83i\x83\x8B\x83}\x83V\x83\x93\x82\xAA\x91I\x91\xF0\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B"},
    {"No Ghost", "", "", "", "", "\x83S\x81[\x83X\x83g\x82\xC6\x91\xCE\x90\xED\x82\xB5\x82\xDC\x82\xB9\x82\xF1"},
    {"Ghost Bit Faster Than Your Best Time", "", "", "", "", "\x8E\xA9\x8C\xC8\x83x\x83X\x83g\x83^\x83" "C\x83\x80\x82\xE6\x82\xE8\x8F\xAD\x82\xB5\x91\xAC\x82\xA2\x83S\x81[\x83X\x83g\x82\xC5\x82\xB7"},
    {"Fastest Ghost by each Machine", "", "", "", "", "\x83}\x83V\x83\x93\x95\xCA\x82\xCC\x8D\xC5\x91\xAC\x83S\x81[\x83X\x83g\x82\xC5\x82\xB7"},
    {"Top Ranking Ghost", "", "", "", "", "\x83\x89\x83\x93\x83L\x83\x93\x83O1\x88\xCA\x82\xCC\x83S\x81[\x83X\x83g\x82\xC5\x82\xB7"},
    {"Battle with Staff Ghost", "", "", "", "", "\x83X\x83^\x83" "b\x83t\x83S\x81[\x83X\x83g\x82\xC5\x82\xB7"},
    {"Race Mode", "", "", "", "", "\x83\x8C\x81[\x83X\x83\x82\x81[\x83h"},
    {"Time Attack Mode", "", "", "", "", "\x83^\x83" "C\x83\x80\x83" "A\x83^\x83" "b\x83N\x83\x82\x81[\x83h"},
    {"A total of 30 machines in each race. \nRace for the top position on each course. ", "", "", "", "", "\x91S30\x91\xE4\x82\xAA\x8Fo\x91\x96\x82\xB5\x81" "A\x82P\x82\xC2\x82\xCC\x83R\x81[\x83X\x82\xC5\x8F\x87\x88\xCA\x82\xF0\x8B\xA3\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x8A" "e\x83R\x81[\x83X\x82\xC5\x82P\x88\xCA\x82\xF0\x96\xDA\x8Ew\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"A total of 30 machines in each race. \n\tPlayers can race against each other in versus play. \n \tYou can skip the versus play by selecting the mode \n\t while stepping on the breaks. \n", "", "", "", "", "\x91S30\x91\xE4\x82\xAA\x8Fo\x91\x96\x82\xB5\x81" "A\x82P\x82\xC2\x82\xCC\x83R\x81[\x83X\x82\xC5\x8F\x87\x88\xCA\x82\xF0\x8B\xA3\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\t /bcfff200/\x81u\x83v\x83\x8C\x83" "C\x83\x84\x81[\x93\xAF\x8Em\x82\xCC\x91\xCE\x90\xED\x83v\x83\x8C\x83" "C\x81v/bcffffff/\x82\xE0\x89\xC2\x94\\\x82\xC5\x82\xB7\x81" "B\n\t \x83u\x83\x8C\x81[\x83L\x82\xF0\x93\xA5\x82\xF1\x82\xBE\x8F\xF3\x91\xD4\x82\xC5\x83\x82\x81[\x83h\x82\xF0\x8C\x88\x92\xE8\x82\xB7\x82\xE9\x82\xC6/bcfff200/\t\x81u\x91\xCE\x90\xED\x82\xF0\x83L\x83\x83\x83\x93\x83Z\x83\x8B\x81v/bcffffff/\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B\n"},
    {"Compete by yourself for the Best Total of certain laps. \n\tSelect either solo or against the ghost.\n", "", "", "", "", "\x83R\x81[\x83X\x82\xF0\x8BK\x92\xE8\x8E\xFC\x89\xF1\x91\x96\x8Ds\x82\xB5\x81" "A\x82\xBB\x82\xCC\x83g\x81[\x83^\x83\x8B\x83^\x83" "C\x83\x80\x82\xF0\x8B\xA3\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\t/bcfff200/\x81u\x92P\x93\xC6\x91\x96\x8Ds\x81" "E\x83S\x81[\x83X\x83g\x83J\x81[\x91\xCE\x90\xED\x81v/bcffffff/\x82\xCC\x82\xA2\x82\xB8\x82\xEA\x82\xA9\x82\xF0\x91I\x82\xD7\x82\xDC\x82\xB7\x81" "B\n"},
    {"You can join the Internet Ranking with your password. \n", "", "", "", "", "\x83p\x83X\x83\x8F\x81[\x83h\x82\xC9\x82\xE6\x82\xE9/bcfff200/\x81u\x83l\x83" "b\x83g\x83\x89\x83\x93\x83L\x83\x93\x83O\x81v/bcffffff/\x82\xE0\x8AJ\x8D\xC3\x92\x86\x82\xC5\x82\xB7\x81" "B\n"},
    {"VS BATTLE\nNo computers. \n\tSingle play will be a normal race with computers. \n", "", "", "", "", "\x82u\x82r\x81@\x82" "a\x82`\x82s\x82s\x82k\x82" "d\x82\xC5\x82\xB7\x81" "B\n\x83R\x83\x93\x83s\x83\x85\x81[\x83^\x82\xCD\x8EQ\x89\xC1\x82\xB5\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x82P\x90l\x83v\x83\x8C\x83" "C\x82\xCD\x92\xCA\x8F\xED\x82\xCC\x83\x8C\x81[\x83X\x82\xC9\x82\xC8\x82\xE8\x82\xDC\x82\xB7\x81" "B\n"},
    {"EMPTY", "", "", "", "", "EMPTY"},
#if VERSION == VERSION_PAL
    {"Two or more Controllers are needed. ", "2 oder mehr Controller werden ben\xF6tigt.", "Au moins deux manettes sont n\xE9" "cessaires.", "Se necesitan dos o m\xE1s mandos.", "Sono necessari due o pi\xF9 controller.", "2\x82\xC2\x88\xC8\x8F\xE3\x82\xCC\x83R\x83\x93\x83g\x83\x8D\x81[\x83\x89\x82\xAA\x95K\x97v\x82\xC5\x82\xB7\x81" "B"},
#elif VERSION == VERSION_JPN
    {"Need at least 2 Controllers", "", "", "", "", "2\x82\xC2\x88\xC8\x8F\xE3\x82\xCC\x83R\x83\x93\x83g\x83\x8D\x81[\x83\x89\x82\xAA\x95K\x97v\x82\xC5\x82\xB7\x81" "B"},
#else
    {"Two or more Controllers are needed. ", "", "", "", "", "2\x82\xC2\x88\xC8\x8F\xE3\x82\xCC\x83R\x83\x93\x83g\x83\x8D\x81[\x83\x89\x82\xAA\x95K\x97v\x82\xC5\x82\xB7\x81" "B"},
#endif
    {"%dPlayers", "", "", "", "", "%d\x90l\x91\xCE\x90\xED"},
#if VERSION == VERSION_PAL
    {"RECORDS", "REKORD", "RECORD", "R\xC9" "CORDS", "RECORD", "RECORDS"},
#elif VERSION == VERSION_JPN
    {"RECORDS", "", "", "", "", "RECORDS"},
#else
    {"RECORDS", "", "", "", "", "RECORDS"},
#endif
#if VERSION == VERSION_PAL
    {"This is a password for internet ranking.", "Dies ist ein Passwort f\xFCr die Internet-Bestenliste.", "Mot de passe pour le classement sur Internet.", "\xC9sta es una contrase\xF1" "a para la clasificaci\xF3n en Internet.", "Questa \xE8 una password per la classifica internet.", "\x82\xB1\x82\xEA\x82\xCD\x83" "C\x83\x93\x83^\x81[\x83l\x83" "b\x83g\x83\x89\x83\x93\x83L\x83\x93\x83O\x97p\x83p\x83X\x83\x8F\x81[\x83h\x82\xC5\x82\xB7"},
#elif VERSION == VERSION_USA
    {"This is a password for internet ranking.", "GER This is a password for internet ranking.", "FRE This is a password for internet ranking.", "SPA This is a password for internet ranking.", "ITA This is a password for internet ranking.", "\x82\xB1\x82\xEA\x82\xCD\x83" "C\x83\x93\x83^\x81[\x83l\x83" "b\x83g\x83\x89\x83\x93\x83L\x83\x93\x83O\x97p\x83p\x83X\x83\x8F\x81[\x83h\x82\xC5\x82\xB7"},
#endif
#if VERSION == VERSION_PAL
    {"There is no data. ", "Keine Daten vorhanden.", "Aucune donn\xE9" "e.", "No hay datos.", "Non ci sono dati.", "\x83" "f\x81[\x83^\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81" "B"},
#elif VERSION == VERSION_USA
    {"There is no data. ", "GER There is no data.", "FRE There is no data.", "SPA There is no data.", "ITA There is no data.", "\x83" "f\x81[\x83^\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81" "B"},
#endif
#if VERSION == VERSION_PAL
    {"This data is incorrect.", "Die Daten sind nicht korrekt.", "Les donn\xE9" "es sont incorrectes.", "Los datos no son v\xE1lidos.", "Questi dati non sono corretti.", "\x95s\x90\xB3\x82\xC8\x83" "f\x81[\x83^\x82\xC5\x82\xB7\x81" "B"},
#elif VERSION == VERSION_USA
    {"This data is incorrect.", "GER This data is incorrect.", "FRE This data is incorrect.", "SPA This data is incorrect.", "ITA This data is incorrect.", "\x95s\x90\xB3\x82\xC8\x83" "f\x81[\x83^\x82\xC5\x82\xB7\x81" "B"},
#endif
#if VERSION == VERSION_PAL
    {"You haven't beaten the set time.", "Du hast die vorgegebene Zeit nicht unterboten.", "Vous n'avez pas battu le temps imparti.", "No has mejorado el tiempo establecido.", "Non hai battuto il tempo impostato.", "\x8BK\x92\xE8\x83^\x83" "C\x83\x80\x82\xC9\x92" "B\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B"},
#elif VERSION == VERSION_USA
    {"You haven't beaten the set time.", "GER You haven't beaten the set time.", "FRE You haven't beaten the set time.", "SPA You haven't beaten the set time.", "ITA You haven't beaten the set time.", "\x8BK\x92\xE8\x83^\x83" "C\x83\x80\x82\xC9\x92" "B\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B"},
#endif
#if VERSION == VERSION_PAL
    {"Machine", "Gleiter", "Machine", "Nave", "Vettura", "\x83}\x83V\x83\x93\x81@\x81@"},
#elif VERSION == VERSION_USA
    {"Machine", "GER Machine", "FRE Machine", "SPA Machine", "ITA Machine", "\x83}\x83V\x83\x93\x81@\x81@"},
#endif
#if VERSION == VERSION_PAL
    {"Pilot", "Pilot", "Pilote", "Piloto", "Pilota", "\x83p\x83" "C\x83\x8D\x83" "b\x83g"},
#elif VERSION == VERSION_USA
    {"Pilot", "GER Pilot", "FRE Pilot", "SPA Pilot", "ITA Pilot", "\x83p\x83" "C\x83\x8D\x83" "b\x83g"},
#endif
#if VERSION == VERSION_PAL
    {"\x83\xB2 Clear \x83\xB4 Sort \x83\xA4 %s", "\x83\xB2 L\xF6schen \x83\xB4 Sortieren \x83\xA4 %s", "\x83\xB2 Effacer \x83\xB4 Trier \x83\xA4 %s", "\x83\xB2 Borrar \x83\xB4 Ordenar \x83\xA4 %s", "\x83\xB2 Cancella \x83\xB4 Scegli \x83\xA4 %s", "\x83\xB2 \x83N\x83\x8A\x83" "A \x83\xB4 \x83\\\x81[\x83g \x83\xA4 %s"},
#elif VERSION == VERSION_USA
    {"\x83\xB2 Clear \x83\xB4 Sort \x83\xA4 %s", "GER \x83\xB2 Clear \x83\xB4 Sort \x83\xA4 %s", "FRE \x83\xB2 Clear \x83\xB4 Sort \x83\xA4 %s", "SPA \x83\xB2 Clear \x83\xB4 Sort \x83\xA4 %s", "ITA \x83\xB2 Clear \x83\xB4 Sort \x83\xA4 %s", "\x83\xB2 \x83N\x83\x8A\x83" "A \x83\xB4 \x83\\\x81[\x83g \x83\xA4 %s"},
#endif
};
char *sel_ac_course_names[6][6] = {
    {"MUTE CITY", "", "", "", "", "MUTE CITY"},
    {"AEROPOLIS", "", "", "", "", "AEROPOLIS"},
    {"OUTER SPACE", "", "", "", "", "OUTER SPACE"},
    {"PORT TOWN", "", "", "", "", "PORT TOWN"},
    {"LIGHTNING", "", "", "", "", "LIGHTNING"},
    {"GREEN PLANT", "", "", "", "", "GREEN PLANT"},
};
char *sel_menu_names[37][6] = {
#if VERSION == VERSION_PAL
    {"SELECT MODE", "W\xC4HLE MODUS!", "CHOIX DU MODE", "ELIGE MODO", "SELEZ. MODALIT\xC0", "\x83\x82\x81[\x83h\x83Z\x83\x8C\x83N\x83g"},
#else
    {"Mode Select", "Mode Select GER", "Mode Select FRA", "Mode Select SPA", "Mode Select ITA", "\x83\x82\x81[\x83h\x83Z\x83\x8C\x83N\x83g"},
#endif
#if VERSION == VERSION_PAL
    {"VS Battle", "VERSUS-MODUS", "VS.", "MULTIJUGADOR", "TESTA A TESTA", "VS\x83o\x83g\x83\x8B"},
#else
    {"VS Battle", "VS Battle GER", "VS Battle FRA", "VS Battle SPA", "VS Battle ITA", "VS\x83o\x83g\x83\x8B"},
#endif
#if VERSION == VERSION_PAL
    {"Grand Prix", "GRAND PRIX", "GRAND PRIX", "GRAND PRIX", "GRAN PREMIO", "\x83O\x83\x89\x83\x93\x83v\x83\x8A"},
#else
    {"Grand Prix", "Grand Prix GER", "Grand Prix FRA", "Grand Prix SPA", "Grand Prix ITA", "\x83O\x83\x89\x83\x93\x83v\x83\x8A"},
#endif
#if VERSION == VERSION_PAL
    {"Time Attack", "ZEITFAHREN", "CONTRE-LA-MONTRE", "CONTRARRELOJ", "SFIDA A TEMPO", "\x83^\x83" "C\x83\x80\x83" "A\x83^\x83" "b\x83N"},
#else
    {"Time Attack", "Time Attack GER", "Time Attack FRA", "Time Attack SPA", "Time Attack ITA", "\x83^\x83" "C\x83\x80\x83" "A\x83^\x83" "b\x83N"},
#endif
#if VERSION == VERSION_PAL
    {"Practice", "TRAINING", "ENTRAINEMENT", "ENTRENAMIENTO", "PRATICA", "\x83v\x83\x89\x83N\x83" "e\x83" "B\x83X"},
#else
    {"Practice", "Practice GER", "Practice FRA", "Practice SPA", "Practice ITA", "\x83v\x83\x89\x83N\x83" "e\x83" "B\x83X"},
#endif
#if VERSION == VERSION_PAL
    {"Story", "STORY", "AVENTURE", "HISTORIA", "STORIA", "\x83X\x83g\x81[\x83\x8A\x81["},
#else
    {"Story", "Story GER", "Story FRA", "Story SPA", "Story ITA", "\x83X\x83g\x81[\x83\x8A\x81["},
#endif
#if VERSION == VERSION_PAL
    {"Customize", "EXTRAS", "PERSONNALISATION", "PERSONALIZAR", "PERSONALIZZA", "\x83J\x83X\x83^\x83}\x83" "C\x83Y"},
#else
    {"Customize", "Customize GER", "Customize FRA", "Customize SPA", "Customize ITA", "\x83J\x83X\x83^\x83}\x83" "C\x83Y"},
#endif
#if VERSION == VERSION_PAL
    {"Options", "OPTIONEN", "OPTIONS", "OPCIONES", "OPZIONI", "\x83I\x83v\x83V\x83\x87\x83\x93"},
#else
    {"Options", "Options GER", "Options FRA", "Options SPA", "Options ITA", "\x83I\x83v\x83V\x83\x87\x83\x93"},
#endif
#if VERSION == VERSION_PAL
    {"Replay", "REPLAY", "REVOIR UNE COURSE", "REPETICI\xD3N", "REPLAY", "\x83\x8A\x83v\x83\x8C\x83" "C"},
#else
    {"Replay", "Replay GER", "Replay FRA", "Replay SPA", "Replay ITA", "\x83\x8A\x83v\x83\x8C\x83" "C"},
#endif
    {"Pilot Profiles", "Pilot Profiles GER", "Pilot Profiles FRA", "Pilot Profiles SPA", "Pilot Profiles ITA", "\x83v\x83\x8D\x83t\x83" "B\x81[\x83\x8B"},
    {"Race\x81iAC\x81j", "Race\x81iAC\x81j", "Race\x81iAC\x81j", "Race\x81iAC\x81j", "Race\x81iAC\x81j", "\x83\x8C\x81[\x83X\x81iAC\x81j"},
    {"TimeAttack\x81iAC\x81j", "TimeAttack\x81iAC\x81j", "TimeAttack\x81iAC\x81j", "TimeAttack\x81iAC\x81j", "TimeAttack\x81iAC\x81j", "\x83^\x83" "C\x83\x80\x83" "A\x83^\x83" "b\x83N\x81iAC\x81j"},
    {"One Course", "One Course", "One Course", "One Course", "One Course", "1\x83R\x81[\x83X\x83\x8C\x81[\x83X"},
    {"", "", "", "", "", "1\x83R\x81[\x83X\x83\x8C\x81[\x83X"},
    {"", "", "", "", "", "VS\x83o\x83g\x83\x8B"},
    {"%d Players", "%d Players GER", "%d Players FRA", "%d Players SPA", "%d Players ITA", "\x83v\x83\x8C\x83" "C\x83\x84\x81[ %d"},
    {"%d Cars", "%d Cars GER", "%d Cars FRA", "%d Cars SPA", "%d Cars ITA", "\x83J\x81[\x83G\x83\x93\x83g\x83\x8A %d"},
#if VERSION == VERSION_PAL
    {"NOVICE CLASS", "EINSTEIGER-KLASSE", "CATEGORIE DEBUTANT", "CATEGOR\xED" "A PRINCIPIANTE", "CATEGORIA PRINCIPIANTE", "\x83m\x81[\x83r\x83X"},
#else
    {"Novice", "Novice GER", "Novice FRA", "Novice SPA", "Novice ITA", "\x83m\x81[\x83r\x83X"},
#endif
#if VERSION == VERSION_PAL
    {"STANDARD CLASS", "FORTGESCHRITTENER-KLASSE", "CATEGORIE STANDARD", "CATEGOR\xED" "A NORMAL", "CATEGORIA STANDARD", "\x83X\x83^\x83\x93\x83_\x81[\x83h"},
#else
    {"Standard", "Standard GER", "Standard FRA", "Standard SPA", "Standard ITA", "\x83X\x83^\x83\x93\x83_\x81[\x83h"},
#endif
#if VERSION == VERSION_PAL
    {"EXPERT CLASS", "PROFI-KLASSE", "CATEGORIE EXPERT", "CATEGOR\xED" "A EXPERTO", "CATEGORIA ESPERTO", "\x83G\x83L\x83X\x83p\x81[\x83g"},
#else
    {"Expert", "Expert GER", "Expert FRA", "Expert SPA", "Expert ITA", "\x83G\x83L\x83X\x83p\x81[\x83g"},
#endif
#if VERSION == VERSION_PAL
    {"MASTER CLASS", "EXPERTE-KLASSE", "CATEGORIE MAITRE", "CATEGOR\xED" "A CAMPE\xF3N", "CATEGORIA CAMPIONE", "\x83}\x83X\x83^\x81["},
#else
    {"Master", "Master GER", "Master FRA", "Master SPA", "Master ITA", "\x83}\x83X\x83^\x81["},
#endif
    {"Gachinko", "Gachinko GER", "Gachinko FRA", "Gachinko SPA", "Gachinko ITA", "\x83K\x83`\x83\x93\x83R"},
    {"Course Select", "Course Select GER", "Course Select FRA", "Course Select SPA", "Course Select ITA", "\x83R\x81[\x83X\x83Z\x83\x8C\x83N\x83g"},
    {"ALL Cup", "ALL Cup GER", "ALL Cup FRA", "ALL Cup SPA", "ALL Cup ITA", "\x82\xBA\x82\xF1\x82\xB9\x82\xF1\x82\xBD\x82\xAD\x83J\x83" "b\x83v"},
#if VERSION == VERSION_PAL
    {"Ruby Cup", "Rubin-Cup", "Coupe Rubis", "Copa Rub\xED", "Coppa Rubino", "\x83\x8B\x83r\x81[\x83J\x83" "b\x83v"},
#else
    {"Ruby Cup", "Ruby Cup GER", "Ruby Cup FRA", "Ruby Cup SPA", "Ruby Cup ITA", "\x83\x8B\x83r\x81[\x83J\x83" "b\x83v"},
#endif
#if VERSION == VERSION_PAL
    {"Sapphire Cup", "Saphir-Cup", "Coupe Saphir", "Copa Zafiro", "Coppa Zaffiro", "\x83T\x83t\x83@\x83" "C\x83" "A\x83J\x83" "b\x83v"},
#else
    {"Sapphire Cup", "Sapphire Cup GER", "Sapphire Cup FRA", "Sapphire Cup SPA", "Sapphire Cup ITA", "\x83T\x83t\x83@\x83" "C\x83" "A\x83J\x83" "b\x83v"},
#endif
#if VERSION == VERSION_PAL
    {"Emerald Cup", "Smaragd-Cup", "Coupe Emeraude", "Copa Esmeralda", "Coppa Smeraldo", "\x83G\x83\x81\x83\x89\x83\x8B\x83h\x83J\x83" "b\x83v"},
#else
    {"Emerald Cup", "Emerald Cup GER", "Emerald Cup FRA", "Emerald Cup SPA", "Emerald Cup ITA", "\x83G\x83\x81\x83\x89\x83\x8B\x83h\x83J\x83" "b\x83v"},
#endif
#if VERSION == VERSION_PAL
    {"Diamond Cup", "Diamant-Cup", "Coupe Diamant", "Copa Diamante", "Coppa Diamante", "\x83_\x83" "C\x83\x84\x83\x82\x83\x93\x83h\x83J\x83" "b\x83v"},
#else
    {"Diamond Cup", "Diamond Cup GER", "Diamond Cup FRA", "Diamond Cup SPA", "Diamond Cup ITA", "\x83_\x83" "C\x83\x84\x83\x82\x83\x93\x83h\x83J\x83" "b\x83v"},
#endif
#if VERSION == VERSION_PAL
    {"AX Cup", "AX-Cup", "Coupe AX", "Copa AX", "Coppa AX", "AX\x83J\x83" "b\x83v"},
#else
    {"AX Cup", "AX GER", "AX FRA", "AX SPA", "AX ITA", "AX\x83J\x83" "b\x83v"},
#endif
    {"Ac Cup", "Ac Cup GER", "Ac Cup FRA", "Ac Cup SPA", "Ac Cup ITA", "\x83" "A\x81[\x83P\x81[\x83h\x83J\x83" "b\x83v80"},
    {"Ac Cup", "Ac Cup GER", "Ac Cup FRA", "Ac Cup SPA", "Ac Cup ITA", "\x83" "A\x81[\x83P\x81[\x83h\x83J\x83" "b\x83v50"},
    {"Ac", "Ac GER", "Ac FRA", "Ac SPA", "Ac ITA", "\x83" "A\x81[\x83P\x81[\x83h\x83J\x83" "b\x83v30"},
    {"Whf Cup", "Whf Cup GER", "Whf Cup FRA", "Whf Cup SPA", "Whf Cup ITA", "WHF\x83J\x83" "b\x83v"},
    {"E3-0", "", "", "", "", "E3 1\x83R\x81[\x83X\x83\x8C\x81[\x83X\x97p"},
    {"E3-1", "", "", "", "", "E3 VS\x97p"},
    {"Machine Select", "Machine Select GER", "Machine Select FRA", "Machine Select SPA", "Machine Select ITA", "\x83}\x83V\x83\x93\x83Z\x83\x8C\x83N\x83g"},
    {"Machine Config", "Machine Config GER", "Machine Config FRA", "Machine Config SPA", "Machine Config ITA", "\x83}\x83V\x83\x93\x83R\x83\x93\x83t\x83" "B\x83O"},
};
GXColor sel_car_name_grid_colors[4] = {{0, 0xFF, 0, 0xFF}, {0xFF, 0, 0, 0xFF}, {0, 0, 0xFF, 0xFF}, {0xFF, 0xFF, 0, 0xFF}};
char *sel_memcard_texts[29][6] = {
    {"Now Loading. \n\tDo not pull out the Memory Card. \n\tIt can damage the file. \n", "Now Loading GER", "Now Loading FRA", "Now Loading SPA", "Now Loading ITA", "\x83\x8D\x81[\x83h\x92\x86\x82\xC5\x82\xB7\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\x83t\x83@\x83" "C\x83\x8B\x82\xAA\x89\xF3\x82\xEA\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x81" "B\n"},
    {"Failed to load. \n\tPlease remove the Memory Card. \n", "Load Failed GER", "Load Failed FRA", "Load Failed SPA", "Load Failed ITA", "\x83\x8D\x81[\x83h\x82\xC9\x8E\xB8\x94s\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \n\tThere is no F-ZERO GX game data. \n\tPlease remove the Memory Card. \n", "No File GER", "No File FRA", "No File SPA", "No File ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x82" "e\x81|\x82y\x82" "d\x82q\x82n \x82" "f\x82w\x82\xCC\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xAA\x93\xFC\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \nF-ZERO GX game data is corrupted. \n\tPlease remove the Memory Card. \n", "File Broken GER", "File Broken FRA", "File Broken SPA", "File Broken ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x82" "e\x81|\x82y\x82" "d\x82q\x82n \x82" "f\x82w\x82\xCC\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \n\tThis Memory Card needs to be\n\tformatted by NINTENDO GAMECUBE. \n\tPlease remove the Memory Card. \n", "Encoding GER", "Encoding FRA", "Encoding SPA", "Encoding ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x82m\x82h\x82m\x82s\x82" "d\x82m\x82" "c\x82n\x81@\x82" "f\x82`\x82l\x82" "d\x82" "b\x82t\x82" "a\x82" "d\x82\xC5\x8F\x89\x8A\xFA\x89\xBB\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \n\tThis Memory Card is broken or unformatted.  \n\tPlease remove the Memory Card. \n", "IO Error GER", "IO Error FRA", "IO Error SPA", "IO Error ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xA9\x81" "A\n\t\x83t\x83H\x81[\x83}\x83" "b\x83g\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \n\tPlease remove the Memory Card. \n", "Other Error GER", "Other Error FRA", "Other Error SPA", "Other Error ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Playing without the Memory Card. \n", "Memcard no use GER", "Memcard no use FRA", "Memcard no use SPA", "Memcard no use ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8Eg\x82\xED\x82\xB8\x82\xC9\x83v\x83\x8C\x83" "C\x82\xB5\x82\xDC\x82\xB7\x81" "B\n"},
    {"Wrong Memory Card. Please remove\n\t the Memory Card and insert \n\tthe /bcff0000/Original Memory Card/bcffffff/ which you started\n\t the game. Save within the given time. \n ", "not same card GER", "not same card FRA", "not same card SPA", "not same card ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x8D\xB7\x82\xB5\x91\xD6\x82\xA6\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83Q\x81[\x83\x80\x8AJ\x8En\x8E\x9E\x82\xC9\x8Eg\x97p\x82\xB5\x82\xBD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8D\xB7\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83^\x83" "C\x83\x80\x83" "A\x83" "E\x83g\x82\xC9\x82\xC8\x82\xE9\x82\xC6\x83Z\x81[\x83u\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Canceled \n", "canceled GER\n", "canceled FRA", "canceled SPA", "not same card ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x83Z\x81[\x83u\x82\xB5\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\n"},
    {"Cound not read the data from the Memory Card. \n\t Please remove the Memory Card. \n", "Can not read GER", "Can not read FRA", "Can not read SPA", "Can not read ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x83" "f\x81[\x83^\x82\xAA\x93\xC7\x82\xDF\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"There is no Memory Card. Please insert\n\t the /bcff0000/original/bcffffff/ Memory Card which started\n\t the game. Save within the given time. \n\tSave within the given time. \n", "Pull out Memcard GER", "Pull out Memcard FRA", "Pull out Memcard SPA", "Pull out Memcard ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x94\xB2\x82\xA9\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x83Q\x81[\x83\x80\x8AJ\x8En\x8E\x9E\x82\xC9\x8Eg\x97p\x82\xB5\x82\xBD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\n\t\x8D\xB7\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83^\x83" "C\x83\x80\x83" "A\x83" "E\x83g\x82\xC9\x82\xC8\x82\xE9\x82\xC6\x83Z\x81[\x83u\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Now saving. \n\tDo not pull out the Memory Card. \n\tIt can damage the file. \n", "Now saving GER", "Now Saving FRA", "Now Saving SPA", "Now Saving ITA", "\x83Z\x81[\x83u\x92\x86\x82\xC5\x82\xB7\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\x83t\x83@\x83" "C\x83\x8B\x82\xAA\x89\xF3\x82\xEA\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x81" "B\n"},
    {"Finished saving in the Memory card. \n", "Save ok GER", "Save ok FRA", "Save ok SPA", "Save ok ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xD6\x82\xCC\x83Z\x81[\x83u\x82\xAA\x8FI\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\n"},
    {"Failed to save in the Memory Card. \n\tPlease remove the Memory Card. \n", "Save failed GER", "Save failed FRA", "Save failed SPA", "Save failed ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xD6\x82\xCC\x83Z\x81[\x83u\x82\xAA\x90\xB3\x8F\xED\x82\xC9\n\t\x8Ds\x82\xC8\x82\xED\x82\xEA\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"The Memory Card is ready. \n\tDo not touch the Memory Card during the play. \n\tIt can damage the file. \n ", "Memcard ready GER", "Memcard ready FRA", "Memcard ready SPA", "Memcard ready ITA", "/bcffff00/\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x8F\x80\x94\xF5\x82\xAA\x82\xC5\x82\xAB\x82\xDC\x82\xB5\x82\xBD\x81" "B/bcffffff/\n\t\x83v\x83\x8C\x83" "C\x92\x86\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x82\xCD\x8Ds\x82\xC8\x82\xED\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83t\x83@\x83" "C\x83\x8B\x82\xAA\x89\xF3\x82\xEA\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x81" "B\n"},
    {"Now checking. \nDo not pull out the Memory Card. \nIt can damage the file\n ", "Memcard checking GER", "Memcard checking FRA", "Memcard checking SPA", "Memcard checking ITA", "\x83`\x83" "F\x83" "b\x83N\x92\x86\x82\xC5\x82\xB7\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Please insert F-ZERO LICENSE CARD after\n\tthe data is loaded from the Memory Card. ", "Defalut GER", "Default FRA", "Default SPA", "Default ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x83" "f\x81[\x83^\x83\x8D\x81[\x83h\x82\xAA\x8A\xAE\x97\xB9\x82\xB7\x82\xE9\x82\xDC\x82\xC5\n\t \x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xCC\x91}\x93\xFC\x82\xF0\x82\xA8\x91\xD2\x82\xBF\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Please make sure there is no foreign objectin the slot,\tbefore you insert the Memory Card. \nIt is recommended to only save F-ZERO GX data in the Memory Card.  \nDo not touch the Memory Cardduring the play. It can damage to file. \n", "Caution GER", "Caution FRA", "Caution SPA", "Caution ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8D\xB7\x82\xB5\x8D\x9E\x82\xDE\x91O\x82\xC9\x83X\x83\x8D\x83" "b\x83g\x82\xC9\x88\xD9\x8F\xED\x82\xAA\x82\xC8\x82\xA2\x82\xA9\x8Am\x94" "F\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x81u\x82" "e\x82y\x82" "d\x82q\x82n\x81@\x82" "f\x82w\x81v\x88\xC8\x8AO\x82\xCC\x83" "f\x81[\x83^\x82\xF0\x93\xFC\x82\xEA\x82\xC8\x82\xA2\x82\xC5\x8Eg\x97p\x82\xB7\x82\xE9\x82\xB1\x82\xC6\x82\xF0\x90\x84\x8F\xA7\x82\xB5\x82\xDC\x82\xB7\x81" "B\n\t\x83v\x83\x8C\x83" "C\x92\x86\x82\xCC\x83J\x81[\x83h\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x82\xCD\x81" "A\x90\xE2\x91\xCE\x82\xC9\x82\xA8\x82\xE2\x82\xDF\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"NINTENDO GAMECUBE Memory Card\n\tcan not\tbe used at this time. \n", "Memcard Off GER", "Memcard Off FRA", "Memcard Off SPA", "Memcard Off ITA", "\x82\xBD\x82\xBE\x8D\xA1\x81" "A\x82m\x82h\x82m\x82s\x82" "d\x82m\x82" "c\x82n\x81@\x82" "f\x82`\x82l\x82" "d\x82" "b\x82t\x82" "a\x82" "d\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8Eg\x97p\x82\xB7\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Memory Card ca not be used at this time. \n", "All Card Off GER", "All Card Off FRA", "All Card Off SPA", "All Card Off ITA", "\x82\xBD\x82\xBE\x8D\xA1\x81" "A\x83J\x81[\x83h\x82\xCC\x8Eg\x97p\x82\xCD\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Error occurred in the Memory Card Slot\n\tPlease Follow the instructions on the screen", "Slot Error GER", "Slot Error FRA", "Slot Error SPA", "Slot Error ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x83X\x83\x8D\x83" "b\x83g\x82\xC9\x83G\x83\x89\x81[\x82\xAA\x94\xAD\x90\xB6\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\n\x89\xE6\x96\xCA\x82\xCC\x8Ew\x8E\xA6\x82\xC9\x8F]\x82\xC1\x82\xC4\x89\xBA\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Memory Cad can not be used at this time. \n", "No Receive GER", "No Receive FRA", "No Receive SPA", "No Receive ITA", "\x82\xBD\x82\xBE\x8D\xA1\x81" "A\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x8E\xF3\x95t\x82\xCD\x8Ds\x82\xC8\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Insert the Memory Card with F-ZERO GX data. \n", "Insert Memcard GER", "Insert Memcard FRA", "Insert Memcard SPA", "Insert Memcard ITA", "\x82" "e\x81|\x82y\x82" "d\x82q\x82n\x81@\x82" "f\x82w\x82\xCC\x83" "f\x81[\x83^\x82\xAA\x93\xFC\x82\xC1\x82\xBD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8D\xB7\x82\xB5\x82\xC4\x89\xBA\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Do not insert the Memory Card with an important data. \nIt can get damaged\n", "No use Important card GER", "No use Important card FRA", "No use Important card SPA", "No use Important card ITA", "\x83" "f\x81[\x83^\x82\xAA\x8E\xB8\x82\xED\x82\xEA\x82\xE9\x8B\xB0\x82\xEA\x82\xAA\x82\xA0\x82\xE9\x82\xCC\x82\xC5\x91\xE5\x90\xD8\x82\xC8\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xB5\x82\xC8\x82\xA2\x82\xC5\x89\xBA\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"Now checking...\n", "Now checking GER", "Now checking FRA", "Now checking SPA", "Now checking ITA", "\x83`\x83" "F\x83" "b\x83N\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "E\x81" "E\x81" "E\n"},
    {"Succeeded to read/write\n", "Read Write OK GER", "Read Write OK FRA", "Read Write OK SPA", "Read Write OK ITA", "\x83\x8A\x81[\x83h\x81^\x83\x89\x83" "C\x83g\x82\xC5\x82\xAB\x82\xDC\x82\xB5\x82\xBD\n"},
    {"Failed to read/write\n", "Read Write falied GER", "Read Write failed FRA", "Read Write failed SPA", "Read Write failed ITA", "\x83\x8A\x81[\x83h\x81^\x83\x89\x83" "C\x83g\x82\xC9\x8E\xB8\x94s\x82\xB5\x82\xDC\x82\xB5\x82\xBD\n"},
    {"Please insert the Memory Card\nbefore you insert the F-ZERO LICENSE CARD.\n", "Read Write falied GER", "Read Write failed FRA", "Read Write failed SPA", "Read Write failed ITA", "\x83\x81\x83\x82\x83\x8A\x81|\x83J\x81[\x83h\x82\xF0\x82\xB2\x8Eg\x97p\x82\xB7\x82\xE9\x95\xFB\x82\xCD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x90\xE6\x82\xC9\x8D\xB7\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2"},
};
char *sel_magcard_texts[19][6] = {
    {"Please set up your F-ZERO LICENSE CARD. ", "PLEASE_SET_UP GER", "PLEASE_SET_UP FRA", "PLEASE_SET_UP SPA", "PLEASE_SET_UP ITA", "\x83J\x81[\x83h\x82\xCC\x90\xDD\x92\xE8\x82\xF0\x8Ds\x82\xC1\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2"},
    {"Do you have a F-ZERO LICENSE CARD?", "Q_HAVE_LICENSE GER", "Q_HAVE_LICENSE FRA", "Q_HAVE_LICENSE SPA", "Q_HAVE_LICENSE ITA", "\x82" "e\x81|\x82y\x82" "d\x82q\x82n \x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xCD\x82\xA8\x8E\x9D\x82\xBF\x82\xC5\x82\xB7\x82\xA9\x81H"},
    {"If you have the F-ZERO LICENSE CARD. ", "HAVE_LICENSE GER", "HAVE_LICENSE FRA", "HAVE_LICENSE SPA", "HAVE_LICENSE ITA", "\x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xF0\x82\xA8\x8E\x9D\x82\xBF\x82\xCC\x95\xFB"},
    {"If you don't have the F-ZERO LICENSE CARD. ", "DONT_HAVE_LICENSE GER", "DONT_HAVE_LICENSE FRA", "DONT_HAVE_LICENSE SPA", "DONT_HAVE_LICENSE ITA", "\x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xF0\x82\xA8\x8E\x9D\x82\xBF\x82\xC5\x82\xC8\x82\xA2\x95\xFB"},
    {"Failed to load. \nPlease remove the card. ", "FAILED_LOAD GER", "FAILED_LOAD FRA", "FAILED_LOAD SPA", "FAILED_LOAD ITA", "\x83\x8D\x81[\x83h\x82\xC9\x8E\xB8\x94s\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\n\x83J\x81[\x83h\x82\xF0\x82\xA8\x8E\xE6\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"Can not use this card. ", "CANT_USE_THIS_CARD GER", "CANT_USE_THIS_CARD FRA", "CANT_USE_THIS_CARD SPA", "CANT_USE_THIS_CARD ITA", "\x82\xB1\x82\xCC\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B"},
    {"This is not a F-ZERO LICENSE CARD. \nPlease retrieve the card. ", "NOT_LICENSE_CARD GER", "NOT_LICENSE_CARD FRA", "NOT_LICENSE_CARD SPA", "NOT_LICENSE_CARD ITA", "\x82" "e\x81|\x82y\x82" "d\x82q\x82n \x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xC5\x82\xCD\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\x83J\x81[\x83h\x82\xF0\x82\xA8\x8E\xE6\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"The data is broken. \nPlease retrieve the card. ", "BREAK_CARD GER", "BREAK_CARD FRA", "BREAK_CARD SPA", "BREAK_CARD ITA", "\x83" "f\x81[\x83^\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x83J\x81[\x83h\x82\xF0\x82\xA8\x8E\xE6\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"The F-ZERO LICENSE CARD has \nexpired and the data is \nalready transferred. \nPlease retrieve the card. ", "ALREADY_TRANSFER_CARD GER", "ALREADY_TRANSFER_CARD FRA", "ALREADY_TRANSFER_CARD SPA", "ALREADY_TRANSFER_CARD ITA", "\x8Eg\x97p\x90\xA7\x8C\xC0\x82\xC9\x92" "B\x82\xB5\x81" "A\x83" "f\x81[\x83^\x82\xCC\x88\xF8\x82\xAB\x8Cp\x82\xAC\x82\xE0\n\x8FI\x97\xB9\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x83J\x81[\x83h\x82\xF0\x82\xA8\x8E\xE6\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"The F-ZERO LICENSE CARD can not\nbe used at this time. ", "CANT_BE_USED\t GER", "CANT_BE_USED\t FRA", "CANT_BE_USED\t SPA", "CANT_BE_USED\t ITA", "\x82\xBD\x82\xBE\x8D\xA1\x81" "A\x82" "e\x81|\x82y\x82" "d\x82q\x82n \x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xF0\n\x8Eg\x97p\x82\xB7\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B"},
    {"Proceed. ", "PROCEED\t GER", "PROCEED\t FRA", "PROCEED\t SPA", "PROCEED\t ITA", "\x90\xE6\x82\xC9\x90i\x82\xDE"},
    {"You need %d coin(s) to create. ", "NEED_COINS\t GER", "NEED_COINS\t FRA", "NEED_COINS\t SPA", "NEED_COINS\t ITA", "%d COIN(S)\x95K\x97v\x82\xC5\x82\xB7\x81" "B"},
    {"You need %d coin(s) to renew. ", "NEED_COINS\t GER", "NEED_COINS\t FRA", "NEED_COINS\t SPA", "NEED_COINS\t ITA", "%d COIN(S)\x95K\x97v\x82\xC5\x82\xB7\x81" "B"},
    {"Renewing your F-ZERO LICENSE CARD. \nYour new F-ZERO LICENSE CARD will be issued after the game play. \nYour ex-F-ZERO LICENSE CARD will not be usable after transfer. \nPlease retrieve your F-ZERO LICENSE CARD. ", "RENEW_LICENSE_CARD\t GER", "RENEW_LICENSE_CARD\t FRA", "RENEW_LICENSE_CARD\t SPA", "RENEW_LICENSE_CARD\t ITA", "\x83J\x81[\x83h\x82\xCC\x88\xF8\x82\xAB\x8Cp\x82\xAC\x82\xF0\x8Ds\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x90V\x82\xB5\x82\xA2\x83J\x81[\x83h\x82\xCD\x83v\x83\x8C\x83" "C\x8FI\x97\xB9\x8C\xE3\x82\xC9\x94r\x8Fo\x82\xB3\x82\xEA\x82\xDC\x82\xB7\x81" "B\n\x88\xF8\x82\xAB\x8Cp\x82\xAC\x82\xAA\x8FI\x97\xB9\x82\xB5\x82\xBD\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xC8\x82\xAD\x82\xC8\x82\xE8\x82\xDC\x82\xB7\x81" "B\n\x83J\x81[\x83h\x82\xF0\x82\xA8\x8E\xE6\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"Not renewing your F-ZERO LICENSE CARD. \nPlease retrieve your F-ZERO LICENSE CARD. ", "NOT_RENEW_LICENSE_CARD\t GER", "NOT_RENEW_LICENSE_CARD\t FRA", "NOT_RENEW_LICENSE_CARD\t SPA", "NOT_RENEW_LICENSE_CARD\t ITA", "\x83" "f\x81[\x83^\x82\xCC\x88\xF8\x82\xAB\x8Cp\x82\xAC\x82\xF0\x8Ds\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\x83J\x81[\x83h\x82\xF0\x82\xA8\x8E\xE6\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"Your F-ZERO LICENSE CARD has expired. \nYou can transfer your play data by renewing your F-ZERO LICENSE CARD. ", "CAN_TRANSFER_CARD\t GER", "CAN_TRANSFER_CARD\t FRA", "CAN_TRANSFER_CARD\t SPA", "CAN_TRANSFER_CARD\t ITA", "\x83J\x81[\x83h\x82\xCC\x83\x89\x83" "C\x83Z\x83\x93\x83X\x82\xAA\x90\xD8\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x90V\x82\xB5\x82\xA2\x83J\x81[\x83h\x82\xF0\x8D\xEC\x90\xAC\x82\xB7\x82\xEA\x82\xCE\x81" "A\x83v\x83\x8C\x83" "C\x83" "f\x81[\x83^\x82\xF0\x88\xF8\x82\xAB\x8Cp\x82\xAE\x82\xB1\x82\xC6\x82\xAA\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B"},
    {"Create your F-ZERO LICENSE CARD. \nYour new F-ZERO LICENSE CARD will be issued after the game play. ", "CREATE_CARD\t GER", "CREATE_CARD\t FRA", "CREATE_CARD\t SPA", "CREATE_CARD\t ITA", "\x83J\x81[\x83h\x82\xF0\x8D\xEC\x90\xAC\x82\xB5\x82\xDC\x82\xB7\x81" "B\n\x90V\x82\xB5\x82\xA2\x83J\x81[\x83h\x82\xCD\x83v\x83\x8C\x83" "C\x8FI\x97\xB9\x8C\xE3\x82\xC9\x94r\x8Fo\x82\xB3\x82\xEA\x82\xDC\x82\xB7\x81" "B"},
    {"Playing without the F-ZERO LICENSE CARD. ", "WITHOUT_LICENCE_CARD\t GER", "WITHOUT_LICENCE_CARD\t FRA", "WITHOUT_LICENCE_CARD\t SPA", "WITHOUT_LICENCE_CARD\t ITA", "F-ZERO LICENSE CARD\x82\xF0\x8Eg\x82\xED\x82\xB8\x82\xC9\n\x83v\x83\x8C\x83" "C\x82\xB5\x82\xDC\x82\xB7\x81" "B"},
    {"Playing without the cards. ", "WITHOUT_CARD\t GER", "WITHOUT_CARD\t FRA", "WITHOUT_CARD\t SPA", "WITHOUT_CARD\t ITA", "\x83J\x81[\x83h\x82\xF0\x8Eg\x82\xED\x82\xB8\x82\xC9\x83v\x83\x8C\x83" "C\x82\xB5\x82\xDC\x82\xB7\x81" "B"},
};
char *sel_opponent_wait_texts[2] = {
    "\x91\xCE\x90\xED\x8E\xD2\x82\xAA\x91I\x91\xF0\x92\x86\x82\xC5\x82\xB7\x81" "B",
    "Waiting for your opponent's decision.",
};

typedef struct { f32 x; f32 y; } SelCarMapScale;
typedef struct { f32 x; f32 y; } SelCarMapOffset;
u8 sel_custom_car_models_hidden = 0;
s32 sel_ac_wheel_turn_timer = 0;
u32 sel_ac_menu_previous_move_time = 0;
u8 sel_ac_course_id = 0;
SelCarMapScale sel_car_map_scale;
SelCarMapOffset sel_car_map_offset;
/* Bytes 0x4..0x1F: unknown retail object, no function of this TU reads them. */
struct { f32 value; u8 unused_bytes[0x1C]; } sel_noise_value;
u16 sel_noise_texels[0x200] __attribute__((aligned(32)));
u32 sel_noise_tex_obj[8];
s16 sel_left_right_arrow_side;
SelRect sel_window_cover_rects[4];
SelRect sel_circle_cover_rects[4];
s32 sel_card_all_page;
s32 sel_card_all_prev_page;
s32 sel_card_all_slide_timer;
u32 sel_card_all_data_ready;
u32 sel_challenger_waiting_shown[2];
f32 sel_engine_text_offset[0x67];

/* fzgx:begin sel_disp_vs_player_num_menu */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
void sel_disp_vs_player_num_menu(void) {
    u8 * unused_rodata_ptr;
    RaceSelect *race_setup;
    u32 flags;
    u32 bias_hi;
    f64 bias;
    f32 slide_half;
    f32 unused_local_a;
    f32 ratio;
    f32 unused_local_b;
    f32 unused_local_c;
    f32 unused_local_d;
    f32 unused_local_e;
    f32 unused_local_f;
    u32 unused_local_g;
    f32 dim_alpha;
    f32 shadow_alpha;
    f32 center_x;
    f32 glow_alpha;
    f32 alpha;
    u32 unused_local_h;
    u32 label_image;
    f32 label_z;
    f32 shadow_x;
    u32 unused_local_i;
    f32 shadow_z;
    u32 unused_local_j;
    f32 glow_z;
    u32 unused_local_k;
    u32 glow_image;
    u32 unused_local_l;
    u32 unused_local_m;
    u32 loop_bias_hi;
    f32 dim_scale;
    f32 shadow_scale;
    s16 unused_local_n;
    u32 last_player;
    u32 i;
    s32 count_or_result;
    f32 unused_local_o;
    f32 pulse;
    u32 unused_local_p;
    f32 unused_local_q;
    f32 unused_local_r;
    u32 unused_local_s;
    u32 unused_local_t;
    f32 unused_local_u;
    f32 unused_local_v;
    f64 unused_local_w;
    f32 unused_local_x;
    f32 unused_local_y;
    f32 unused_local_z;
    f32 unused_local_aa;
    f32 unused_local_ab;
    FontDrawPacket packet;
    /* frame */
    u16 unused_halfword;
    int unused_int;
    u16 unused_halfword_a;
    int controller_count;
    u16 unused_halfword_b;
    f32 unused_local_ac;
    int draw_result;
    flags = race_select.slide_flags;
    alpha = (1.0f);
    if ((flags & ~0x7FFFFFFF) != 0 && (flags & 0x8) != 0) {
    bias_hi = 0x43300000;
    bias = (4503601774854144.0);
    slide_half = (f32)race_select.slide_end / 2.0f;
    if ((flags & 0x2) != 0) {
    ratio = 0.0f;
    if (((f32)race_select.slide_value - slide_half) > ratio) {
        ratio = (f32)race_select.slide_value - slide_half;
    }
    ratio = ratio / slide_half;
    if (ratio < 0.0f) {
        alpha = 0.0f;
    } else if ((MAX((f32)race_select.slide_value - slide_half, 0.0f) / slide_half) > 1.0f) {
        alpha = 1.0f;
    } else {
        alpha = MAX((f32)race_select.slide_value - slide_half, 0.0f) / slide_half;
    }
    } else if ((flags & 0x1) != 0) {
    alpha = 1.0f - CLAMP_LOW_FIRST((f32)race_select.slide_value / slide_half, 0.0f, 1.0f);
    }
    } else if (race_select.mode == -1) {
        return;
    }
    dim_scale = (0.200000003f);
    shadow_scale = (0.400000006f);
    dim_alpha = (f32)(dim_scale * alpha);
    shadow_alpha = (f32)(shadow_scale * alpha);
    center_x = (320.0f);
    glow_alpha = (f32)((0.5f) * alpha);
    label_image = SEL_ICON(0x10000 - 24279);
    label_z = (3.0f);
    shadow_x = (323.0f);
    shadow_z = (4.0f);
    glow_z = (5.0f);
    glow_image = SEL_ICON(0x10000 - 24278);
    i = 0;
    loop_bias_hi = 0x43300000;
    while ((s16)i < 3) {
    packet = sprite_default_packet;
    packet.image = label_image;
    packet.flags = 10;
    packet.x = center_x;
    packet.y = (f32)(s32)(198 + i * 40);
    packet.z = label_z;
    packet.alpha = alpha;
    sprite_set_image_rect(&packet, packet.image, 0, (s16)(i * 24), (s16)bitmap_get_image_width(packet.image), 24);
    if ((s32)(last_player = ((s16)i + 1)) > (s32)((s16)sel_count_controllers() - 1)) {
    packet.alpha = dim_alpha;
    }
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = label_image;
    packet.flags = 10;
    packet.x = shadow_x;
    packet.y = (f32)(s32)(201 + i * 40);
    packet.z = shadow_z;
    packet.alpha = shadow_alpha;
    { GXColor clear = {0x00, 0x00, 0x00, 0x00};
    packet.color = clear;
    }
    sprite_set_image_rect(&packet, packet.image, 0, (s16)(i * 24), (s16)bitmap_get_image_width(packet.image), 24);
    controller_count = sel_count_controllers();
    if ((s32)last_player > (s32)((s16)controller_count - 1)) {
    packet.alpha = dim_alpha;
    }
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = glow_image;
    packet.flags = 10;
    packet.x = center_x;
    packet.y = (f32)(s32)(198 + i * 40);
    packet.z = glow_z;
    { GXColor cyan = {0x00, 0xF0, 0xF0, 0xFF};
    packet.color = cyan;
    }
    packet.alpha = glow_alpha;
    sprite_set_image_rect(&packet, packet.image, 0, (s16)(i * 40), (s16)bitmap_get_image_width(packet.image), 40);
    SprToBuf(&packet);
    count_or_result = race_select.player_num;
    if ((s32)last_player == (s32)(race_select.player_num - 1)) {
    packet = sprite_default_packet;
    packet.image = SEL_ICON(0xA127);
    packet.flags = 10;
    packet.x = 320.0f;
    packet.y = (f32)(s32)(198 + i * 40);
    packet.z = 6.0f;
    packet.alpha = alpha;
    packet.color.r = 80;
    packet.color.g = 160;
    packet.color.b = 160;
    pulse = 0.25f + (f32)(0.25f * mathutil_sin((s32)(16384.0f +
        (f32)((65536.0f * (f32)((*(struct SelMenuFrameView *)&game_menu_frame_count).frame_count % 60)) / 60.0f))));
    packet.scale_x *= 1.875f;
    packet.alpha = alpha * pulse;
    packet.scale_y *= 0.555555582f;
    draw_result = SprToBuf(&packet);
    count_or_result = draw_result;
    }
    i++;
    }
}
/* fzgx:end sel_disp_vs_player_num_menu */

/* fzgx:begin sel_disp_class_menu */


void sel_disp_class_menu(void) {
    /* Unused initialized local: retail keeps its initializer (.rodata 0x98..0xA8, the values of sel_disp_vs_debug_text's options). */
    s16 options[8] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x12, 0x13, 0x14};
    FontDrawPacket packet;
    f32 alpha_small;
    f32 alpha_half;
    f32 alpha;
    f32 half;
    f32 clamped;
    u32 flags;
    s32 show_last;
    s16 i;
    static const GXColor clear = {0x00, 0x00, 0x00, 0x00};
    static const GXColor cyan = {0x00, 0xF0, 0xF0, 0xFF};

    show_last = game_progress_is_master_class_unlocked() ? 1 : 0;
    flags = race_select.slide_flags;
    alpha = 1.0f;
    if ((flags & 0x80000000u) && (flags & 4)) {
        half = (f32)race_select.slide_end / 2.0f;
        if (flags & 2) {
            alpha = CLAMP_LOW_FIRST(MAX((f32)race_select.slide_value - half, 0.0f) / half, 0.0f, 1.0f);
        } else if (flags & 1) {
            clamped = CLAMP_LOW_FIRST((f32)race_select.slide_value / half, 0.0f, alpha);
            alpha = 1.0f - clamped;
        }
    } else if (race_select.mode == -1) {
        return;
    }

    alpha_small = 0.4f * alpha;
    alpha_half = 0.5f * alpha;
    for (i = 0; i < 4; i++) {
        if (show_last == 0 && i == 3) {
            continue;
        }

        packet = sprite_default_packet;
        packet.image = SEL_ICON(0xA113);
        packet.flags = 0xA;
        packet.x = 320.0f;
        packet.y = (f32)(0xC6 + i * 0x28);
        packet.z = 3.0f;
        packet.alpha = alpha;
        sprite_set_image_rect(&packet, packet.image, 0, i * 0x18, bitmap_get_image_width(SEL_ICON(0xA113)), 0x18);
        SprToBuf(&packet);

        packet = sprite_default_packet;
        packet.image = SEL_ICON(0xA113);
        packet.flags = 0xA;
        packet.x = 323.0f;
        packet.y = (f32)(0xC9 + i * 0x28);
        packet.z = 4.0f;
        packet.alpha = alpha_small;
        packet.color = clear;
        sprite_set_image_rect(&packet, packet.image, 0, i * 0x18, bitmap_get_image_width(SEL_ICON(0xA113)), 0x18);
        SprToBuf(&packet);

        packet = sprite_default_packet;
        packet.image = SEL_ICON(0xA114);
        packet.flags = 0xA;
        packet.x = 320.0f;
        packet.y = (f32)(0xC6 + i * 0x28);
        packet.z = 5.0f;
        packet.alpha = alpha_half;
        packet.color = cyan;
        sprite_set_image_rect(&packet, packet.image, 0, i * 0x28, bitmap_get_image_width(SEL_ICON(0xA114)), 0x28);
        SprToBuf(&packet);

        if (i == race_select.class_id) {
            packet = sprite_default_packet;
            packet.image = SEL_ICON(0xA127);
            packet.flags = 0xA;
            packet.x = 320.0f;
            packet.y = (f32)(0xC6 + i * 0x28);
            packet.z = 6.0f;
            packet.color.r = 0x50;
            packet.color.g = 0xA0;
            packet.color.b = 0xA0;
            packet.alpha = alpha * (0.25f + 0.25f * mathutil_sin((u32)(s32)(16384.0f + (65536.0f * (f32)(game_menu_frame_count % 60)) / 60.0f)));
            packet.scale_x *= 1.875f;
            packet.scale_y *= 0.5555555820465088f;
            SprToBuf(&packet);
        }
    }
}

/* fzgx:end sel_disp_class_menu */

/* fzgx:begin sel_disp_time_attack_menu */

void sel_disp_time_attack_menu(void) {
    FontDrawPacket pkt;
    f32 alpha;
    u32 flags;
    s16 i;

    flags = race_select.slide_flags;
    alpha = 1.0f;
    if ((flags & 0x80000000) && (flags & 0x10)) {
        f32 half = race_select.slide_end / 2.0f;
        if (flags & 2) {
            alpha = CLAMP_LOW_FIRST(MAX((f32)race_select.slide_value - half, 0.0f) / half, 0.0f, 1.0f);
        } else if (flags & 1) {
            alpha = 1.0f - CLAMP_LOW_FIRST((f32)race_select.slide_value / half, 0.0f, 1.0f);
        }
    } else if (race_select.mode == -1) {
        return;
    }

    for (i = 0; i < 2; i++) {
        pkt = sprite_default_packet;
        pkt.image = SEL_ICON(0xA12D);
        pkt.flags = 10;
        pkt.x = 320.0f;
        pkt.y = 218 + i * 40;
        pkt.z = 3.0f;
        pkt.alpha = alpha;
        sprite_set_image_rect(&pkt, pkt.image, 0, i * 24, bitmap_get_image_width(pkt.image), 24);
        SprToBuf(&pkt);

        pkt = sprite_default_packet;
        pkt.image = SEL_ICON(0xA12D);
        pkt.flags = 10;
        pkt.x = 323.0f;
        pkt.y = 221 + i * 40;
        pkt.z = 4.0f;
        pkt.alpha = 0.4f * alpha;
        {
            GXColor shadow = { 0x00, 0x00, 0x00, 0x00 };
            pkt.color = shadow;
        }
        sprite_set_image_rect(&pkt, pkt.image, 0, i * 24, bitmap_get_image_width(pkt.image), 24);
        SprToBuf(&pkt);

        pkt = sprite_default_packet;
        pkt.image = SEL_ICON(0xA12E);
        pkt.flags = 10;
        pkt.x = 320.0f;
        pkt.y = 218 + i * 40;
        pkt.z = 5.0f;
        pkt.alpha = 0.5f * alpha;
        {
            GXColor glow = { 0x00, 0xF0, 0xF0, 0xFF };
            pkt.color = glow;
        }
        sprite_set_image_rect(&pkt, pkt.image, 0, i * 40, bitmap_get_image_width(pkt.image), 40);
        SprToBuf(&pkt);

        if (i == race_select.setting_cursor) {
            f32 s;
            pkt = sprite_default_packet;
            pkt.image = SEL_ICON(0xA127);
            pkt.flags = 10;
            pkt.x = 320.0f;
            pkt.y = 218 + i * 40;
            pkt.z = 6.0f;
            pkt.color.r = 0x50;
            pkt.color.g = 0xA0;
            pkt.color.b = 0xA0;
            s = mathutil_sin(16384.0f + 65536.0f * (f32)(game_menu_frame_count % 60) / 60.0f);
            s = 0.25f + (f32)(0.25f * s);
            pkt.scale_x *= 1.875f;
            pkt.alpha = alpha * s;
            pkt.scale_y *= 0.5555556f;
            SprToBuf(&pkt);
        }
    }
}
/* fzgx:end sel_disp_time_attack_menu */

/* fzgx:begin sel_disp_vs_debug_text */
void sel_disp_vs_debug_text(RaceSelect *select) {
    /* Unused initialized local: retail keeps its initializer (.rodata 0xB8..0xD0, the values of the cup name table). */
    s16 mode_names[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    s16 page = *(s16 *)((u8 *)select->screen_states + (s16)(mode_current_submode - SMD_SEL_MODE) * 0x94 + 0x14);
    s16 options[8] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x12, 0x13, 0x14};
    char buf[32];
    s16 i;

    if (!(race_select.flags & 0x200)) return;
    switch (race_select.mode) { case 0: break; default: return; }
    switch (page) {
    case 0: {
        GXColor c = {0x00, 0xFF, 0x00, 0x00};
        sprite_draw_rect_outline(c, 0.0f, 59.0f, 1.0f, 82.0f, 77.0f, 1.0f);
        for (i = 0; i < 4; i++) {
            GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(white);
            if (i == select->class_id) {
                GXColor green = {0x00, 0xFF, 0x00, 0x00};
                font_set_color(green);
            }
            font_printf("%s\n", sel_menu_names[options[i]][main_language]);
            {
                GXColor white2 = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(white2);
            }
        }
        break;
    }
    case 1: {
        GXColor c = {0x00, 0xFF, 0x00, 0x00};
        sprite_draw_rect_outline(c, 0.0f, 59.0f, 1.0f, 98.0f, 25.0f, 1.0f);
        sprintf(buf, sel_menu_names[15][main_language], select->player_num);
        font_printf("%s\n", buf);
        break;
    }
    case 2: {
        GXColor c = {0x00, 0xFF, 0x00, 0x00};
        sprite_draw_rect_outline(c, 0.0f, 59.0f, 1.0f, 115.0f, 25.0f, 1.0f);
        sprintf(buf, sel_menu_names[16][main_language], select->car_num);
        font_printf("%s\n", buf);
        break;
    }
    }
}

/* fzgx:end sel_disp_vs_debug_text */

/* fzgx:begin SelModeDisp */



void SelModeDisp(void) {
    s32 active;
    s32 is_master_unlocked;
    s16 mode;
    s32 window_y;
    s32 window_height;
    u32 flags;
    u32 hi;

    font_set_pos((5.0f), (6e+01f));
    font_set_scale((0.5f), (0.7f));
    sel_disp_vs_debug_text(&race_select);

    if (race_select.flags & 0x40000000u) {
        sel_disp_ac_mode_menu();
    } else {
        active = 0;
        is_master_unlocked = (((s32)game_progress_is_master_class_unlocked()) != 0);
        mode = race_select.mode;
        if (mode == 0 || mode == -1) {
            sel_disp_vs_player_num_menu();
        }
        mode = race_select.mode;
        if (mode == 1 || mode == 11 || mode == -1) {
            sel_disp_class_menu();
        }
        mode = race_select.mode;
        if (mode == 2 || mode == -1) {
            sel_disp_time_attack_menu();
        }

        window_height = 0x9e;
        window_y = 0xf0;
        mode = race_select.mode;
        switch (mode) {
        case 1:
        case 11:
            if (is_master_unlocked == 1) {
                window_height = 0xc0;
                window_y = 0x101;
            }
            active = 1;
            break;
        case 2:
            window_height = 0x78;
            active = 1;
            break;
        case 0:
            active = 1;
            break;
        default:
            if (mode == -1) {
                flags = race_select.slide_flags;
                hi = flags & 0x80000000u;
                if (hi && (flags & 4)) {
                    if (is_master_unlocked == 1) {
                        window_height = 0xc0;
                        window_y = 0x101;
                    }
                } else if ((hi != 0) && (flags & 0x10)) {
                    window_height = 0x78;
                }
                active = 1;
            }
            break;
        }

        if (active == 1) {
            sels_disp_menu_window(0x140, window_y, 0x136, window_height, 0xa, (9.0f), (1.0f));
        }
        sel_disp_mode_common();
    }
}


/* fzgx:end SelModeDisp */

/* fzgx:begin sel_disp_mode_common */
void sel_disp_mode_common(void) {
    RaceSelectScreen *item;
    s16 i;
    s16 index;
    s32 found;

    item = &race_select.screen_states[(s32)mode_current_submode - SMD_SEL_MODE];
    SelS_DispSpriteBG();
    sel_disp_mode_menu();
    sel_disp_mode_title();
    sels_disp_message_bar(sel_get_message(4, (s16)main_language));
    SelS_DispPolygonBG((void *)1);

    if ((race_select.flags & 0x200) == 0) {
        found = 0;
        for (i = 0; i < 4; i++) {
            if (pad_status[i].err != -1 &&
                PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31) &&
                (((SelPadButtons *)&pad_buttons)[i].held_buttons >> 8) & 1) {
                found = 1;
                break;
            }
        }

        index = item->step;
        if (item->cursors[index].value == 0 &&
            (s16)sel_count_controllers() < 2 &&
            found == 1) {
            sels_disp_button_guide(0);
            font_reset();
            font_set_scale((0.6666667f), (0.6666667f));
            font_enable_flags((u32)1 << 31);
            font_set_align(1);
            font_set_pos((3.2e+02f), (431.0f));
            font_printf(sel_get_message(0x18, (s16)main_language));
        } else {
            sels_disp_button_guide(SEL_PAL(0x28000000, 0x24000000));
        }
    } else {
        sels_disp_button_guide(SEL_PAL(0x28000000, 0x24000000));
    }
}
/* fzgx:end sel_disp_mode_common */

/* fzgx:begin sel_disp_ac_mode_menu */

#define WAVE() mathutil_sin((s32)(16384.0f + (f32)(65536.0f * (f32)(game_menu_frame_count % 60)) / 60.0f))

#define DRAW() SprToBuf(&packet)

#define COLOR(c, v) packet.color.c = (u8)((v) + (f32)((v) * WAVE()))

/* Unknown retail object: .rodata 0x120..0x128, two zero words of a function the link stripped. No surviving reader. */
static const u32 unknown_retail_rodata_120[2] = {0x00000000, 0x00000000};
void sel_disp_ac_mode_menu(void) {
    RaceSelectScreen *item;
    s32 selected;
    s16 kind;
    FontDrawPacket packet;
    u32 current;
    s32 countdown;
    s32 angle;
    selected = 0;
    item = &race_select.screen_states[(s16)(mode_current_submode - SMD_SEL_MODE)];
    kind = item->cursors[item->step].value;
    if (kind == 9) selected = 1;
    else if (kind == 10) selected = 0;
    sels_disp_time_left();
    sel_disp_mode_title();
    sels_disp_message_bar(sel_get_message(4, (s16)main_language));
    SelS_DispSpriteBG();
    SelS_DispPolygonBG((void *)1);
    sels_disp_ac_button_guide(0x40800000,1);
    packet = sprite_default_packet;
    packet.image = 0x9f42;
    packet.x = 61.0f;
    packet.y = 81.0f;
    packet.z = 110.0f;
    packet.alpha = 0.5f;
    if (!selected) packet.color.r = packet.color.g = packet.color.b = 0;
    else {
        COLOR(r, 40.0f);
        COLOR(g, 80.0f);
        COLOR(b, 80.0f);
    }
    sprite_draw_nine_slice(&packet, 210.0f, 230.0f, 1.0f, 1.0f);
    DRAW();
    packet = sprite_default_packet;
    packet.image = 0x9f42;
    packet.x = 367.0f;
    packet.y = 81.0f;
    packet.z = 110.0f;
    packet.alpha = 0.5f;
    if (selected) packet.color.r = packet.color.g = packet.color.b = 0;
    else {
        COLOR(r, 40.0f);
        COLOR(g, 80.0f);
        COLOR(b, 80.0f);
    }
    sprite_draw_nine_slice(&packet, 210.0f, 230.0f, 1.0f, 1.0f);
    DRAW();
    packet = sprite_default_packet;
    packet.image = 0x9f26;
    packet.x = 55.0f;
    packet.y = 76.0f;
    packet.z = 100.0f;
    packet.flags = 5;
    sprite_draw_nine_slice_tiled(&packet,30,30,220,240);
    packet.x = 365.0f;
    packet.flags = 5;
    sprite_draw_nine_slice_tiled(&packet,30,30,220,240);
    packet = sprite_default_packet;
    packet.image = 0x9f1e;
    packet.x = 75.0f;
    packet.y = 117.0f;
    packet.z = 100.0f;
    packet.flags = 5;
    DRAW();
    font_set_align(1);
    font_set_z(1.0f);
    font_set_scale(0.45833334f,0.45833334f);
    font_set_pos(165.0f,155.0f);
    font_printf(sel_get_message(16,(s16)main_language));
    packet = sprite_default_packet;
    packet.image = 0x9f0c;
    packet.x = 87.0f;
    packet.y = 184.0f;
    packet.z = 90.0f;
    packet.flags = 5;
    DRAW();
    packet = sprite_default_packet;
    packet.image = 0x9f1f;
    packet.x = 381.0f;
    packet.y = 100.0f;
    packet.z = 90.0f;
    packet.flags = 5;
    DRAW();
    font_set_align(1);
    font_set_z(1.0f);
    font_set_scale(0.45833334f,0.45833334f);
    font_set_pos(475.0f,174.0f);
    font_printf(sel_get_message(17,(s16)main_language));
    packet = sprite_default_packet;
    packet.x = 423.0f;
    packet.y = 194.0f;
    packet.z = 90.0f;
    packet.image = 0x9f0d;
    packet.flags = 5;
    DRAW();
    if (sel_ac_menu_previous_move_time != (current = race_select.cursor_move_time[(s16)race_select.port])) {
        sel_ac_menu_previous_move_time = current;
        sel_ac_wheel_turn_timer = 10;
    }
    countdown = sel_ac_wheel_turn_timer - 1;
    countdown = countdown < 0 ? 0 : countdown > 10 ? 10 : (u32)sel_ac_wheel_turn_timer - 1;
    sel_ac_wheel_turn_timer = countdown;
    if (selected) {
        angle = (s32)(8192.0f * mathutil_sin((s32)((f32)(65536.0f * (f32)(countdown % 20)) / 20.0f)));
    } else {
        angle = (s32)(-8192.0f * mathutil_sin((s32)((f32)(65536.0f * (f32)(countdown % 20)) / 20.0f)));
    }
    sel_disp_ac_steering_wheel(0,angle);
    packet = sprite_default_packet;
    packet.image = 12;
    packet.x = 320.0f;
    packet.y = 362.0f;
    packet.z = 90.0f;
    packet.flags = 10;
    sprite_draw_nine_slice(&packet, 524.0f, 72.0f, 11.0f, 11.0f);
    font_reset();
    font_set_align(1);
    font_set_z(1.0f);
    font_enable_shadow();
    font_set_spacing(0.0f,0.9f);
    font_set_scale(0.5416667f,0.5416667f);
    if (selected) {
        if (main_language == LANGUAGE_ENGLISH) {
            font_set_spacing(-4.0f,0.9f);
            font_set_pos(320.0f,334.0f);
        } else {
            font_set_spacing(0.0f,0.9f);
            font_set_pos(320.0f,341.0f);
        }
        font_print((sel_get_message(19,(s16)main_language)));
    } else {
        if (main_language == LANGUAGE_ENGLISH) font_set_spacing(-6.0f,0.9f);
        else font_set_spacing(0.0f,0.9f);
        font_set_scale(0.625f,0.625f);
        font_set_pos(320.0f,346.0f);
        font_print(sel_get_message(20,(s16)main_language));
    }
}
#undef WAVE
#undef DRAW
#undef COLOR
/* fzgx:end sel_disp_ac_mode_menu */

/* fzgx:begin sel_disp_ac_steering_wheel */
void sel_disp_ac_steering_wheel(s32 x_offset, s32 angle) {
    FontDrawPacket pkt;
    s32 phase;
    s32 i;
    s32 count;
    f32 top;

    pkt = sprite_default_packet;
    pkt.x = 320.0f + (f32)x_offset;
    pkt.y = 211.0f;
    pkt.image = 0x9F17;
    pkt.rotation_z = angle;
    pkt.flags = 0xA;
    SprToBuf(&pkt);
    count = (bitmap_get_image_height(0x9F2C) >> 3) & 0x1FFF;
    top = 161.0f;
    i = 0;
    phase = 0;
    while (i < count) {
        pkt = sprite_default_packet;
        pkt.image = 0x9F2C;
        sprite_set_image_rect(&pkt, pkt.image, 0, (s16)(((f32)i * (f32)bitmap_get_image_height(0x9F2C)) / (f32)count),
                   (s16)bitmap_get_image_width(0x9F2C), (s16)((f32)bitmap_get_image_height(0x9F2C) / (f32)count));
        pkt.x = (f32)(x_offset + 0x11C);
        pkt.y = top + ((f32)i * (f32)bitmap_get_image_height(0x9F2C)) / (f32)count;
        if (game_frame_count % 120 < 60) {
            pkt.color.g = (s8)(192.0f * (1.0f + mathutil_sin((s32)(65536.0f * (f32)((game_frame_count + phase) % 60) / 60.0f))) / 2.0f);
        } else {
            pkt.color.g = 0;
        }
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.image = 0x9F2C;
        sprite_set_image_rect(&pkt, pkt.image, 0, (s16)(((f32)i * (f32)bitmap_get_image_height(0x9F2C)) / (f32)count),
                   (s16)bitmap_get_image_width(0x9F2C), (s16)((f32)bitmap_get_image_height(0x9F2C) / (f32)count));
        pkt.x = (f32)(x_offset + 0x144);
        pkt.y = top + ((f32)i * (f32)bitmap_get_image_height(0x9F2C)) / (f32)count;
        if (game_frame_count % 120 >= 60) {
            pkt.color.g = (s8)(192.0f * (1.0f + mathutil_sin((s32)(65536.0f * (f32)((game_frame_count + phase) % 60) / 60.0f))) / 2.0f);
        } else {
            pkt.color.g = 0;
        }
        pkt.flags = 0x80000;
        SprToBuf(&pkt);
        phase -= 5;
        i += 1;
    }
}
/* fzgx:end sel_disp_ac_steering_wheel */

/* fzgx:begin SelCourseDisp */
/* LOST CODE (docs/LOST_CODE.md): the function that used 0.07 is gone. Only that number is left.
 * STRIPPED-FUNCTION STAND-IN, not original code (a stand-in the link strips).
 * Pool 0x1D4: 0.07f, the only trace of a function the linker stripped here. F-Zero AX (disc GFZJ8P Rev C,
 * fzD.sel.rel, 0x90012958) still has a small size-pulse helper in this place that uses the same number, but
 * GX shows nothing else of it, so its body is not written here. */
static void sel_stripped_pulse(f32 *f) {
    *f = 0.07f;
}

/* Debug text for the course select screen: all cups, the four basic cups, or the chosen cup and course. The
 * counterpart of sel_disp_vs_debug_text, which does the same for the mode select screen.
 * REVIEW NOTE: inferred. Nothing in GX calls it and the linker strips it. GX keeps its traces: the five strings at
 * .data 0x5E30, the row table and nine colours at .rodata 0x330 and the six sizes after them, in this order. The
 * rows pick the cup names of sel_menu_names.
 * F-Zero AX (disc GFZJ8P Rev C, fzD.sel.rel, 0x90012a88) has a function with the same traces in the same place,
 * called by the counterpart of SelCourseDisp. It showed the branches, the loop bounds and which field each line
 * prints; the fields here are GX's own, which sit 4 bytes later than in AX. */
static void sel_disp_debug_course_select(CourseSelectPanel *panel) {
    s16 page = *(s16 *)(panel->items + (s16)(mode_current_submode - SMD_SEL_MODE) * 0x94 + 0x14);
    s16 rows[11] = {0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x21, 0x22};
    s16 i;

    switch (page) {
    case 0:
        if (race_select.flags & 0x200) {
            GXColor c = {0x00, 0xFF, 0x00, 0x00};
            sprite_draw_rect_outline(c, 0.0f, 87.0f, 1.0f, 119.0f, 141.0f, 1.0f);
            font_reset();
            font_set_pos(5.0f, 60.0f);
            font_set_scale(0.5f, 0.7f);
            font_printf("\n\n");
            for (i = 0; i < 11; i++) {
                GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(white);
                if (i == panel->cup) {
                    GXColor green = {0x00, 0xFF, 0x00, 0x00};
                    font_set_color(green);
                }
                font_printf("%s\n", sel_menu_names[rows[i]][main_language]);
                {
                    GXColor white2 = {0xFF, 0xFF, 0xFF, 0x00};
                    font_set_color(white2);
                }
            }
        } else if (!(race_select.flags & 0x40000000)) {
            GXColor c = {0x00, 0xFF, 0x00, 0x00};
            sprite_draw_rect_outline(c, 0.0f, 87.0f, 1.0f, 119.0f, 77.0f, 1.0f);
            font_reset();
            font_set_pos(5.0f, 60.0f);
            font_set_scale(0.5f, 0.7f);
            font_printf("\n\n");
            for (i = 1; i < 5; i++) {
                GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(white);
                if (i == panel->cup) {
                    GXColor green = {0x00, 0xFF, 0x00, 0x00};
                    font_set_color(green);
                }
                font_printf("%s\n", sel_menu_names[rows[i]][main_language]);
                {
                    GXColor white2 = {0xFF, 0xFF, 0xFF, 0x00};
                    font_set_color(white2);
                }
            }
        }
        break;
    case 1: {
        GXColor c = {0x00, 0xFF, 0x00, 0x00};
        sprite_draw_rect_outline(c, 0.0f, 160.0f, 1.0f, 163.0f, 43.0f, 1.0f);
        font_reset();
        font_set_pos(5.0f, 130.0f);
        font_set_scale(0.5f, 0.7f);
        font_printf("\n\n");
        font_printf("%s", sel_menu_names[rows[panel->cup]][main_language]);
        if (panel->cup == 0) {
            font_printf("\n");
        } else {
            font_printf("[%d]\n", panel->cup_course);
        }
        font_printf("%2d:%s\n", panel->course, background_venue_names[background_index_by_course[panel->course]]);
        break;
    }
    }
}

void SelCourseDisp(void) {
    s16 mode;
    u8 font_index;
    u16 count;
    RaceSelect *state;
    s32 ready;
    s32 flag;
    RaceSelect *state2;
    FontDrawPacket draw;
    mode = sel_get_screen_step( &race_select, (s32)mode_current_submode);
    ready = 0;
    SelS_DispSpriteBG();
    SelS_DispPolygonBG((void *)1);
    if (mode == 1 || (race_select.flags & 0x40000000)) {
        if (!(race_select.flags & 0x80000000)) ready = 1;
    }
    state = &race_select;
    if (state->flags & 0x40000000) {
        count = sel_course_decide_frames;
        if (count != 0 && (f64)count < (90.0)) {
            draw = sprite_default_packet;
            font_index = background_index_by_course[sel_ac_course_id];
            draw.image = sel_course_image_ids[background_venue_ids[font_index]];
            if ((f64)count > (67.5)) {
                draw.alpha = (f32)((22.5) - (f64)count) / (22.5f);
            }
            draw.z = (0.00999999978f);
            SprToBuf(&draw);
            font_reset();
            font_set_type(8);
            font_set_vertex_callback(sprite_outline_callback);
            font_set_vertex_callback_param((0.0f));
            font_enable_flags(0x80000000);
            font_set_align(1);
            font_set_scale((0.916666687f), (0.916666687f));
            font_set_spacing((2.0f), (0.0f));
            font_set_pos((320.0f), (240.0f));
            font_set_z((9.99999975e-05f));
            state2 = &race_select;
            font_print(background_venue_names[background_index_by_course[state2->course]]);
            font_reset();
            font_set_vertex_callback(sprite_outline_callback);
            font_set_vertex_callback_param((0.0f));
            font_enable_flags(0x80000000);
            font_set_align(1);
            font_set_spacing((2.0f), (0.0f));
            font_set_scale((0.666666687f), (0.666666687f));
            font_set_pos((320.0f), (278.0f));
            font_set_z((9.99999975e-05f));
            font_print(background_course_names_by_language[state2->course][main_language]);
            font_reset();
            font_set_type(0x2a);
            font_set_vertex_callback(sprite_outline_callback);
            font_set_align(1);
            font_set_pos((320.0f), (316.0f));
            font_set_z((9.99999975e-05f));
            font_print("\x82\xC9\x8C\x88\x92\xE8\x82\xB5\x82\xDC\x82\xB5\x82\xBD");
        } else {
            sel_ac_course_id = (u8)race_select.course;
        }
        if (state->flags & 0x200) {
            sels_disp_time_left();
            if (race_select.mode == 0xa) sels_disp_ac_button_guide(0x48800000, 0);
            else sels_disp_ac_button_guide(0x40800000, 0);
            switch (mode) {
            case 0:
                sel_disp_cup_title();
                sels_disp_message_bar(sel_get_message(5, (s16)main_language));
                break;
            case 1:
                sel_disp_ac_course_menu( &race_select, (u32)ready);
                sel_disp_course_title();
                if (race_select.screen_states->opponent_waiting != 0) {
                    sel_disp_opponent_wait_message();
                    sels_disp_message_bar((void *)sels_wait_messages[main_language]);
                } else if (race_select.mode == 0xa) {
                    sels_disp_message_bar(sel_get_message(7, (s16)main_language));
                } else {
                    sels_disp_message_bar(sel_get_message(6, (s16)main_language));
                }
                sels_disp_ac_card_icons();
                break;
            }
        } else {
            sels_disp_time_left();
            if (race_select.mode == 0xa) sels_disp_ac_button_guide(0x48800000, 0);
            else sels_disp_ac_button_guide(0x40800000, 0);
            sel_disp_ac_course_menu( &race_select, (u32)ready);
            sel_disp_course_title();
            if (race_select.screen_states->opponent_waiting != 0) {
                sel_disp_opponent_wait_message();
                sels_disp_message_bar((void *)sels_wait_messages[main_language]);
            } else if (race_select.mode == 0xa) {
                sels_disp_message_bar(sel_get_message(7, (s16)main_language));
            } else {
                sels_disp_message_bar(sel_get_message(6, (s16)main_language));
            }
            sels_disp_ac_card_icons();
        }
    } else {
        switch (mode) {
        case 0:
#if VERSION == VERSION_JPN
            sels_disp_button_guide(0x28000000);
#else
            if (state->flags & 0x20) sels_disp_button_guide(SEL_PAL(0x08000000, 0x04000000));
            else sels_disp_button_guide(SEL_PAL(0x28000000, 0x24000000));
#endif
            sel_disp_cup_menu( &race_select);
            sel_disp_cup_title();
            sels_disp_message_bar(sel_get_message(5, (s16)main_language));
            break;
        case 1:
            flag = (background_index_by_course[state->course] == 1 || background_index_by_course[state->course] == 0x11) && ((u8)game_progress_is_music_owned(0) != 0);
            if (flag == 0 && background_index_by_course[state->course] == 4) game_progress_is_music_owned(1);
            if (race_select.mode == 2) {
                u32 out;
                if ((memcard_is_card_inserted(0) != 0 || memcard_is_card_inserted(1) != 0) && ghost_is_list_requested() != 0 && ghost_count_for_course() != 0) out = SEL_PAL(0x28C00000, 0x24200000);
                else if (memcard_is_card_inserted(0) != 0 || memcard_is_card_inserted(1) != 0) out = SEL_PAL(0x28800000, 0x24400000);
                else out = SEL_PAL(0x28000000, 0x24000000);
                sels_disp_button_guide(out);
            } else sels_disp_button_guide(SEL_PAL(0x28000000, 0x24000000));
            sel_disp_course_menu( &race_select, (u32)ready);
            sel_disp_course_title();
            sels_disp_message_bar(sel_get_message(6, (s16)main_language));
            break;
        }
    }
    if ((race_select.mode == 2 || race_select.mode == 0xa) && mode == 1) ghost_update_select_menu();
}
/* fzgx:end SelCourseDisp */

/* fzgx:begin sel_disp_car_name_grid */
void sel_disp_car_name_grid(RaceSelect *select, f32 x, f32 y, f32 sx, f32 sy) {
    s16 k;
    s16 i;
    s16 j;
    s16 index;
    SelNameGridCell *cell;
    u32 flags;
    u32 buf[9];
    GXColor *colors;
    f32 fx;
    f32 fy;
    s16 cx;
    s16 cy;
    static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};

    
    
    font_set_z((2.0f));
    for (i = 0; i < sel_car_map_row_num; i++) {
        for (j = 0; j < sel_car_map_col_num; j++) {
            fx = (f32)j * sx;
            fy = (f32)i * sy;
            font_set_pos(x + fx, y + fy);
            cell = &(*(SelNameGridCell (*)[][19])&sel_car_map)[i][j];
            flags = cell->flags;
            if (flags & 0x40000000) {
                continue;
            }
            if (flags & 0x80000000) {
                font_printf((const char *)("%s\n"), "???");
            } else if (flags & 0x20000000) {
                font_printf((const char *)("MemCard%d\n"), cell->id - 0x29);
            } else {
                font_printf((const char *)("%s\n"), ((char *)car_get_name(cell->id, (s16)(*(u32 *)&main_language), buf)));
            }
        }
    }
    font_set_z((1.0f));
    colors = sel_car_name_grid_colors;
    for (k = 0; k < 4; k++) {
        index = select->players[k].car;
        if (index == -1) {
            continue;
        }
        font_set_color(colors[k]);
        sel_find_car_cell(&cx, &cy, index, 0);
        fx = (f32)cx * sx;
        fy = (f32)cy * sy;
        font_set_pos(x + fx, y + fy);
        cell = &(*(SelNameGridCell (*)[][19])&sel_car_map)[cy][cx];
        flags = cell->flags;
        if (flags & 0x40000000) {
            continue;
        }
        if (flags & 0x80000000) {
            font_printf((const char *)("%s\n"), "???");
        } else if (flags & 0x20000000) {
            font_printf((const char *)("MemCard%d\n"), cell->id - 0x29);
        } else {
            font_printf((const char *)("%s\n"), ((char *)car_get_name(cell->id, (s16)(*(u32 *)&main_language), buf)));
        }
    }
    font_set_color(white);
}


/* LOST CODE (docs/LOST_CODE.md): a debug report about memory cards and pads is gone. Only its strings are left.
 * STRIPPED-FUNCTION STAND-IN, not original code (a stand-in the link strips).
 * .data 0x5E6C..0x5EBA: debug strings that no retail function reads (a stripped memory card and pad
 * report after sel_disp_car_name_grid). F-Zero AX (disc GFZJ8P Rev C, fzD.sel.rel and fz.sel.rel) has neither the function nor
 * the strings, so nothing shows its body. */
static void sel_stripped_card_report(const char **s) {
    s[0] = "[ %s ]\n\n";
    s[1] = "None";
    s[2] = "MemCard %d";
    s[3] = "%%-%ds";
    s[4] = "------\n";
    s[5] = "Pad[%1d]:";
    s[6] = "(%2d)%1d%s\n";
    s[7] = "OK";
    s[8] = "  ";
}
/* fzgx:end sel_disp_car_name_grid */

/* fzgx:begin SelCarMapDisp */
void SelCarMapDisp(void) {
    if ((race_select.flags & 0x40000000) != 0 &&
        sels_use_normal_car_map == 0) {
        sel_disp_car_map_ac();
    } else {
        sel_disp_car_map();
    }
}
/* fzgx:end SelCarMapDisp */

/* fzgx:begin sel_disp_car_map_ac */
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone, perhaps the memory card and pad
 * report.
 * STRIPPED-FUNCTION STAND-IN, not original code (a stand-in the link strips).
 * Pool 0x26C..0x270: constants of a function the linker stripped. No retail code reads them. They stand where the
 * report with the strings at .data 0x5E6C was, so they may be that function's. F-Zero AX (disc GFZJ8P Rev C,
 * fzD.sel.rel) has nothing between the counterparts of sel_disp_car_name_grid and SelCarMapDisp. */
static void sel_stripped_report_sizes(f32 *f) {
    f[0] = 0.75f;
    f[1] = 250.0f;
}

void sel_disp_car_map_ac(void) {
    s16 idx = race_select.port;
    s16 val = race_select.players[(s16)idx].car;

    sels_disp_time_left();
    font_reset();
    if ((race_select.flags & 0x80000000) == 0) {
        sel_car_map_scale.x = sel_car_map_scale.y = (1.0f);
        sel_disp_car_map_view();
        sel_disp_car_view_ac();
        sel_disp_pilot_view_ac();
        sel_disp_car_cardt(val);
    }
    sel_disp_car_cursors();
    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_ac_bg_objects();
    sels_disp_ac_card_icons();
    sels_disp_ac_card_lights();
    sel_disp_car_map_cells_ac();
    sel_disp_car_title();
    sel_disp_left_right_arrows( &race_select, 0xac);
    if (race_select.screen_states->opponent_waiting != 0) {
        sel_disp_opponent_wait_message();
        sels_disp_message_bar((void *)sels_wait_messages[main_language]);
    } else {
        sels_disp_message_bar((sel_get_message(8, (s16)main_language)));
    }
    sels_disp_ac_button_guide(0x40800000, 0);
    sels_disp_bottom_frame_1p(0, 1, 0, (0.0f));
    sels_disp_car_name( (s16)(0xd5), (s16)(0x16e - (main_language == LANGUAGE_JAPANESE ? 0 : (val > 0x28 ? 4 : 7))), (s32)(6), (s32)(val), (s32)(0), idx, (s32)(0), (1.0f), (1.0f));
    sels_disp_car_name_translated(0xd5, 0x163, (0.5f), (0.5f), 1, val, (s16)main_language, idx, 0);
    sels_disp_car_param_graph(0x1f9, 0x181, val, idx, 0);
    sels_disp_car_weight(idx, 0, 1);
    sels_disp_car_ratings(val, idx, 0, (373.0f), (354.0f), (68.0f), (1.0f), (1.0f));
}
/* fzgx:end sel_disp_car_map_ac */

/* fzgx:begin sel_disp_car_map */
void sel_disp_car_map(void) {
    RaceSelect *state;
    u32 flags;
    s16 port;
    u32 is_fading_in;
    f32 progress_or_width;
    f32 sx, width, sy;
    f32 count;
    f32 x, y;
    u32 scratch[8];
    s16 col, row, col2, row2;
    s16 i;
    s16 p;
    s16 machine;
    u8 slot;
    s32 offset;
    port = race_select.port;
    is_fading_in = fade_is_fade_in();
    if ((s32)is_fading_in == 0) {
        progress_or_width = fade_get_progress();
        if (progress_or_width >= 0.8666666746139526f) return;
    }
    sels_disp_time_left();
    font_reset();
    state = &race_select;
    if (state->flags & 0x80000000) {
        width = -1.0f;
        font_set_pos(140.0f, 50.0f);
        font_get_glyph_size(&x, &y);
        x = 1.0f;
        y *= 0.1f;
        for (i = 0; i < 41; i++) {
            progress_or_width = font_get_width((const char *)car_get_name(i, (s16)main_language, &scratch));
            if (width < progress_or_width) width = progress_or_width;
        }
        #define XS ((620.0f - (f32)((count - 1.0f)*x)) / (width * count))
        #define YS ((160.0f - (f32)((count - 1.0f)*y)) / (24.0f * count))
        count = (f32)sel_car_map_col_num;
        sx = 1.0f;
        if (XS < sx) {
            count = (f32)sel_car_map_col_num;
            sx = XS;
        }
        count = (f32)sel_car_map_row_num;
        sy = 1.0f;
        if (YS < sy) {
            count = (f32)sel_car_map_row_num;
            sy = YS;
        }
        font_set_scale(sx, sy);
        sel_disp_car_name_grid( &race_select, 10.0f, 100.0f, x + (f32)(width*sx), y + (f32)(24.0f*sy));
    }
    SelS_DispSpriteBG();
    sels_disp_bottom_clasps();
    if (state->flags & 0x20000000) {
        RaceSelect *select = &race_select;
        struct SelMapRow *table;
        machine = select->players[(s16)port].car;
        sel_find_car_cell(&col, &row, machine, 0);
        table = (struct SelMapRow *)&sel_car_map;
        flags = (table[row].entry[col].flags & 0x80000000) != 0;
        sels_disp_bottom_frame_1p(1, 0, 1, 1.0f);
        sel_disp_car_pilot_windows();
        /* unavailable machines have no detail panel */
        if (!(machine >= 41 && machine <= 48 && mode_current_submode == SMD_SEL_CUST_LOAD)) {
            if (!(state->flags & 0x80000000)) {
                offset = main_language == LANGUAGE_JAPANESE ? 0 : (machine > 40 ? 4 : 7);
                sels_disp_car_name(263, 366 - offset, 6, machine, LANGUAGE_ENGLISH, port, flags, 1.0f, 1.0f);
            }
            sels_disp_car_name_translated(263, 355, 0.5f, 0.5f, 1, machine, (s16)main_language, port, flags);
            sels_disp_car_weight(port, flags, 0);
            sels_disp_car_ratings(machine, port, flags, 384.0f, 354.0f, 72.0f, 1.0f, 1.0f);
            offset = screen_is_wide() ? 72 : 88;
            sels_disp_pilot_name(640.0f - (f32)offset - 2.0f, 411, 1, machine, flags, 0.5f, 0.5833333134651184f);
            offset = screen_is_wide() ? 72 : 88;
            sels_disp_pilot_name_japanese_fit((s32)(640.0f - (f32)offset - 2.0f), 430, 1, machine, (s16)main_language, flags, 148, 0.6f, 0.6f);
            if (!(state->flags & 0x80000000)) sel_disp_pilot_view();
        }
    } else {
        sel_disp_player_windows();
        for (p = 0; p < 4; p++) {
            machine = race_select.players[p].car;
            slot = sels_get_player_order(p);
            if (machine >= 41 && machine <= 48 && mode_current_submode == SMD_SEL_CUST_LOAD) continue;
            sel_find_car_cell(&col2, &row2, machine, 0);
            flags = ((SelCarMapCell *)((u8 *)&sel_car_map + row2 * 0x98 + col2 * 8))->flags >> 31;
            if (machine != -1) {
                sel_disp_player_window_covers(p, slot);
                sel_disp_player_window_car(p, slot, flags);
            }
        }
        for (slot = (u8)race_select.player_num; slot < 4; slot++) sel_disp_player_window_covers(-1, slot);
        if (!(state->flags & 0x80000000)) sel_disp_player_window_pilots();
    }
    sel_disp_car_title();
    sels_disp_message_bar(sel_get_message(8, (s16)main_language));
    if (state->flags & 0x20000000) {
        flags = SEL_PAL(0x28000000, 0x24000000);
        if (memcard_is_card_inserted(0) != 0 || memcard_is_card_inserted(1) != 0) flags |= SEL_PAL(0x80000, 0x40000);
        sels_disp_button_guide(flags);
    }
    if ((state->flags & 0x20000000) && !(state->flags & 0x80000000)) sel_disp_car_view();
    if (!(state->flags & 0x80000000)) {
        sel_car_map_scale.y = 1.0f;
        sel_car_map_scale.x = 1.0f;
        sel_disp_car_map_cells();
        sel_disp_car_cursors();
        sel_disp_car_map_view();
    }
    if (sel_is_slot_a_garage_loaded || sel_garage_loaded_flags.is_slot_b_loaded) sels_disp_polygon_bg_reduced( (void*)(s32)(1));
    else SelS_DispPolygonBG((void *)1);
}
#undef XS
#undef YS
/* fzgx:end sel_disp_car_map */

/* fzgx:begin sel_disp_player_windows */
void sel_disp_player_windows(void) {
 FontDrawPacket pkt;
 const FontDrawPacket *font;
 f32 y;
 f32 frame_z;
 f32 shade_alpha;
 f32 shade_z;
 s32 x;
 s16 i;
 static const GXColor black = {0x00, 0x00, 0x00, 0xFF};
 pkt = sprite_default_packet;
 pkt.image = 18;
 pkt.x = 17.0f;
 pkt.y = 338.0f;
 pkt.z = 150.0f;
 pkt.scale_x *= 75.0f;
 pkt.scale_y *= 15.0f;
 pkt.alpha = 0.7f;
 pkt.color = black;
 SprToBuf(&pkt);
 pkt = sprite_default_packet;
 pkt.image = 0x9D05;
 pkt.x = 0.0f;
 pkt.y = 317.0f;
 pkt.z = 4.0f;
 SprToBuf(&pkt);
 sel_disp_player_window_numbers();
 if (screen_is_wide()) {
 pkt = sprite_default_packet;
 pkt.image = SEL_ICON(0x9D11);
 pkt.x = -106.0f;
 pkt.y = 318.0f;
 sprite_draw_tiled( &pkt, 106.0f, 5.0f);
 pkt = sprite_default_packet;
 pkt.image = SEL_ICON(0x9D11);
 pkt.x = -106.0f;
 pkt.y = 333.0f;
 sprite_draw_tiled( &pkt, 106.0f, 5.0f);
 pkt = sprite_default_packet;
 pkt.image = SEL_ICON(0x9D11);
 pkt.x = 640.0f;
 pkt.y = 318.0f;
 sprite_draw_tiled( &pkt, 106.0f, 5.0f);
 pkt = sprite_default_packet;
 pkt.image = SEL_ICON(0x9D11);
 pkt.x = 640.0f;
 pkt.y = 333.0f;
 sprite_draw_tiled( &pkt, 106.0f, 5.0f);
 pkt = sprite_default_packet;
 pkt.image = 0x9D12;
 pkt.x = -87.0f;
 pkt.y = 318.0f;
 pkt.z = 0.09f;
 SprToBuf(&pkt);
 pkt.x = -11.0f;
 SprToBuf(&pkt);
 pkt.x = 645.0f;
 SprToBuf(&pkt);
 pkt.x = 721.0f;
 SprToBuf(&pkt);
 }
 font = &sprite_default_packet;
 y = 330.0f; frame_z = 0.99f; shade_z = 3.0f; shade_alpha = 0.7f;
 i = 0; x = 11;
 while (i < 4) {
 pkt = *font;
 pkt.image = 0x9D04;
 pkt.x = (f32)x;
 pkt.y = y;
 pkt.z = frame_z;
 SprToBuf(&pkt);
 pkt = *font;
 pkt.image = SEL_ICON(0x9D0F);
 pkt.y = y;
 pkt.x = (f32)x;
 pkt.z = shade_z;
 pkt.alpha = shade_alpha;
 { GXColor black = {0x00, 0x00, 0x00, 0xFF};
 pkt.color = black;
 }
 SprToBuf(&pkt);
 x += 150; i++;
 }
}
/* fzgx:end sel_disp_player_windows */

/* fzgx:begin sel_disp_mode_title */
void sel_disp_mode_title(void) {
    FontDrawPacket local = sprite_default_packet;

    local.image = 0x9A15;
    local.x = (167.0f);
    local.y = (38.0f);
    local.z = (9e+01f);
    local.flags = 0xA;
    SprToBuf(&local);
}
/* fzgx:end sel_disp_mode_title */

/* fzgx:begin sel_disp_cup_title */
void sel_disp_cup_title(void) {
    FontDrawPacket local = sprite_default_packet;

    local.image = 0x9A13;
    local.x = (167.0f);
    local.y = (38.0f);
    local.z = (9e+01f);
    local.flags = 0xA;
    SprToBuf(&local);
}
/* fzgx:end sel_disp_cup_title */

/* fzgx:begin sel_disp_course_title */
void sel_disp_course_title(void) {
    FontDrawPacket local = sprite_default_packet;

    local.image = 0x9A11;
    local.x = (167.0f);
    local.y = (38.0f);
    local.z = (9e+01f);
    local.flags = 0xA;
    SprToBuf(&local);
}
/* fzgx:end sel_disp_course_title */

/* fzgx:begin sel_disp_car_title */
void sel_disp_car_title(void) {
    FontDrawPacket local = sprite_default_packet;

    local.image = 0x9A16;
    local.x = (167.0f);
    local.y = (38.0f);
    local.z = (9e+01f);
    local.flags = 0xA;
    SprToBuf(&local);
}
/* fzgx:end sel_disp_car_title */

/* fzgx:begin sel_disp_car_pilot_windows */
void sel_disp_car_pilot_windows(void) {
    FontDrawPacket packet;
    s32 xs[2];
    s32 j;
    s32 i;
    f32 scale;
    s32 is_settled;
    s32 player;

    player = race_select.port;
    xs[0] = (screen_is_wide() ? 72 : 88) + 8;
    xs[1] = 640.0f - (screen_is_wide() ? 72 : 88) - 8.0f;
    for (i = 0; i < 2; i++) {
        packet = sprite_default_packet;
        packet.image = 0x12;
        packet.x = xs[i];
        packet.y = 366.0f;
        packet.z = 90.0f;
        packet.scale_x *= 12.0f;
        packet.scale_y *= 14.0f;
        packet.flags = 10;
        {
            GXColor col = { 0, 0, 0, 0xFF };
            packet.color = col;
        }
        SprToBuf(&packet);
        for (j = 0; j < 3; j++) {
            scale = (f32)(0.76f * j) + 0.76f * (game_frame_count % 60) / 60.0f;
            packet = sprite_default_packet;
            packet.image = 0x9A18;
            packet.x = xs[i];
            packet.y = 366.0f;
            packet.z = 88 - j;
            packet.rotation_y = 0xEEE;
            packet.scale_x *= scale;
            packet.scale_y *= scale;
            packet.flags = 10;
            if (i == 1) {
                is_settled = 0;
                if (game_frame_count - race_select.cursor_move_time[(s16)player] > 30 ||
                    (race_select.decision_time[(s16)player] != 0 && race_select.decision_ok[(s16)player] != 0)) {
                    is_settled = 1;
                }
                packet.vertex_callback_param = is_settled != 0;
                if (!packet.vertex_callback_param) {
                    packet.flags |= 0x4000000;
                    packet.vertex_callback = sel_noise_vertex_callback;
                }
            }
            packet.alpha = 0.5f;
            SprToBuf(&packet);
        }
    }
}


static void sel_disp_wave_rings(void) {
    FontDrawPacket params;
    s32 i;
    f32 t;
    static const GXColor black = {0x00, 0x00, 0x00, 0xFF};

    params = sprite_default_packet;
    params.image = 0x12;
    params.x = 320.0f;
    params.y = 240.0f;
    params.scale_x *= 80.0f;
    params.scale_y *= 60.16f;
    params.z = 90.0f;
    params.flags = 10;
    params.color = black;
    sprite_draw_now(&params);

    for (i = 0; i < 3; i++) {
        t = (f32)(0.76f * i) + 0.76f * (game_frame_count % 60) / 60.0f;
        params = sprite_default_packet;
        params.image = 0x9A18;
        params.x = 280.0f;
        params.y = 240.0f;
        params.scale_x *= 5.7f * t;
        params.scale_y *= 4.5f * t;
        params.rotation_y = 0xEEE;
        params.flags = 10;
        params.alpha = 0.707f;
        sprite_draw_now(&params);
    }
}
/* fzgx:end sel_disp_car_pilot_windows */

/* fzgx:begin sel_disp_car_map_cells */
void sel_disp_car_map_cells(void) {
    s16 xs[19] = {-100, -100, -100, -100, 49, 105, 159, 213, 267, 321, 375, 429, 483, 537, 594, 1000, 1000, 1000, 1000};
    FontDrawPacket packet;
    s32 skip;
    SelCarMapDispCell *cell;
    s16 id;
    s16 j;
    s16 i;
    s32 show_slot_a;
    s32 show_slot_b;

    show_slot_a = sel_is_slot_a_garage_loaded;
    show_slot_b = (*(u8 *)&sel_garage_loaded_flags);
    if (mode_current_submode == SMD_SEL_CUST_LOAD) {
        show_slot_b = 0;
        show_slot_a = 0;
    }
    if (show_slot_a) {
        packet = sprite_default_packet;
        packet.image = 0x9A0E;
        packet.x = 50.0f;
        packet.y = 61.0f;
        packet.z = 99.0f;
        packet.flags = 6;
        sprite_set_image_rect(&packet, packet.image, 0, 0, bitmap_get_image_width(packet.image), 16);
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x9A0F;
        packet.x = 47.0f;
        packet.y = 67.0f;
        packet.z = 100.0f;
        packet.flags = 6;
        sprite_draw_nine_slice(&packet, 64.0f, 219.0f, 8.0f, 8.0f);
    }
    if (show_slot_b) {
        packet = sprite_default_packet;
        packet.image = 0x9A0E;
        packet.x = 594.0f;
        packet.y = 61.0f;
        packet.z = 99.0f;
        packet.flags = 6;
        sprite_set_image_rect(&packet, packet.image, 0, 16, bitmap_get_image_width(packet.image), 16);
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x9A0F;
        packet.x = 593.0f;
        packet.y = 67.0f;
        packet.z = 100.0f;
        packet.flags = 6;
        sprite_draw_nine_slice(&packet, 64.0f, 219.0f, 8.0f, 8.0f);
    }
    for (i = 0; i < sel_car_map_row_num; i++) {
        for (j = 0; j < sel_car_map_col_num; j++) {
            cell = &(*(SelCarMapDispCell (*)[][19])&sel_car_map)[i][j];
            if (cell->id == -1) {
                continue;
            }
            if (cell->flags & 0x40000000) {
                skip = 1;
                if (show_slot_a == 1 && cell->id >= 41 && cell->id <= 44) {
                    skip = 0;
                }
                if (show_slot_b == 1 && cell->id >= 45 && cell->id <= 48) {
                    skip = 0;
                }
                if (cell->flags & 0x10000000) {
                    skip = 0;
                }
                if (skip == 1) {
                    continue;
                }
            }
            packet = sprite_default_packet;
            packet.image = 0x9A22;
            packet.x = (*(f32 (*)[2])&sel_car_map_offset)[0] + (*(f32 (*)[2])&sel_car_map_scale)[0] * xs[j];
            packet.y = (*(f32 (*)[2])&sel_car_map_offset)[1] + (*(f32 (*)[2])&sel_car_map_scale)[1] * (i * 52 + 98);
            packet.scale_x = 48.0f * (*(f32 (*)[2])&sel_car_map_scale)[0] / bitmap_get_image_width(packet.image);
            packet.scale_y = 48.0f * (*(f32 (*)[2])&sel_car_map_scale)[1] / bitmap_get_image_height(packet.image);
            packet.z = 1.0f;
            packet.flags = 10;
            if (cell->flags & 0x80000000) {
                font_reset();
                font_enable_shadow();
                font_enable_flags(0x80000000);
                font_set_style(2);
                font_set_align((u8)(9));
                font_set_type(5);
                font_set_scale(1.0f, 1.0f);
                font_set_pos(packet.x, packet.y);
                font_set_z(0.38999998569488525f);
                {
                    GXColor color = {0x80, 0x80, 0x80, 0x00};
                    font_set_color(color);
                }
                font_print((*(char (*)[])"?"));
            }
            id = cell->id;
            if (id > 40 && !(cell->flags & 0x10000000)) {
                MachineRecord *table;
                if (mode_current_submode == SMD_SEL_CUST_LOAD) {
                    continue;
                }
                table = sels_get_machine_records();
                packet.image = 0x9A08;
                if (!((table + id - 41)->flags & 0x80000000)) {
                    font_reset();
                    font_enable_flags(0x80000000);
                    font_set_align((u8)(9));
                    font_set_type(5);
                    font_set_scale(0.4274509847164154f, 0.4274509847164154f);
                    font_set_pos(packet.x, packet.y);
                    font_set_z(99.0f);
                    font_printf(sel_get_message(23, (*(u32 *)&main_language)));
                }
            }
            if (cell->flags & 0x10000000) {
                packet.scale_x *= 0.5f;
                packet.scale_y *= 0.5f;
            }
            SprToBuf(&packet);
        }
    }
}
/* fzgx:end sel_disp_car_map_cells */

/* fzgx:begin sel_disp_car_map_cells_ac */
void sel_disp_car_map_cells_ac(void) {
    SelCardSerialAc serial;
    SelCardSerialAc cell_serial;
    FontDrawPacket packet;
    f32 width;
    s16 row;
    s16 col;
    s16 startX;
    s16 spacing;
    SelCarMapCell *entry;
    SelCarMapScale *scale;
    SelCarMapOffset *trans;
    static const GXColor clear = {0x00, 0x00, 0x00, 0x00};

    if (memcard_get_game_card_serial( (SelCardSerial *)(SelCardSerialAc *)(&serial)) == 1) {
        width = 46.0f;
        startX = 50;
        spacing = 30;
        packet = sprite_default_packet;
        packet.image = 0x9E0F;
        packet.x = 14.0f;
        packet.y = 246.0f;
        packet.z = 81.0f;
        packet.color_add.r = packet.color_add.g = packet.color_add.b = (s32)((80.0f * (1.0f + mathutil_sin((u32)(s32)(65536.0f * (f32)(game_frame_count % 120) / 120.0f)))) / 2.0f);
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x9E0D;
        packet.x = 470.0f;
        packet.y = 247.0f;
        packet.z = 81.0f;
        if (memcard_get_game_card_serial( (SelCardSerial *)(SelCardSerialAc *)(&serial)) == 1) {
            packet.color_add.r = packet.color_add.g = packet.color_add.b = (s32)((80.0f * (1.0f + mathutil_sin((u32)(s32)(65536.0f * (f32)(game_frame_count % 120) / 120.0f)))) / 2.0f);
        }
        SprToBuf(&packet);
    } else {
        width = 50.0f;
        startX = 81;
        spacing = 35;
        packet = sprite_default_packet;
        packet.image = 0x9E0E;
        packet.x = 45.0f;
        packet.y = 246.0f;
        packet.z = 81.0f;
        packet.color_add.r = packet.color_add.g = packet.color_add.b = (s32)((80.0f * (1.0f + mathutil_sin((u32)(s32)(65536.0f * (f32)(game_frame_count % 120) / 120.0f)))) / 2.0f);
        SprToBuf(&packet);
    }
    scale = &sel_car_map_scale;
    trans = &sel_car_map_offset;
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 19; col++) {
            entry = (SelCarMapCell *)((u8 *)&sel_car_map + row * 0x98 + col * 8);
            if (memcard_get_game_card_serial( (SelCardSerial *)(SelCardSerialAc *)(&cell_serial)) == 1 && (entry->flags & 0x20000000) && (entry->flags & 0x40000000) && entry->id != 49) {
                font_reset();
                font_enable_flags(0x80000000);
                font_set_align(9);
                font_set_type(5);
                {
                    f32 v = 0.4274509847164154f;
                    font_set_scale(v, v);
                }
                font_set_pos(sel_car_map_offset.x + (f32)(sel_car_map_scale.x * (f32)(startX + col * spacing)), trans->y + (f32)(scale->y * (f32)(277 + row * 40)));
                font_set_z(99.0f);
                font_printf(sel_get_message(23, (s16)(*(u32 *)&main_language)));
            } else if (entry->id == -1 || (entry->flags & 0x40000000)) {
                continue;
            }
            packet = sprite_default_packet;
            packet.image = 0x9A22;
            packet.x = sel_car_map_offset.x + (f32)(sel_car_map_scale.x * (f32)(startX + col * spacing));
            packet.y = trans->y + (f32)(scale->y * (f32)(277 + row * 40));
            packet.scale_x *= width / (f32)bitmap_get_image_width(packet.image);
            packet.scale_y *= 34.0f / (f32)bitmap_get_image_height(packet.image);
            packet.z = 100.0f;
            packet.flags = 10;
            SprToBuf(&packet);
        }
    }
    packet = sprite_default_packet;
    packet.image = 0x9A1A;
    packet.y = 258.0f;
    packet.z = 150.0f;
    packet.scale_x *= 640.0f / (f32)bitmap_get_image_width(packet.image);
    packet.scale_y *= 8.0f / (f32)bitmap_get_image_height(packet.image);
    packet.alpha = 0.3f;
    SprToBuf(&packet);
    packet.y = 328.0f;
    packet.flags |= 0x100000;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 18;
    packet.y = 266.0f;
    packet.z = 150.0f;
    packet.scale_x *= 640.0f / (f32)bitmap_get_image_width(packet.image);
    packet.scale_y *= 2.0f / (f32)bitmap_get_image_height(packet.image);
    packet.alpha = 0.5f;
    SprToBuf(&packet);
    packet.y = 296.0f;
    SprToBuf(&packet);
    packet.y = 326.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 18;
    packet.y = 268.0f;
    packet.z = 150.0f;
    packet.scale_x *= 640.0f / (f32)bitmap_get_image_width(packet.image);
    packet.scale_y *= 28.0f / (f32)bitmap_get_image_height(packet.image);
    packet.color = clear;
    packet.alpha = 0.5f;
    SprToBuf(&packet);
    packet.y = 298.0f;
    SprToBuf(&packet);
}
/* fzgx:end sel_disp_car_map_cells_ac */

/* fzgx:begin sel_disp_car_cursors */

/* The per-player icon follows F-Zero AX (disc GFZJ8P Rev C, fzD.sel.rel, 0x9001722c), the little-optimized build of
 * this loop: it is written out here, not in a helper, with the position and the scale as structs, and the second
 * timer test is an if/else. The numbers and the surrounding code are GX's. */
void sel_disp_car_cursors(void) {
    SelRow backup[6];
    s16 xtab[19] = {-100, -100, -100, -100, 49, 105, 159, 213, 267, 321, 375, 429, 483, 537, 593, 1000, 1000, 1000, 1000};
    SelSameCarGroup same_car_groups[2];
    SelEntry *entry;
    s16 row_i;
    s16 col_i;
    s32 n;
    s16 machine;
    s16 i;
    s16 k;
    s16 depth_order;
    s16 *state;
    u8 slot;

    if (mode_current_submode == SMD_SEL_CUST_LOAD) {
        return;
    }
    same_car_groups[0].count = same_car_groups[1].count = 0;
    same_car_groups[0].machine = same_car_groups[1].machine = -1;
    mem_util_copy(backup, &sel_car_map, sizeof(backup));

    n = 0;
    for (row_i = 0; row_i < sel_car_map_row_num; row_i++) {
        entry = (((SelRow *)&sel_car_map))[row_i].entry;
        for (col_i = 0; col_i < sel_car_map_col_num; entry++, col_i++) {
            if (entry->id >= 54) {
                if ((u8)n < race_select.player_num) {
                    entry->id = (u8)sels_get_player_by_order(n) + 54;
                    n++;
                } else {
                    entry->id = -1;
                }
            }
        }
    }

    for (i = 0; i < 4; i++) {
        machine = race_select.players[i].car;
        if (machine == -1) {
            continue;
        }
        if (same_car_groups[0].count == 0) {
            same_car_groups[0].member[same_car_groups[0].count++] = i;
            same_car_groups[0].machine = machine;
        } else if (same_car_groups[0].machine == machine) {
            same_car_groups[0].member[same_car_groups[0].count++] = i;
        } else if (same_car_groups[1].count == 0) {
            same_car_groups[1].member[same_car_groups[1].count++] = i;
            same_car_groups[1].machine = machine;
        } else if (same_car_groups[1].machine == machine) {
            same_car_groups[1].member[same_car_groups[1].count++] = i;
        }
    }

    for (i = 0; i < 4; i++) {
        s16 cursor_orders[4][4] = {{0, 1, 2, 3}, {3, 0, 1, 2}, {2, 3, 0, 1}, {1, 2, 3, 0}};
        s16 three_cursor_orders[3][3] = {{0, 1, 2}, {2, 0, 1}, {1, 2, 0}};
        s16 two_cursor_orders[2][2] = {{0, 1}, {1, 0}};
        s16 col;
        s16 row;

        depth_order = 3;
        if (same_car_groups[0].count > 1) {
            for (k = 0; k < same_car_groups[0].count; k++) {
                if (i == same_car_groups[0].member[k]) {
                    switch (same_car_groups[0].count) {
                    case 2:
                        depth_order = two_cursor_orders[game_frame_count % 60 / 30][k];
                        break;
                    case 3:
                        depth_order = three_cursor_orders[game_frame_count % 90 / 30][k];
                        break;
                    case 4:
                        depth_order = cursor_orders[game_frame_count % 120 / 30][k];
                        break;
                    }
                    break;
                }
            }
        }
        if (same_car_groups[1].count > 1) {
            for (k = 0; k < same_car_groups[1].count; k++) {
                if (i == same_car_groups[1].member[k]) {
                    switch (same_car_groups[1].count) {
                    case 2:
                        depth_order = two_cursor_orders[game_frame_count % 60 / 30][k];
                        break;
                    case 3:
                        depth_order = three_cursor_orders[game_frame_count % 90 / 30][k];
                        break;
                    case 4:
                        depth_order = cursor_orders[game_frame_count % 120 / 30][k];
                        break;
                    }
                    break;
                }
            }
        }

        state = &race_select.screen_states[mode_current_submode - SMD_SEL_MODE].player_states[i].state;
        if (race_select.players[i].car < 0) {
            continue;
        }
        slot = sels_get_player_order(i);
        if (sel_find_car_cell(&col, &row, race_select.players[i].car, 0) == 0) {
            continue;
        }
        {
            SelCardSerialCursors res;
            SelVec pos;
            struct {
                f32 x, y;
            } scale;
            FontDrawPacket packet;
            f32 alpha = 1.0f;
            GXColor color = {0, 0, 0, 0};
            s16 rot;

            if ((race_select.flags & 0x40000000) && sels_use_normal_car_map == 0) {
                s16 left;
                s16 step;

                if (memcard_get_game_card_serial((SelCardSerial *)&res) == 1) {
                    left = 50;
                    step = 30;
                } else {
                    left = 81;
                    step = 35;
                }
                pos.x = sel_car_map_offset.x + sel_car_map_scale.x * (left + col * step);
                pos.y = sel_car_map_offset.y + sel_car_map_scale.y * (277 + row * 40);
                scale.x = scale.y = 0.75f;
            } else {
                pos.x = sel_car_map_offset.x + sel_car_map_scale.x * xtab[col];
                pos.y = sel_car_map_offset.y + sel_car_map_scale.y * (98 + row * 52);
                scale.x = sel_car_map_scale.x;
                scale.y = sel_car_map_scale.y;
            }
            pos.z = 0.5f + 0.01f * (depth_order + 1);
            rot = 182.04444885253906f * (360 - (s16)(0.5f * game_frame_count) % 360);
            if (*state != 0) {
                s16 ang = MIN(180, (game_frame_count - race_select.decision_time[i]) * 8);
                f32 s = mathutil_sin(182.04444885253906f * ang);
                f32 size = 1.0f + 0.4f * s;

                if (ang >= 180) {
                    pos.z += 0.05f;
                } else {
                    pos.z -= 0.05f;
                }
                scale.x *= size;
                scale.y *= size;
                rot = 0;
                color.r = color.g = color.b = 127.0f * s; /* dead store in retail: overwritten two lines below */
                alpha = 1.0f - s;
                color.r = color.g = color.b = 0;
            }
            sprite_set_cell_grid(0, 0, 72, 72, 2, 2);
            packet = sprite_default_packet;
            packet.image = 0x9A09;
            packet.x = pos.x;
            packet.y = pos.y;
            packet.z = pos.z;
            packet.flags = 10;
            packet.rotation_z = rot;
            packet.scale_x = scale.x;
            packet.scale_y = scale.y;
            packet.alpha = alpha;
            packet.color_add = color;
            if ((race_select.flags & 0x40000000) && sels_use_normal_car_map == 0) {
                sprite_set_cell(&packet, packet.image, car_get_own_player_index() % 2, car_get_own_player_index() / 2);
            } else {
                sprite_set_cell(&packet, packet.image, slot % 2, slot / 2);
            }
            SprToBuf(&packet);

            rot = 182.04444885253906f * ((s16)(3.427f * game_frame_count) % 360);
            if (*state != 0) {
                rot = 0;
            } else {
                color.r = color.g = color.b = 0;
            }
            sprite_set_cell_grid(0, 0, 72, 72, 2, 2);
            packet = sprite_default_packet;
            packet.image = 0x9A0A;
            packet.x = pos.x;
            packet.y = pos.y;
            packet.z = pos.z - 0.001f;
            if ((race_select.flags & 0x40000000) && sels_use_normal_car_map == 0) {
                packet.scale_x = packet.scale_y = 0.75f;
            } else {
                packet.scale_x = sel_car_map_scale.x;
                packet.scale_y = sel_car_map_scale.y;
            }
            packet.flags = 10;
            packet.rotation_z = rot;
            packet.alpha = alpha;
            packet.color_add = color;
            if ((race_select.flags & 0x40000000) && sels_use_normal_car_map == 0) {
                sprite_set_cell(&packet, packet.image, car_get_own_player_index() % 2, car_get_own_player_index() / 2);
            } else {
                sprite_set_cell(&packet, packet.image, slot % 2, slot / 2);
            }
            SprToBuf(&packet);
        }
    }
    mem_util_copy(&sel_car_map, backup, sizeof(backup));
}

/* fzgx:end sel_disp_car_cursors */

/* fzgx:begin sel_disp_car_map_view */
void sel_disp_car_map_view(void) {
    RaceSelect *state = &race_select;
    FontDrawPacket packet;
    SelVec pos = {0.0f, -20.0f, 0.0f};
    u32 result[2];
    f32 offset;

    if ((state->flags & 0x40000000) && sels_use_normal_car_map == 0) {
        pos.y -= 2.0f;
        pos.x = memcard_get_game_card_serial( (SelCardSerial *)(u32 *)(result)) == 1 ? 0.0f : 3.0f;
        pos.z -= 1.0f;
    } else {
        pos.y -= 2.0f;
    }
    render_view_draw_to_image(sel_car_map_view, (RenderViewCallback)sel_car_map_view_callback, &pos);
    packet = sprite_default_packet;
    if ((state->flags & 0x40000000) && sels_use_normal_car_map == 0) {
        offset = memcard_get_game_card_serial( (SelCardSerial *)(u32 *)(result)) == 1 ? 0.0f : 6.0f;
        packet.x = offset + (320.0f * sel_car_map_scale.x + sel_car_map_offset.x);
        packet.y = 343.0f * sel_car_map_scale.y + sel_car_map_offset.y;
    } else {
        packet.x = 320.0f * sel_car_map_scale.x + sel_car_map_offset.x;
        packet.y = 150.0f * sel_car_map_scale.y + sel_car_map_offset.y;
    }
    packet.z = 0.4f;
    packet.scale_x = sel_car_map_scale.x;
    packet.scale_y = sel_car_map_scale.y;
    if (sel_half_size_views[0] != 0) {
        packet.scale_x *= 2.0f;
        packet.scale_y *= 2.0f;
    }
    packet.flags = 10;
    sprite_add_pixels(&packet, sel_car_map_view[0].format, sel_car_map_view[0].texture_width, sel_car_map_view[0].texture_height,
               sel_car_map_view[0].image);
}
/* fzgx:end sel_disp_car_map_view */

/* fzgx:begin sel_noise_vertex_callback */

static void sel_update_noise(void) {
    if (game_frame_count % 3 == 0) {
        sel_noise_value.value = (f32)rand15() / 32767.0f;
    }
}

void sel_noise_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    f32 mtx[3][4];
    f32 tex_mtx[2][3];
    s32 i;
    s32 j;
    u8 n;
    u16 texel;

    for (i = 0; i < 128; i++) {
        n = rand15() % 14 - 7;
        texel = ((n + 0x80) << 8) | 0x80;
        for (j = 0; j < 4; j++) {
            /* retail reads packet+0x54 as a float (lfs), though font.h types it u32 */
            if ((s32)packet->vertex_callback_param != 0) {
                if (PPC_ABS((s32)((game_frame_count >> 1) & 0x7F) - i) < 2) {
                    sel_noise_texels[i * 4 + j] = texel;
                } else {
                    sel_noise_texels[i * 4 + j] = 0x8080;
                }
            } else {
                sel_noise_texels[i * 4 + j] = texel;
            }
        }
    }
    DCFlushRange(sel_noise_texels, 0x400);
    GXInvalidateTexAll();
    GXInitTexObj(sel_noise_tex_obj, sel_noise_texels, 4, 128, 3, 1, 1, 0);
    gx_cache_load_tex_obj(sel_noise_tex_obj, 2);
    gx_cache_set_num_ind_stages(1);
    gx_cache_set_ind_tex_order(0, 0, 2);
    gx_cache_set_tev_ind_warp(0, 0, 1, 0, 1);
    sel_update_noise();
    tex_mtx[0][0] = 0.5f;
    tex_mtx[0][1] = 0.0f;
    tex_mtx[0][2] = 0.0f;
    tex_mtx[1][0] = 0.0f;
    tex_mtx[1][1] = 0.5f;
    tex_mtx[1][2] = 0.0f;
    gx_cache_set_ind_tex_mtx(1, tex_mtx, 1);
    gx_cache_set_ind_tex_coord_scale(0, 1, 1);
    mathutil_mtx_from_identity(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXLoadTexMtxImm(mtx, 0x1E, 1);
}
/* fzgx:end sel_noise_vertex_callback */

/* fzgx:begin sel_car_map_view_callback */




s32 sel_car_map_view_callback(SelCarMapViewVec *grid_pos, f32 unused_value) {
    s16 id;
    RaceSelect *sel;
    f32 rowZ;
    f32 colStep;
    f32 rowStep;
    f32 scale;
    f32 t;
    SelCarMapViewRow *row;
    SelCell *cell;
    SelTbl *tbl;
    s16 i;
    s16 j;
    s16 b;
    s16 flag;
    s32 count;
    s16 n;
    SelCarMapViewRow *rows;
    MachineRecord *obj;
    u8 selected_port;
    u8 *model;
    u8 colorIdx;
    CarPart *e;
    MachineRecord *other;
    s16 idx;
    u8 saved[0x390];
    f32 mtx[3][4];
    struct {
        u32 unused_head_word;
        SelCarMapViewVec origin;
        SelCarMapViewVec target;
        u32 unused_tail_word_a;
        u32 unused_tail_word_b;
    } xf;
    s16 mask;
    SelCarMapViewVec pos;
    SelCarMapViewVec cur;
    SelCardSerialMapView res;

    pos = *grid_pos;
    sel = &race_select;
    scale = 1.0f;
    if ((sel->flags & 0x40000000) && sels_use_normal_car_map == 0) {
        rowStep = 2.1764705181121826f;
        if (memcard_get_game_card_serial( (SelCardSerial *)(SelCardSerialMapView *)(&res)) == 1) {
            colStep = 1.317647099494934f;
        } else {
            colStep = 1.541176438331604f;
        }
    } else {
        colStep = 2.4000000953674316f;
        rowStep = 2.4941177368164062f;
    }
    if (sel->flags & 0x80000000) {
        return 0;
    }
    mem_util_set(&xf.origin, 0, 12);
    mem_util_set(&xf.target, 0, 12);
    xf.target.y = pos.y;
    mathutil_mtxA_from_view_look_at_roll(&xf.origin, &xf.target, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);
    mem_util_copy(saved, &sel_car_map, 0x390);

#define rows ((SelCarMapViewRow *)&sel_car_map)
    count = 0;
    for (i = 0; i < sel_car_map_row_num; i++) {
        for (j = 0; j < sel_car_map_col_num; j++) {
            cell = &rows[i].cells[j];
            if (cell->id >= 54) {
                if ((u8)count < race_select.player_num) {
                    cell->id = (u8)sels_get_player_by_order(count) + 54;
                    count++;
                } else {
                    cell->id = -1;
                }
            }
        }
    }

    for (i = 0; i < sel_car_map_row_num; i++) {
        row = &rows[i];
        rowZ = (f32)i * rowStep;
        for (j = 0; j < sel_car_map_col_num; j++) {
            cell = &row->cells[j];
            mask = 0;
            flag = 0;
            id = cell->id;
            if (id == -1) {
                continue;
            }
            if ((cell->flags & 0x40000000) && !(cell->flags & 0x10000000)) {
                continue;
            }
            if (cell->flags & 0x80000000) {
                flag = 1;
            }
            tbl = (SelTbl *)(((u8 *)race_select.screen_states) + (mode_current_submode - SMD_SEL_MODE) * 0x94);
            for (b = 0; b < 4; b++) {
                s16 *state = &tbl->entries[b].state;
                s16 player_car = race_select.players[b].car;
                if (player_car == id && *state == 0) {
                    mask = mask | (1 << b);
                }
            }
            if ((sel->flags & 0x40000000) && sels_use_normal_car_map == 0) {
                s16 *state;
                s16 selectedId;
                selected_port = race_select.port;
                scale = 1.0f;
                selectedId = race_select.players[selected_port].car;
                state = &tbl->entries[selected_port].state;
                if (selectedId != id && *state == 2) {
                    scale = 0.75f;
                }
            }
            mem_util_copy(&cur, &pos, 12);
            n = sel_car_map_col_num;
            cur.x += (f32)j * colStep - 0.5f * ((f32)(n - 1) * colStep);
            cur.z += rowZ - 0.5f * ((f32)(41 / n) * rowStep);
            if (id == 32) {
                cur.z += 0.29411765933036804f;
            }
            mathutil_mtxA_from_translate(&cur);
            if (id > 40 && id != 49 && (sel->flags & 0x40000000)) {
                t = (f32)game_mode_frame_count / 60.0f;
                mathutil_mtxA_scale_uniform(CLAMP_LOW_FIRST(t, 0.0f, 1.0f));
            }
            mathutil_mtxA_rotate_x((s32)(182.04444885253906f * (315.0f - 2.0f * cur.z)));
            if (mask != 0 && flag != 1) {
                mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (f32)(game_frame_count % 360)));
                mathutil_mtxA_scale_uniform(1.2999999523162842f);
            } else {
                mathutil_mtxA_rotate_y(0x6000);
            }
            mathutil_mtxA_scale_uniform(0.6f);
            mathutil_mtxA_to_mtx(mtx);
            mathutil_mtxA_from_mtxB_mult_right((SelMtxMultArg *)mtx);
            gxutil_load_pos_nrm_mtxA();

            if (cell->flags & 0x20000000) {
                if (mode_current_submode == SMD_SEL_CUST_LOAD) {
                    continue;
                }
                if (sel_custom_car_models_hidden != 0) {
                    continue;
                }
                if (id < 41) {
                    continue;
                }
                if (id <= 49) {
                    idx = id - 41;
                    obj = &sels_get_machine_records()[idx];
                }
                if (id >= 54) {
                    idx = id - 54;
                    obj = &game_get_machine_records_ptr()[idx];
                }
                if (!(obj->flags & 0x80000000)) {
                    continue;
                }
                if (flag == 1) {
                    sels_set_unavailable_mul_color();
                }
                if (obj->flags & 0x40000000) {
                    parts_set_color_record(obj);
                    if (id >= 54) {
                        e = sel_player_custom_car_models[idx];
                        if (e->lods[1] == NULL && (obj->flags & 0x80000000) &&
                            (obj->flags & 0x40000000)) {
                            s16 k;
                            for (k = 0; k < 9; k++) {
                                other = sels_get_machine_records();
                                if (memcmp(&game_get_machine_records_ptr()[idx], &other[k], sizeof(MachineRecord)) == 0) {
                                    parts_draw_car(sel_custom_car_models[k],
                                                sel_custom_car_lod, scale);
                                    break;
                                }
                            }
                        } else {
                            parts_draw_car(e, sel_custom_car_lod, scale);
                        }
                    } else {
                        parts_draw_car(sel_custom_car_models[idx], sel_custom_car_lod, scale);
                    }
                    if (idx >= 8 || obj->entrant.emblem_count == 0 || id >= 54) {
                        continue;
                    }
                    mathutil_mtxA_from_mtxB_mult_right((SelMtxMultArg *)mtx);
                    gxutil_load_pos_nrm_mtxA();
                    if (((void *)sels_get_emb_projection(idx)) != NULL) {
                        EmbProjectionDummyObjPutMain(((void *)sels_get_emb_projection(idx)));
                    }
                } else {
                    model = (u8 *)&sel_car_models[obj->car];
                    car_draw((Car *)model, (s8)sel_car_lod,
                               (Car *)model, 0, (u8)sel_car_color, scale);
                    if (idx >= 8 || obj->entrant.emblem_count == 0 || id >= 54) {
                        continue;
                    }
                    mathutil_mtxA_from_mtxB_mult_right((SelMtxMultArg *)mtx);
                    gxutil_load_pos_nrm_mtxA();
                    if (((void *)sels_get_emb_projection(idx)) != NULL) {
                        EmbProjectionDummyObjPutMain(((void *)sels_get_emb_projection(idx)));
                    }
                }
                if (flag == 1) {
                    sels_reset_mul_color();
                }
            } else {
                colorIdx = sel_car_color;
                model = (u8 *)&sel_car_models[id];
                if (model == NULL) {
                    return 0;
                }
                if (flag == 1) {
                    sels_set_unavailable_mul_color();
                }
                car_draw((Car *)model, (s8)sel_car_lod,
                           (Car *)model, 0, colorIdx, scale);
                if (flag == 1) {
                    sels_reset_mul_color();
                }
            }
        }
    }
    mem_util_copy(&sel_car_map, saved, 0x390);
    return 0;
}

#undef rows
/* fzgx:end sel_car_map_view_callback */

/* fzgx:begin sel_disp_player_window_numbers */
void sel_disp_player_window_numbers(void) {
    FontDrawPacket packet;
    s32 i;
    u16 id = SEL_ICON(0x9D0B);
    for (i = 0; i < 4; i++) {
        sprite_set_cell_grid( (u16)(0), (u16)(0), (u16)(24), (u16)(20), (u16)(2), (u16)(2));
        packet = sprite_default_packet;
        packet.image = id;
        packet.x = (f32)(29 + i * 150);
        packet.y = 348.0f;
        packet.z = 2.0f;
        packet.flags = 10;
        sprite_set_cell(&packet, packet.image, (s16)(i % 2), (s16)(i / 2));
        SprToBuf(&packet);
    }
}
/* fzgx:end sel_disp_player_window_numbers */

/* fzgx:begin sel_disp_player_window_car */
void sel_disp_player_window_car(s16 player, u8 window, s32 unavailable) {
    FontDrawPacket packet;
    u64 x;
    s16 id;
    s16 i;
    static const GXColor clear = {0x00, 0x00, 0x00, 0x00};
    const GXColor red = {0xFF, 0x00, 0x00, 0x00};

    x = (u32)window * 150;
    id = race_select.players[(s16)player].car;
    packet = sprite_default_packet;
    packet.image = SEL_ICON(0x9D10);
    packet.x = (f32)((s32)x + 0x12);
    packet.y = 337.0f;
    packet.z = 80.0f;
    packet.color = clear;
    SprToBuf(&packet);

    if (id >= 0x36) {
        for (i = 0; i < 9; i++) {
            MachineRecord *saved = sels_get_machine_records();
            if (memcmp(game_get_machine_records_ptr() + id - 54, &saved[i], sizeof(MachineRecord)) == 0) {
                id = i + 0x29;
                break;
            }
        }
    }

    sels_disp_car_name((s32)x + 0x68, 0x15E, 10, id, LANGUAGE_ENGLISH, player, unavailable, 0.66f, 0.6f);
    sels_disp_car_name_translated((s16)((s32)x + 0xA1), 0x168, 0.46f, 0.5f, 2, id, (s16)main_language, player, unavailable);
    sels_disp_car_ratings(id, player, unavailable, (f32)((s32)x + 0x62), 373.0f, 63.0f, 0.8f, 0.8f);
    sels_disp_pilot_name((s32)x + 0xA3, 0x1A9, 2, id, unavailable, 0.48f, 0.5833333f);
    sels_disp_pilot_name_japanese_fit((s16)((u32)x + 0xA3), 0x1B9, 2, id, (s16)main_language, unavailable, 0x88, 0.6f, 0.6f);
}
/* fzgx:end sel_disp_player_window_car */

/* fzgx:begin SelComDisp */
void SelComDisp(void *task, f32 overwritten_float) {
    f32 text_scale;
    void *argument_or_result;
    f32 x;
    u32 jp_draw_result, other_draw_result;
    font_reset();
    font_enable_flags(0x80000000);
    font_set_align((u32)(9));
    text_scale = (1.25f);
    font_set_scale(text_scale, text_scale);
    font_set_pos((3.2e+02f), (2.4e+02f));
    argument_or_result = task;
    x = overwritten_float;
    if ((s32)(*(u32 *)&main_language) == LANGUAGE_JAPANESE) {
    x = (3.2e+02f);
    argument_or_result = 0;
    sprite_draw_text_in_frame(argument_or_result, "\x83}\x83V\x83\x93\x8F\xEE\x95\xF1\x82\xF0\x92\xCA\x90M\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B", x, (2.4e+02f), (0.1f), (2e+01f), (1.25f));
    } else {
    x = (3.2e+02f);
    argument_or_result = 0;
    sprite_draw_text_in_frame(argument_or_result, "Now receiving players' data.", x, (2.4e+02f), (0.1f), (2e+01f), (1.25f));
    }
}
/* fzgx:end SelComDisp */

/* fzgx:begin SelSinglecheckDisp */
void SelSinglecheckDisp(u32 overwritten_value, f32 overwritten_float) {
    f32 text_scale;
    u32 argument_or_result;
    f32 x;
    u32 jp_draw_result, other_draw_result;
    font_reset();
    font_enable_flags(0x80000000);
    font_set_align((u32)(9));
    text_scale = (1.25f);
    font_set_scale(text_scale, text_scale);
    font_set_pos((3.2e+02f), (2.4e+02f));
    argument_or_result = overwritten_value;
    x = overwritten_float;
    if ((s32)(*(u32 *)&main_language) == LANGUAGE_JAPANESE) {
    x = (3.2e+02f);
    argument_or_result = 0;
    sprite_draw_text_in_frame((void *)argument_or_result, "\x82\xB5\x82\xCE\x82\xE7\x82\xAD\x82\xA8\x82\xDC\x82\xBF\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B", x, (2.4e+02f), (0.1f), (2e+01f), (1.25f));
    } else {
    x = (3.2e+02f);
    argument_or_result = 0;
    sprite_draw_text_in_frame((void *)argument_or_result, "Wait a Moment...", x, (2.4e+02f), (0.1f), (2e+01f), (1.25f));
    }
}
/* fzgx:end SelSinglecheckDisp */

/* fzgx:begin sel_disp_mode_menu */
/* Unknown retail object (.data 0x5F30): seven icon entries that no retail function reads. The entries hold
 * a screen position, two image ids and an index. Defined here so the .data layout matches retail. */
typedef struct SelIconLayout {
    s16 x, y;
    u32 image;
    u32 image_lit;
    u8 index;
} SelIconLayout;
static SelIconLayout sel_icon_layout[7] = {
    {0x1A0, 0x84, SEL_ICON(0xA125), SEL_ICON(0xA126), 1},
    {0xE0, 0x84, SEL_ICON(0xA117), SEL_ICON(0xA118), 0},
    {0x80, 0xEE, SEL_ICON(0xA123), SEL_ICON(0xA124), 2},
    {0x200, 0xEE, SEL_ICON(0xA11B), SEL_ICON(0xA11C), 4},
    {0x140, 0xEE, SEL_ICON(0xA121), SEL_ICON(0xA122), 3},
    {0xE0, 0x158, SEL_ICON(0xA115), SEL_ICON(0xA116), 5},
    {0x1A0, 0x158, SEL_ICON(0xA119), SEL_ICON(0xA11A), 6},
};
/* A mode panel: the body and its two end pieces, half the height above and below. sel_disp_mode_menu draws nine of them.
 * MWCC inlines the call, and the linker strips this copy; its 44.0f and 1e-06f are in retail's literal pool ahead of
 * sel_disp_mode_menu's, which has only the folded results (46.0f, 9.999999f). F-Zero AX (disc GFZJ8P Rev C, fzD.sel.rel,
 * 0x90019408) has it as a function of its own, called by the counterpart of sel_disp_mode_menu, and showed the parameters.
 * REVIEW NOTE: the name is ours. */
static void sel_disp_mode_panel(s16 x, s16 y, s16 z, s16 w, s16 h) {
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = 0xA109;
    packet.flags = 10;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    sprite_draw_nine_slice(&packet, w, h, 44.0f, 28.0f);

    packet = sprite_default_packet;
    packet.image = 0xA109;
    packet.flags = 6;
    packet.x = x;
    packet.y = y - h * 0.5f;
    packet.z = z - 1e-06f;
    sprite_set_image_rect(&packet, packet.image, 68, 0, 8, 28);
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0xA109;
    packet.flags = 14;
    packet.x = x;
    packet.y = y + h * 0.5f;
    packet.z = z - 1e-06f;
    sprite_set_image_rect(&packet, packet.image, 68, 64, 8, 28);
    SprToBuf(&packet);
}



static inline f32 sel_clamp01(f32 value) {
    if (value < 0.0f) return 0.0f;
    if (value > 1.0f) return 1.0f;
    return value;
}

void sel_disp_mode_menu(void) {
    u8 *unused_rodata_ptr;
    struct SelModeIcon *entry;
    struct SelLanguageView *language_view;
    void *unused_ptr;
    u32 flags;
    f32 slide_half, alpha, slide_end, half, fade_amount;
    s32 unused_int_a;
    s32 shadow_y;
    s16 frame_index;
    s16 side_index;
    s16 offset_y;
    s32 label_y, entry_index;
    s32 mode_id, i, k;
    s16 selected_mode = *(s16 *)((u8 *)race_select.screen_states + ((*(struct SelSubmodeView *)&mode_current_submode).submode - 14) * 0x94);
    s16 panel_x, panel_y;
    s32 label_offset;
    struct SelModeIcon *selected_icon;
    s32 unused_int_b;
    s32 name_id;
    struct SelModeIconTable icon_table = {{
        0x00010000, SEL_ICON(0xA117), SEL_ICON(0xA118), 0x00000000,
        0x00000000, SEL_ICON(0xA125), SEL_ICON(0xA126), 0x00010000,
        0x00020000, SEL_ICON(0xA123), SEL_ICON(0xA124), 0x00020000,
        0x00030000, SEL_ICON(0xA11B), SEL_ICON(0xA11C), 0x00040000,
        0x00040000, SEL_ICON(0xA121), SEL_ICON(0xA122), 0x00030000,
        0x00070000, SEL_ICON(0xA11F), SEL_ICON(0xA120), 0x00070000,
        0x00050000, SEL_ICON(0xA115), SEL_ICON(0xA116), 0x00050000,
        0x00060000, SEL_ICON(0xA119), SEL_ICON(0xA11A), 0x00060000,
        0x00080000, SEL_ICON(0xA11D), SEL_ICON(0xA11E), 0x00040000
    }};
    static const GXColor shadow_color = {0, 0, 0, 0};
    static const GXColor text_color = {0, 0xF0, 0xF0, 0xFF};
    FontDrawPacket packet;
    GXColor text;
    GXColor accent;

    flags = race_select.slide_flags;
    slide_end = (f32)race_select.slide_end;
    half = 0.5f;
    slide_half = slide_end * half;
    if (flags & 2) {
        alpha = sel_clamp01((f32)race_select.slide_value / slide_half);
    } else if (flags & 1) {
        alpha = 1.0f - sel_clamp01((f32)race_select.slide_value / slide_half);
    } else {
        if (race_select.mode != -1)
            alpha = 1.0f;
        else
            alpha = 0.0f;
    }
    text.a = 255;
    fade_amount = 192.0f * alpha;
    text.r = text.g = text.b = (u8)(f32)(255.0f - fade_amount);
    accent.r = 0;
    text.a = 255;
    accent.g = accent.b = (u8)(f32)(240.0f - fade_amount);
    i = 0;
    while ((s16)i < 6) {
        packet = sprite_default_packet;
        frame_index = (s16)i;
        packet.image = 0xA10A;
        packet.x = (f32)(frame_index % 2 * 192 + 225);
        packet.y = (f32)(frame_index / 2 * 97 + 141);
        packet.z = 95.0f;
        packet.flags = 10;
        SprToBuf(&packet);
        i++;
    }
    k = 0;
    while ((s16)k < 6) {
        packet = sprite_default_packet;
        side_index = (s16)k;
        packet.image = 0xA10A;
        packet.x = (f32)(side_index / 2 * 242 + 78);
        packet.y = (f32)(side_index % 2 * 106 + 185);
        packet.z = 95.0f;
        packet.rotation_z = 16384;
        packet.flags = 10;
        SprToBuf(&packet);
        k++;
    }
    language_view = &(*(struct SelLanguageView *)&main_language);
    mode_id = 0;
    while ((s16)mode_id < 12) {
        label_offset = 0;
        if ((s32)language_view->language == LANGUAGE_JAPANESE)
            label_offset = -6;
        entry_index = 0;
        selected_icon = (struct SelModeIcon *)&icon_table;
        while ((s16)entry_index < 9U) {
            if ((s16)mode_id == selected_icon->mode)
                break;
            selected_icon++;
            entry_index++;
        }
        if ((s16)entry_index != 9U) {
            panel_x = (s16)((s16)entry_index % 3 * 192 + 128);
            panel_y = (s16)((s16)entry_index / 3 * 106 + 132);
            sel_disp_mode_panel(panel_x, panel_y, 10, 180, 92);
            sprite_set_cell_grid(0, 0, 40, 64, 4, 2);

            packet = sprite_default_packet;
            /* The selected table entry is shared by all of this item's draws. */
#define selected_icon ((struct SelModeIcon *)&icon_table + (s16)entry_index)
            packet.image = 0xA108;
            packet.x = (f32)panel_x;
            packet.y = (f32)panel_y;
            packet.z = 90.0f;
            packet.flags = 10;
            sprite_set_cell(&packet, 0xA108, (s16)(selected_icon->icon_cell % 4), (s16)(selected_icon->icon_cell / 4));
            SprToBuf(&packet);

            packet = sprite_default_packet;
            offset_y = (s16)label_offset;
            label_y = panel_y;
            label_y = label_y + offset_y;
            packet.image = selected_icon->image;
            packet.x = (f32)panel_x;
            packet.y = (f32)label_y;
            packet.z = 80.0f;
            packet.flags = 10;
            if (selected_mode != selected_icon->mode)
                packet.color = text;
            SprToBuf(&packet);

            {
                u32 shadow_x;
                packet = sprite_default_packet;
                shadow_y = (u32)offset_y + (panel_y + 3);
                shadow_x = panel_x + 3;
                packet.image = selected_icon->image;
                packet.x = (f32)(s32)shadow_x;
                packet.y = (f32)shadow_y;
                packet.z = 80.1f;
                packet.color = shadow_color;
                packet.alpha = 0.4f;
                packet.flags = 10;
                SprToBuf(&packet);
            }

            packet = sprite_default_packet;
            packet.image = selected_icon->image_lit;
            packet.x = (f32)panel_x;
            packet.y = (f32)label_y;
            packet.color = text_color;
            packet.alpha = 0.5f;
            packet.z = 83.0f;
            packet.flags = 10;
            if (selected_mode != selected_icon->mode)
                packet.color = accent;
            SprToBuf(&packet);
            if ((s16)label_offset != 0) {
                name_id = 2;
                font_reset();
                font_enable_shadow();
                font_enable_flags(0x80000000);
                font_set_style(2);
                font_set_align(9);
                font_set_scale(0.5f, 0.5f);
                font_set_pos((f32)panel_x, (f32)(panel_y + 25));
                font_set_z(83.0f);
                switch (selected_icon->mode) {
                case 11: name_id = 12; break;
                case 1: name_id = 2; break;
                case 0: name_id = 1; break;
                case 2: name_id = 3; break;
                case 3: name_id = 4; break;
                case 4: name_id = 5; break;
                case 7: name_id = 8; break;
                case 5: name_id = 6; break;
                case 6: name_id = 7; break;
                case 8: name_id = 9; break;
                }
                if (selected_mode != selected_icon->mode) {
                    font_set_color(text);
                }
                font_printf(sel_menu_names[(s16)name_id][(*(struct SelLanguageView *)&main_language).language]);
            }

            packet = sprite_default_packet;
            packet.image = 18;
            packet.x = (f32)panel_x;
            packet.y = (f32)panel_y;
            packet.z = 85.0f;
            packet.flags = 10;
            packet.alpha = 0.64705884f;
            if (selected_mode == selected_icon->mode) {
                if (race_select.mode != -1) {
                    packet.color.r = 80;
                    packet.color.g = 160;
                    packet.color.b = 160;
                    packet.scale_x *= 172.0f / (f32)(u32)bitmap_get_image_width(18);
                    packet.scale_y *= 84.0f / (f32)(u32)bitmap_get_image_height(packet.image);
                    SprToBuf(&packet);
                } else {
                    packet.color.r = (u8)(f32)(40.0f + (f32)(40.0f *
                        mathutil_sin((s32)(f32)(16384.0f + (f32)((f32)(65536.0f *
                        (f32)((*(struct SelFrameCountView *)&game_menu_frame_count).frame_count % 60)) / 60.0f)))));
                    packet.color.g = (u8)(f32)(80.0f + (f32)(80.0f *
                        mathutil_sin((s32)(f32)(16384.0f + (f32)((f32)(65536.0f *
                        (f32)((*(struct SelFrameCountView *)&game_menu_frame_count).frame_count % 60)) / 60.0f)))));
                    packet.color.b = (u8)(f32)(80.0f + (f32)(80.0f *
                        mathutil_sin((s32)(f32)(16384.0f + (f32)((f32)(65536.0f *
                        (f32)((*(struct SelFrameCountView *)&game_menu_frame_count).frame_count % 60)) / 60.0f)))));
                    packet.scale_x *= 172.0f / (f32)(u32)bitmap_get_image_width(packet.image);
                    packet.scale_y *= 84.0f / (f32)(u32)bitmap_get_image_height(packet.image);
                    packet.flags = 10;
                    SprToBuf(&packet);
                }
            } else {
                packet.color.r = 0;
                packet.color.g = 0;
                packet.color.b = 0;
                packet.scale_x *= 172.0f / (f32)(u32)bitmap_get_image_width(18);
                packet.scale_y *= 84.0f / (f32)(u32)bitmap_get_image_height(packet.image);
                SprToBuf(&packet);
            }
        }
        mode_id++;
    }
}

/* fzgx:end sel_disp_mode_menu */

/* fzgx:begin sel_disp_course_cursor */
static inline void sel_init_course_cursor_packet(FontDrawPacket *packet, u32 mode, u32 image) {
    static const GXColor color = {255, 0, 255, 0};
    packet->image = image;
    packet->flags = mode;
    packet->color = color;
}

void sel_disp_course_cursor(s32 x, s32 y, s32 w, s32 h, f32 alpha) {
    FontDrawPacket packet;
    s32 top;
    s32 left;
    s32 right;
    s32 bottom;

    packet = sprite_default_packet;
    left = x - w;
    top = y - h;
    packet.image = SEL_ICON(0xA12B);
    packet.alpha = alpha;
    packet.z = 0.1f;
    packet.x = left;
    packet.y = top;
    packet.flags = 0xF;
    SprToBuf(&packet);
    right = x + w;
    packet.x = right;
    packet.y = top;
    packet.flags = 0x8000D;
    SprToBuf(&packet);
    bottom = y + h;
    packet.x = left;
    packet.y = bottom;
    packet.flags = 0x100007;
    SprToBuf(&packet);
    packet.x = right;
    packet.y = bottom;
    packet.flags = 0x180005;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    sel_init_course_cursor_packet(&packet, 10, SEL_ICON(0xA12C));
    packet.alpha = alpha;
    packet.z = 0.6f;
    packet.x = left;
    packet.y = top;
    packet.flags = 0xF;
    SprToBuf(&packet);
    packet.x = right;
    packet.y = top;
    packet.flags = 0x8000D;
    SprToBuf(&packet);
    packet.x = left;
    packet.y = bottom;
    packet.flags = 0x100007;
    SprToBuf(&packet);
    packet.x = right;
    packet.y = bottom;
    packet.flags = 0x180005;
    SprToBuf(&packet);
}
/* fzgx:end sel_disp_course_cursor */

/* fzgx:begin sel_disp_cup_menu */
static inline s32 sel_clamp_cup(s16 cup) {
    if (cup < 0) return 0;
    return MIN(5, cup);
}

void sel_disp_cup_menu(RaceSelect *state) {
    s32 cup_index;
    s16 mode_names[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    s16 cup_names[11] = {23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 34};
    u32 icons[5] = {0xA102, 0xA103, 0xA104, 0xA105, 0xA106};
    u16 iconX[6][5] = {
        {0, 0, 0, 0, 0},
        {0x140, 0, 0, 0, 0},
        {0xA0, 0x1E0, 0, 0, 0},
        {0x82, 0x140, 0x1FE, 0, 0},
        {0x62, 0xF6, 0x18A, 0x21E, 0x21E},
        {0x50, 0xC8, 0x140, 0x1B8, 0x230},
    };
    u16 barWidth[6] = {0, 0, 0, 0xB0, 0x8E, 0x74};
    /* unusedWidth and unusedColors are never read. Retail keeps their initializers at pool 0x5FC..0x618,
     * right after this function's other local initializers, so the original declared them here. */
    u16 unusedWidth[6] = {0, 0, 0, 0x3D, 0x2C, 0x1F};
    GXColor unusedColors[5] = {
        {0xFF, 0x83, 0xF2, 0x00},
        {0x00, 0xCA, 0xFF, 0x00},
        {0x00, 0xF0, 0xAE, 0x00},
        {0xF0, 0xEC, 0xAA, 0x00},
        {0xD4, 0x18, 0x93, 0x00},
    };
    char buf[256];
    FontDrawPacket packet;
/* string table in the sel data block: [name id][language] */
#define NAME(id, lang) (((char *(*)[6])sel_menu_names)[id][lang])
    char *name;
    s32 lang;
    s16 cup;
    s16 mode;
    s32 mode_index;
    s32 i;
    s32 elapsed;
    s32 has_ax_cup;
    s32 has_diamond_cup;
    u8 count;
    s32 width;
    f32 w;
    f32 h;

    lang = (main_language == LANGUAGE_JAPANESE) ? LANGUAGE_ENGLISH : main_language;
    cup = state->cup;
    
    cup_index = sel_clamp_cup(cup);
    mode = state->mode;
    if (mode < 0) {
        mode_index = 0;
    } else {
        mode_index = 11;
        if ((u32)mode <= 11) {
            mode_index = mode;
        }
    }
    elapsed = game_frame_count - state->cursor_move_time[state->port];
    has_ax_cup = ((s32)game_progress_is_ax_cup_unlocked(race_select.mode == 1));
    has_diamond_cup = ((s32)game_progress_is_diamond_cup_unlocked());
    {
        s32 order[5] = {0, 1, 2, 3, 4};

        if (has_ax_cup) {
            if (has_diamond_cup) {
                count = 5;
            } else {
                count = 4;
                order[3] = 4;
            }
        } else if (has_diamond_cup) {
            count = 4;
        } else {
            count = 3;
        }

        if (race_select.flags & 4) {
            name = (sel_get_message(26, lang));
        } else {
            name = NAME(mode_names[mode_index], lang);
        }

        font_reset();
        font_set_type(8);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(0.0f);
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_spacing(2.0f, 0.0f);
        font_set_scale(0.6666666865348816f, 0.6666666865348816f);
        font_set_pos(320.0f, 120.0f);
        font_enable_uppercase();
        font_set_align(9);
        font_print(name);
        width = (s32)font_get_max_width(name);
        font_set_scale(1.0f, 1.0f);
        width = width / 2;
        font_set_pos(320.0f - width, 120.0f);
        font_set_align(10);
        font_print("[");
        font_set_pos(320.0f + width, 120.0f);
        font_set_align(8);
        font_print("]");

        sprintf(buf, "%s", NAME(cup_names[cup_index], lang));
        font_reset();
        font_set_type(8);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(0.0f);
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_spacing(2.0f, 0.0f);
        font_set_scale(1.0f, 1.0f);
        font_set_pos(320.0f, 349.0f);
        font_enable_uppercase();
        font_set_align(9);
        font_print(buf);
        width = (s32)font_get_max_width(NAME(cup_names[cup_index], lang));
        font_set_scale(1.3333333730697632f, 1.3333333730697632f);
        width = width / 2;
        font_set_pos(320.0f - width, 349.0f);
        font_set_align(10);
        font_print("[");
        font_set_pos(320.0f + width, 349.0f);
        font_set_align(8);
        font_print("]");

        for (i = 0; i < count; i++) {
            s32 x = iconX[count][order[i]];
            GXColor color = {0xA0, 0xA0, 0xA0, 0x00};
            GXColor flash = {0x00, 0x00, 0x00, 0x00};
            s16 j;
            s32 found;

            if (cup_index - 1 == order[i]) {
                f32 t;
                s32 c;
                s32 blink;

                blink = 0;
                t = MIN((f32)elapsed / 15.0f, 1.0f);
                c = (s32)(160.0f + (f32)(95.0f * t));
                color.r = color.g = color.b = c;
                if (state->decision_step[state->port] == 5 && state->decision_ok[state->port] != 0) {
                    blink = 1;
                }
                if (blink) {
                    s32 d = game_frame_count - state->decision_time[state->port];
                    if (d < 15) {
                        c = (s32)(128.0f * mathutil_sin((s32)(65536.0f * (f32)(d % 30) / 30.0f)));
                        flash.r = flash.g = flash.b = c;
                    }
                }
                sels_disp_cup_glow(cup_index, x, 247, 45, 1.0f);
            }

            packet = sprite_default_packet;
            packet.image = icons[order[i]];
            packet.x = x;
            packet.y = 247.0f;
            packet.z = 50.0f;
            packet.flags = 10;
            packet.color = color;
            packet.color_add = flash;
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = 0xA109;
            packet.x = x;
            packet.y = 243.0f;
            packet.z = 60.0f;
            packet.flags = 10;
            packet.color = color;
            packet.color_add = flash;
            sprite_draw_nine_slice((void *)(FontDrawPacket *)(&packet), barWidth[count], 92.0f, 32.0f, 28.0f);

            found = 0;
            for (j = 3; j >= 0; j--) {
                s32 offsets[4] = {-33, -11, 11, 33};

                if (game_progress_is_cup_won(j, order[i])) {
                    found = 1;
                }
                if (found) {
                    sprite_set_cell_grid(0, 0, 22, 24, 4, 1);
                    packet = sprite_default_packet;
                    packet.image = 0xA107;
                    sprite_set_cell(&packet, 0xA107, j % 4, 1);
                    packet.x = x + offsets[j];
                    packet.y = 175.0f;
                    packet.z = 61.0f;
                    packet.flags = 10;
                    SprToBuf(&packet);
                }
            }
        }
    }

    if (screen_is_wide()) {
        sprite_save_wide_anchor();
        sprite_clear_wide_anchor();
    }

    packet = sprite_default_packet;
    packet.image = 18;
    packet.x = 0.0f;
    packet.y = 160.0f;
    packet.z = 90.0f;
    w = bitmap_get_image_width(18);
    w = 640.0f / w;
    packet.scale_x *= w;
    packet.alpha = 0.4000000059604645f;
    packet.flags = 13;
    SprToBuf(&packet);
    packet.flags = 5;
    packet.y = 320.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = SEL_ICON_MOVED(0xA111, 0xA130);
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 95.0f;
    w = bitmap_get_image_width(SEL_ICON_MOVED(0xA111, 0xA130));
    w = 640.0f / w;
    packet.scale_x *= w;
    h = bitmap_get_image_height(packet.image);
    packet.flags = 10;
    h = 160.0f / h;
    packet.scale_y *= h;
    SprToBuf(&packet);

    if (screen_is_wide()) {
        sprite_restore_wide_anchor();
    }
}
#undef NAME
/* fzgx:end sel_disp_cup_menu */

/* fzgx:begin sel_disp_course_menu */
void sel_disp_course_menu(RaceSelect *input, u32 draw_model) {
    s32 i;
    RaceSelect *select;
    RaceSelect *race_setup;
    s32 has_extra_course;
    s32 has_sixth_course;
    u32 x;
    f32 flash_level;
    s32 is_flashing;
    u8 flash_timer;
    f32 timer;
    s16 course_id;
    u8 venue_id;
    u32 course_count;
    void *unused_ptr;
    u32 cursor_x;
    f32 cursor_alpha;
    u32 frame;
    FontDrawPacket packet;
    static const GXColor clear = {0x00, 0x00, 0x00, 0x00};
    GXColor color;
    GXColor fade;
    s16 group;
    s16 selected;
    select = input;
    race_setup = &race_select;
    selected = 0;
    has_extra_course = 0;
    if (race_setup->cup == 5 && (s32)game_progress_is_course_owned(0) != 0) {
        has_extra_course = 1;
    }
    has_sixth_course = ((u32)((-has_extra_course) | has_extra_course) >> 31);
    course_count = ((has_sixth_course + 5) & 0xFF);
    if (race_setup->cup == 0) {
        group = 1;
        selected = 0;
    } else {
        sels_find_cup_course(select->course, &group, &selected);
    }
    sels_disp_course_background((u8)select->course, 0, 0);
    if (memcard_get_busy_slots() == 0) {
        s32 left_x;
        sels_disp_cup_icons(group, 68, 120);
        sels_disp_course_name(select->course);
        sels_disp_course_music_toggle((u8)select->course);
        left_x = has_sixth_course ? 36 : 77;
        if ((s32)has_sixth_course != 0) {
            sels_disp_window_deco_6_courses(left_x, 348);
        } else {
            sels_disp_window_deco_5_courses(left_x, 348);
        }
    for (i = 0; i < (s32)course_count; i++) {
    x = left_x + 77 + i * 82;
    is_flashing = 0;
    if (i == selected) {
    flash_timer = sel_course_flash_timer;
    if (flash_timer != 0) {
    if (flash_timer > 15) {
    flash_level = (f32)((f32)(s32)(20 - flash_timer) / (5.0f));
    } else {
    if (flash_timer != 0) {
    timer = (f32)(u32)flash_timer;
    flash_level = (f32)(timer / (15.0f));
    }
    }
    is_flashing = 1;
    fade = clear;
    fade.r = 255.0f * flash_level;
    fade.g = 255.0f * flash_level;
    fade.b = 255.0f * flash_level;
    fade.a = 255.0f * flash_level;
    color = fade;
    }
    }
    course_id = (sels_get_cup_course(group, (s16)i));
    if (race_setup->cup == 0) {
    course_id = race_select.course;
    }
    venue_id = background_venue_ids[background_index_by_course[(s16)course_id]];
    packet = sprite_default_packet;
    if (sel_is_course_owned(course_id) != 0) {
    packet.image = (0x10000 - 24320);
    sprite_set_cell_grid(0, 0, 72, 72, 7, 2);
    sprite_set_cell(&packet, packet.image, (s16)(((s32)venue_id - 1) % 7), (s16)(((s32)venue_id - 1) / 7));
    } else {
    packet.image = SEL_ICON(0x10000 - 24272);
    }
    packet.x = (f32)(s32)x;
    packet.y = (366.0f);
    packet.z = (6e+01f);
    packet.flags = 10;
    if (is_flashing != 0) {
    packet.color_add = color;
    }
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0xA10E;
    packet.y = (366.0f);
    packet.x = (f32)(s32)x;
    packet.z = (5e+01f);
    packet.flags = 10;
    if (is_flashing != 0) {
    packet.color_add = color;
    }
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = SEL_ICON(0xA12F);
    packet.y = (366.0f);
    packet.x = (f32)(s32)x;
    packet.z = (4e+01f);
    packet.flags = 10;
    if (is_flashing != 0) {
    packet.color_add = color;
    }
    SprToBuf(&packet);
    }
    if (selected != -1) {
        cursor_x = (selected * 82) + (left_x + 77);
        if (select->decision_step[select->port] == 6 && select->decision_ok[select->port] != 0) {
            cursor_alpha = (1.0f);
        } else {
            frame = game_frame_count;
            cursor_alpha = (f32)(0.75 + (f64)(0.25 * mathutil_sin((s32)((65536.0f) * (f32)(frame % 60) / (6e+01f)))));
        }
        sel_disp_course_cursor(cursor_x, 366, 8, 9, cursor_alpha);
    }
    if (selected != -1) {
        sels_disp_course_difficulty(select->course);
    }
    }
    sel_disp_left_right_arrows( (RaceSelect *)(RaceSelect *)(select), 232);
    if ((s32)draw_model != 0) {
        sel_disp_course_model( (const SelCourseModelView *)(RaceSelect *)(select), 0);
    }
}
/* fzgx:end sel_disp_course_menu */

/* fzgx:begin sel_is_course_owned */
int sel_is_course_owned(s16 value) {
    switch (value) {
    case 0x24:
        return game_progress_is_course_owned(0);
    case 0x1f:
        return game_progress_is_course_owned(1);
    case 0x20:
        return game_progress_is_course_owned(2);
    case 0x21:
        return game_progress_is_course_owned(3);
    case 0x22:
        return game_progress_is_course_owned(4);
    case 0x23:
        return game_progress_is_course_owned(5);
    default:
        return 1;
    }
}
/* fzgx:end sel_is_course_owned */

/* fzgx:begin sel_disp_ac_course_menu */
static inline GXColor fade_color(GXColor c, f32 a) {
    c.r = a;
    c.g = a;
    c.b = a;
    c.a = a;
    return c;
}

void sel_disp_ac_course_menu(RaceSelect *select, s32 draw_model) {
    static const GXColor titleColor = {0xC8, 0xC8, 0xC8, 0x00};
    static const GXColor bannerColor = {0x00, 0x00, 0x00, 0x00};
    static const GXColor recordBoxColor = {0x00, 0xFF, 0x00, 0xFF};
    static const GXColor limitBoxColor = {0x00, 0xFF, 0x00, 0xFF};
    static const GXColor limitTextColor = {0xFF, 0x96, 0x03, 0x00};
    static const GXColor rankBoxColor = {0x00, 0xFF, 0x00, 0xFF};
    static const GXColor rankTextColor = {0xFF, 0xED, 0x00, 0x00};
    s32 panel_x;
    f32 shade;
    s32 index_or_flag;
    GXColor color;
    GXColor selectedColor;

    SelAxCourseMenuRecord rec;
    RankedTime best;
    RankedTime max_speed;
    RankedTime best_lap;
    FontDrawPacket pkt;
    s16 cup, index_in_cup;
    u32 i;
    s32 x, off;
    s16 t;
    f32 fade;
    s32 active;

    sels_find_cup_course(sel_ac_course_id, &cup, &index_in_cup);
    pkt = sprite_default_packet;
    {
        u32 background = background_index_by_course[sel_ac_course_id];
        u32 index = ((u8 *)&background_venue_ids)[background];

        pkt.color = titleColor;
        pkt.alpha = 0.8f;
        pkt.image = sel_course_image_ids[index];
    }
    sprite_draw_now(&pkt);

    color = bannerColor;
    panel_x = 38;
    if (race_select.mode != 2 && race_select.mode != 10 && sel_course_enlarge_timer != 0) {
        panel_x += (60 - sel_course_enlarge_timer) << 1;
        panel_x = panel_x <= 168 ? panel_x : 168;
    }
    if (sel_course_decide_frames != 0) {
        shade = 255.0f - (f32)(8.0f * (s32)(180 - sel_course_decide_frames));
        if (shade < 0.0f) {
            shade = 0.0f;
        }
        color.r = shade;
        color.g = shade;
        color.b = shade;
    }

    pkt = sprite_default_packet;
    pkt.image = 0x9F27;
    pkt.x = (f32)panel_x;
    pkt.y = 74.0f;
    pkt.color_add = color;
    pkt.flags |= 0x20000;
    sprite_draw_nine_slice(&pkt, 304.0f, 208.0f, 24.0f, 32.0f);

    pkt = sprite_default_packet;
    pkt.image = 0x9F28;
    pkt.x = (f32)panel_x;
    pkt.y = 130.0f;
    pkt.color_add = color;
    pkt.flags |= 0x20000;
    sprite_draw_nine_slice(&pkt, 304.0f, (f32)bitmap_get_image_height(0x9F28), 24.0f, 0.0f);

    pkt = sprite_default_packet;
    pkt.image = 0x9F28;
    pkt.x = (f32)panel_x;
    pkt.y = 250.0f;
    pkt.color_add = color;
    pkt.flags |= 0x20000;
    sprite_draw_nine_slice(&pkt, 304.0f, (f32)bitmap_get_image_height(0x9F28), 24.0f, 0.0f);

    font_reset();
    font_set_type(8);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_enable_flags(0x80000000);
    font_set_align(1);
    font_set_scale(0.9166667f, 0.9166667f);
    font_set_spacing(2.0f, 0.0f);
    font_set_pos(panel_x + 152, 86.0f);
    font_set_buffered(0);
    font_print(background_venue_names[background_index_by_course[sel_ac_course_id]]);

    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_enable_flags(0x80000000);
    font_set_align(1);
    font_set_spacing(2.0f, 0.0f);
    font_set_scale(0.6666667f, 0.6666667f);
    font_set_pos(panel_x + 152, 112.0f);
    font_set_buffered(0);
    font_print(background_course_names_by_language[sel_ac_course_id][main_language]);

    font_set_scale(0.75f, 0.75f);
    font_set_buffered(0);
    font_set_pos(panel_x + 106, 256.0f);
    {
        if ((s32)main_language == LANGUAGE_JAPANESE) {
            font_print("\x93\xEF\x88\xD5\x93x\x81" "F");
        } else {
            font_enable_flags(0x80000000);
            font_print_fit_width(100.0f, (FontStateView *)"Difficulty:");
        }
        for (index_or_flag = 1; (u8)index_or_flag <= index_in_cup + 1; index_or_flag++) {
            font_set_pos(138 + panel_x + (u8)index_or_flag * 18, 256.0f);
            font_print("\x81\x9A");
        }
        if (draw_model) {
            sel_disp_course_model((const SelCourseModelView *)select, panel_x);
        }

        pkt = sprite_default_packet;
        pkt.image = 0x9E28;
        t = bitmap_get_image_width(0x9E28);
        sprite_set_image_rect(&pkt, pkt.image, 0, 0, t, 12);
        pkt.x = panel_x + 10;
        pkt.y = 139.0f;
        pkt.color = recordBoxColor;
        sprite_draw_now(&pkt);

        ranking_get_course_records(sel_ac_course_id, &best.record, &max_speed.record, &best_lap.record);
        font_reset();
        font_enable_flags(0x80000000);
        font_set_type(36);
        font_set_buffered(0);
        font_set_pos(panel_x + 10, 151.0f);
        font_set_scale(0.72f, 0.72f);
        font_printf("%02d;%02d<%03d", (best.record.time >> 20) & 255, (best.record.time >> 12) & 255, best.record.time & 4095);

        if (race_select.mode == 10) {
            u32 packed;
            s32 time, limit;

            index_or_flag = 0;
            ax_get_dummy_course_record((u8)index_in_cup, (SelAxCourseRecordView *)&rec);
            time = rec.seconds * 1000 + rec.minutes * 60000 + rec.ms;
            packed = sel_ax_course_target_times[index_in_cup];
            limit = ((packed >> 12) & 255) * 1000 + ((packed >> 20) & 255) * 60000 + (packed & 4095);
            if (rec.run_count == 0 || time == 0x7FFFF) {
                index_or_flag = 1;
            }
            if (time > limit) {
                index_or_flag = 1;
            }
            if (index_or_flag) {
                pkt = sprite_default_packet;
                pkt.image = 0x9E28;
                sprite_set_image_rect(&pkt, pkt.image, 0, 36, 88, 12);
                pkt.x = panel_x + 292;
                pkt.y = 220.0f;
                pkt.flags = 7;
                pkt.color = limitBoxColor;
                sprite_draw_now(&pkt);

                font_reset();
                font_enable_flags(0x80000000);
                font_set_align(2);
                font_set_type(36);
                font_set_buffered(0);
                font_set_pos(panel_x + 292, 231.0f);
                font_set_color(limitTextColor);
                packed = sel_ax_course_target_times[index_in_cup];
                font_printf("%02d;%02d<%03d", (packed >> 20) & 255, (packed >> 12) & 255, packed & 4095);
            }
        }

        pkt = sprite_default_packet;
        pkt.image = 0x9E28;
        sprite_set_image_rect(&pkt, pkt.image, 40, 72, 32, 12);
        pkt.x = panel_x + 293;
        pkt.y = 102.0f;
        pkt.flags = 7;
        pkt.color = rankBoxColor;
        sprite_draw_now(&pkt);

        font_reset();
        font_enable_flags(0x80000000);
        font_set_align(2);
        font_set_type(36);
        font_set_buffered(0);
        font_set_pos(panel_x + 288, 112.0f);
        font_set_color(rankTextColor);
        font_printf("%d", sel_ax_course_lap_counts[ax_get_course_index(sel_ac_course_id)][0]);
    }

    if (select->mode == 9) {
        sel_disp_ac_entries();
    } else if (select->mode == 10) {
        sel_disp_ac_ghost_choice(select->decision_step[0] != 6);
        sel_disp_ac_course_record(select, 350, 146);
    }

    {
        u16 widths[7] = {0x2C, 0x14, 0x14, 0x14, 0x14, 0x14, 0x2C};
        u16 steps[6] = {0x60, 0x52, 0x52, 0x52, 0x52, 0x60};

        x = 0;
        off = 0;
        for (i = 0; i < 7; i++) {
            pkt = sprite_default_packet;
            pkt.image = 0x9F2B;
            t = bitmap_get_image_height(pkt.image);
            sprite_set_image_rect(&pkt, pkt.image, off, 0, widths[i], t);
            pkt.x = x + 58;
            pkt.y = 329.0f;
            pkt.z = 70.0f;
            pkt.flags = 10;
            SprToBuf(&pkt);
            x += steps[i];
            off += widths[i];
        }
        {
            s32 lengths[7] = {8, 0x94, 8, 0x9A, 8, 0x94, 8};

            pkt = sprite_default_packet;
            pkt.image = 0x9F10;
            pkt.x = 79.0f;
            pkt.y = 345.0f;
            pkt.z = 90.0f;
            for (i = 0; i < 7; i++) {
                pkt.scale_x = (f32)lengths[i] / 8.0f;
                pkt.scale_y = 4.0f;
                sprite_set_image_rect(&pkt, pkt.image, i * 8, 0, 8, 8);
                if ((s32)i - 1 >= 0) {
                    pkt.x += (f32)lengths[i - 1];
                }
                SprToBuf(&pkt);
            }

            pkt = sprite_default_packet;
            pkt.image = 0x9F10;
            pkt.x = 79.0f;
            pkt.y = 377.0f;
            pkt.z = 90.0f;
            for (i = 0; i < 7; i++) {
                pkt.scale_x = (f32)lengths[i] / 8.0f;
                pkt.scale_y = 1.0f;
                sprite_set_image_rect(&pkt, pkt.image, i * 8, 8, 8, 24);
                if ((s32)i - 1 >= 0) {
                    pkt.x += (f32)lengths[i - 1];
                }
                SprToBuf(&pkt);
            }

            pkt = sprite_default_packet;
            pkt.image = 0x9F2F;
            t = (s16)((s32)bitmap_get_image_height(0x9F2F) / 3);
            sprite_set_cell_grid(0, 0, (s16)bitmap_get_image_width(pkt.image), t, 1, 3);
            pkt.flags = 10;
            for (off = 0; off < 3; off++) {
                pkt.scale_x = 1.0f;
                pkt.scale_y = 1.0f;
                sprite_set_cell(&pkt, pkt.image, 0, (s16)off);
                pkt.x = 159 + off * 161;
                pkt.y = 389.0f;
                pkt.z = 85.0f;
                {
                    GXColor labelColor = {0xFF, 0xFF, 0xFF, 0x00};

                    pkt.color = labelColor;
                }
                pkt.flags = 10;
                SprToBuf(&pkt);
                pkt.x += 2.0f;
                pkt.y += 2.0f;
                pkt.z += 2.0f;
                {
                    GXColor labelShadowColor = {0x00, 0x00, 0x00, 0x00};

                    pkt.color = labelShadowColor;
                }
                SprToBuf(&pkt);
            }

            for (off = 0; off < 6; off++) {
                static const GXColor flashColor = {0x00, 0x00, 0x00, 0x00};

                active = 0;
                if (off == index_in_cup && sel_course_flash_timer != 0) {
                    if (sel_course_flash_timer > 15) {
                        fade = (f32)(20 - sel_course_flash_timer) / 5.0f;
                    } else if (sel_course_flash_timer != 0) {
                        fade = (f32)(u32)sel_course_flash_timer / 15.0f;
                    }
                    active = 1;
                    selectedColor = fade_color(flashColor, 255.0f * fade);
                }
                pkt = sprite_default_packet;
                pkt.image = 0x9F3B;
                sprite_set_cell_grid(0, 0, 72, 72, 3, 2);
                sprite_set_cell(&pkt, pkt.image, (s16)(off % 3), (s16)(off / 3));
                pkt.x = 113 + off * 82;
                pkt.y = 329.0f;
                pkt.z = 60.0f;
                pkt.flags = 10;
                if (active) {
                    pkt.color_add = selectedColor;
                }
                SprToBuf(&pkt);

                pkt = sprite_default_packet;
                pkt.image = 0x9F2A;
                pkt.x = 113 + off * 82;
                pkt.y = 329.0f;
                pkt.z = 50.0f;
                pkt.flags = 10;
                if (active) {
                    pkt.color_add = selectedColor;
                }
                SprToBuf(&pkt);

                pkt = sprite_default_packet;
                pkt.image = 0x9F38;
                pkt.x = 113 + off * 82;
                pkt.y = 329.0f;
                pkt.z = 40.0f;
                pkt.flags = 10;
                if (active) {
                    pkt.color_add = selectedColor;
                }
                SprToBuf(&pkt);
            }

            if (index_in_cup != -1) {
                /* The frame's centre. Retail keeps only index_in_cup * 82; that the four corners are offsets from a centre is
                 * how F-Zero AX has them (disc GFZJ8P Rev C, fzD.sel.rel, 0x9001b1a0). The numbers are GX's. */
                s32 cursorX = index_in_cup * 82 + 113;
                s32 cursorY = 329;
                static const GXColor cursorColor = {0xFF, 0x00, 0xFF, 0x00};

                if (select->decision_step[select->port] == 6 && select->decision_ok[select->port] != 0) {
                    fade = 1.0f;
                } else {
                    fade = 0.75 + 0.25 * mathutil_sin((s32)(65536.0f * (game_frame_count % 60) / 60.0f));
                }
                pkt = sprite_default_packet;
                pkt.image = 0x9F36;
                pkt.alpha = fade;
                pkt.z = 0.1f;
                pkt.x = cursorX - 8;
                pkt.y = cursorY - 9;
                pkt.flags = 15;
                SprToBuf(&pkt);
                pkt.x = cursorX + 8;
                pkt.y = cursorY - 9;
                pkt.flags = 0x8000D;
                SprToBuf(&pkt);
                pkt.x = cursorX - 8;
                pkt.y = cursorY + 9;
                pkt.flags = 0x100007;
                SprToBuf(&pkt);
                pkt.x = cursorX + 8;
                pkt.y = cursorY + 9;
                pkt.flags = 0x180005;
                SprToBuf(&pkt);

                pkt = sprite_default_packet;
                pkt.image = 0x9F37;
                pkt.flags = 10;
                pkt.color = cursorColor;
                pkt.alpha = fade;
                pkt.z = 0.6f;
                pkt.x = cursorX - 8;
                pkt.y = cursorY - 9;
                pkt.flags = 15;
                SprToBuf(&pkt);
                pkt.x = cursorX + 8;
                pkt.y = cursorY - 9;
                pkt.flags = 0x8000D;
                SprToBuf(&pkt);
                pkt.x = cursorX - 8;
                pkt.y = cursorY + 9;
                pkt.flags = 0x100007;
                SprToBuf(&pkt);
                pkt.x = cursorX + 8;
                pkt.y = cursorY + 9;
                pkt.flags = 0x180005;
                SprToBuf(&pkt);
            }
        }
    }
}
/* fzgx:end sel_disp_ac_course_menu */

/* fzgx:begin sel_disp_course_model */
void sel_disp_course_model(const SelCourseModelView *select, s32 x_offset) {
    if ((s8)sel_is_course_selectable[select->course] != 0) {
        if (select->flags & 0x40000000) {
            stage_draw_select(1, sel_course_decide_frames == 0, x_offset + 6, 0x81, 0x124, 0x68, 1.0f);
        } else {
            stage_draw_select(1, 1, (u32)(0.1f * (f32)screen_get_fb_width()), 0,
                (u32)(0.8f * (f32)screen_get_fb_width()),
                (u32)(0.8f * (f32)screen_get_xfb_height()), 1.3f);
        }
    }
}
/* fzgx:end sel_disp_course_model */

/* fzgx:begin sel_disp_ac_entries */
void sel_disp_ac_entries(void) {
    int i;
    struct SelAcEntryArgs entry;

    if (sel_course_enlarge_timer == 0) {
        for (i = 0; i < 4; i++) {
            entry.has_card = ((i % 2) == 0);
            entry.has_entered = ((i % 3) == 0);
            entry.slot = i;
            entry.player = i;
            entry.name[16] = 0;
            entry.unread_halfword = 999;
            entry.participation_count_0 = 999;
            entry.best_rank_0 = 30;
            sprintf(entry.name, ("\x83" "A\x83\x93\x83g\x83j\x83I\x82\xCE\x82\xCE\x82\xCE"));
            sel_disp_ac_entry( (struct SelAcEntry *)(void *)(&entry));
        }
    }
}
/* fzgx:end sel_disp_ac_entries */

/* fzgx:begin sel_disp_ac_ghost_choice */
/* Ghost menu names, five rows of six languages (pool 0x728..0x79C). No retail code reads the table, but
 * retail keeps it and its strings, so the original defined it here. */
const char *const sel_ghost_option_names[5][6] = {
    {"Ghost Off", "", "", "", "", "\x83S\x81[\x83X\x83g\x83I\x83t"},
    {"Rival Ghost", "", "", "", "", "\x83\x89\x83" "C\x83o\x83\x8B\x83S\x81[\x83X\x83g"},
    {"Fastest Ghost by each Machine", "", "", "", "", "\x8E\xD4\x8E\xED\x95\xCA\x83S\x81[\x83X\x83g"},
    {"Champion Ghost", "", "", "", "", "\x83`\x83\x83\x83\x93\x83s\x83I\x83\x93\x83S\x81[\x83X\x83g"},
    {"Staff Ghost", "", "", "", "", "\x83X\x83^\x83" "b\x83t\x83S\x81[\x83X\x83g"},
};


void sel_disp_ac_ghost_choice(s32 blink) {
    RaceSelect *state;
    s32 i;
    s16 selected;
    s16 width;
    s16 height;

    FontDrawPacket packet;
    state = &race_select;
    selected = state->ghost_choice;
    packet = sprite_default_packet;
    packet.image = 0x9f29;
    packet.x = 350.0f;
    packet.y = 74.0f;
    packet.z = 50.0f;
    sprite_draw_nine_slice(&packet, 252.0f, (f32)bitmap_get_image_height(0x9f29), 24.0f, 8.0f);
    packet = sprite_default_packet;
    packet.image = 18;
    packet.x = 350 + (bitmap_get_image_width(0x9f29) >> 1);
    packet.y = 74 + (bitmap_get_image_height(0x9f29) >> 1);
    packet.z = 55.0f;
    packet.scale_x *= 244.0f/(f32)bitmap_get_image_width(18);
    packet.scale_y *= 60.0f/(f32)bitmap_get_image_width(18);
    { GXColor color={0,0,0,0};
    packet.color =color; }
    packet.alpha = 0.5f;
    packet.flags = 10;
    SprToBuf( &packet);
    font_reset();
    font_set_align(9);
    font_set_scale(0.5833333f,0.5833333f);
    for (i=0;i<4;i++) {
        packet = sprite_default_packet;
        if (i==3 && selected==5) {
            packet.image=0x9f40;
        } else {
            packet.image=0x9f3f;
            height = bitmap_get_image_height(0x9f3f) >> 2;
            width = bitmap_get_image_width(packet.image);
            sprite_set_image_rect( &packet,packet.image,0,(s16)((i*bitmap_get_image_height(packet.image))/4),width,height);
        }
        packet.x=385+i*60;
        packet.y=98.0f;
        packet.z=40.0f;
        packet.flags=10;
        SprToBuf( &packet);
        if (i==selected || (i==3 && selected==5)) {
            packet=sprite_default_packet;
            packet.image=18;
            packet.x=385+i*60;
            packet.y=98.0f;
            packet.z=52.0f;
            packet.flags=10;
            packet.scale_x*=62.0f/(f32)bitmap_get_image_width(18);
            packet.scale_y*=38.0f/(f32)bitmap_get_image_width(18);
            { GXColor color={255,0,255,0};
            packet.color =color; }
            if (blink) {
                packet.alpha=(0.5f*(1.0f+mathutil_sin((s32)(65536.0f*(f32)(game_frame_count%60)/60.0f))))/2.0f;
            } else packet.alpha=0.5f;
            SprToBuf( &packet);
        }
    }
    {
    s16 ids[6]={11,12,13,14,-1,15};
    switch(main_language) {
    case LANGUAGE_JAPANESE:
        font_set_pos(350+(bitmap_get_image_width(0x9f29)>>1),120.0f);
        font_set_align(1);
        font_printf_fit_width((f32)((s32)bitmap_get_image_width(0x9f29)-26), sel_get_message(ids[state->ghost_choice],(s16)main_language));
        break;
    case LANGUAGE_ENGLISH:
    default:
        font_reset();
        font_set_pos(350+(bitmap_get_image_width(0x9f29)>>1),120.0f);
        font_set_align(1);
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_style(2);
        font_set_scale(0.47058824f,0.61960787f);
        font_printf(sel_get_message(ids[state->ghost_choice],(s16)main_language));
        break;
    }
    }
}
/* fzgx:end sel_disp_ac_ghost_choice */

/* fzgx:begin sel_disp_ac_course_record */
void sel_disp_ac_course_record(const RaceSelect *select, s32 x, s32 y) {
    FontDrawPacket packet;
    SelAxCourseRecordView rec;
    s16 cup;
    s16 index_in_cup;
    static const GXColor green = {0x00, 0xFF, 0x00, 0xFF};
    static const GXColor green2 = {0x00, 0xFF, 0x00, 0xFF};

    if (*(const s16 *)select != 9 || sel_course_decide_frames == 0) {
        packet = sprite_default_packet;
        packet.image = 12;
        packet.x = x;
        packet.y = y;
        packet.z = 50.0f;
        sels_find_cup_course(sel_ac_course_id, &cup, &index_in_cup);
        ax_get_dummy_course_record(((cup - 6) * 6 + index_in_cup) & 0xFF, &rec);
        if (rec.run_count == 0 || (rec.minutes == 8 && rec.seconds == 44 && rec.ms == 287)) {
            sprite_draw_nine_slice(&packet, 256.0f, 136.0f, 8.0f, 8.0f);
            font_reset();
            font_set_type(5);
            font_enable_flags(0x80000000);
            font_set_vertex_callback(sprite_skew_callback);
            font_set_vertex_callback_param(5.0f);
            font_set_align(9);
            font_set_pos(x + 124, y + 68);
            font_printf("NO DATA");
        } else {
            packet = sprite_default_packet;
            packet.image = 0x9E14;
            packet.flags = 10;
            packet.u0 = 0.0f;
            packet.u1 = 0.5f + packet.u0;
            packet.v0 = packet.u0;
            packet.v1 = packet.u1;
            packet.x = x + 17;
            packet.y = y + 11;
            packet.scale_x = 0.4f;
            packet.scale_y = 0.3f;
            packet.z = 0.09f;
            SprToBuf(&packet);
            font_reset();
            font_set_align(8);
            font_set_scale(0.458333343f, 0.5f);
            font_enable_flags(0x80000000);
            font_set_z(0.0900000036f);
            font_set_pos(x + 32, y + 11);
            font_print_fit_width(72.0f, (FontStateView *)"\x82\xA2\x82\xEB\x82\xCD\x82\xC9\x82\xD9\x82\xD6\x82\xC6\x82\xBF");
            packet = sprite_default_packet;
            packet.image = 0x9500;
            packet.x = x + 116;
            packet.y = y + 11;
            packet.z = 9.0f;
            packet.flags = 10;
            packet.scale_x *= 0.8f;
            packet.scale_y *= 0.8f;
            sprite_draw_rank_icon(&packet, 0);
            font_set_align(10);
            font_set_pos(x + 240, y + 11);
            font_print_fit_width(112.0f, (FontStateView *)"Z\x8B\x89");
            font_set_align(8);
            font_set_pos(x + 32, y + 24);
            if (main_language == LANGUAGE_JAPANESE) {
                font_printf("\x91\x96\x8Ds\x89\xF1\x90\x94 %d\x89\xF1", rec.run_count);
            } else {
                font_set_space_scale(0.5f);
                font_enable_flags(0x80000000);
                font_printf("Participating %d Time%s", rec.run_count, rec.run_count < 2 ? "" : "s");
            }
            font_reset();
            font_enable_flags(0x80000000);
            font_set_align(0);
            font_set_type(36);
            font_set_z(0.0900000036f);
            sels_disp_ax_course_record_window(x, y, 0x9F3C, 0);
            packet = sprite_default_packet;
            packet.image = 0x9E28;
            packet.flags = 5;
            packet.u0 = 0.0f;
            packet.u1 = 1.0f;
            packet.v0 = 0.625f;
            packet.v1 = 0.75f;
            packet.x = x + 62;
            packet.y = y + 88;
            packet.scale_x = 1.0f;
            packet.scale_y = 0.125f;
            packet.z = 0.09f;
            packet.color = green;
            SprToBuf(&packet);
            font_reset();
            font_enable_flags(0x80000000);
            font_set_align(0);
            font_set_type(36);
            font_set_z(0.0900000036f);
            font_set_scale(0.720000029f, 0.720000029f);
            font_set_pos(x + 104, y + 98);
            font_printf("%d", rec.max_speed);
            packet = sprite_default_packet;
            packet.image = 0x9E28;
            packet.flags = 5;
            packet.u0 = 0.0f;
            packet.u1 = 1.0f;
            packet.v0 = 0.875f;
            packet.v1 = 1.0f;
            packet.x = x + 154;
            packet.y = y + 99;
            packet.scale_x = 1.0f;
            packet.scale_y = 0.125f;
            packet.z = 0.0900000036f;
            SprToBuf(&packet);
            if (rec.max_speed_car < 41) {
                packet = sprite_default_packet;
                packet.image = 0x9E2D;
                packet.flags = 10;
                packet.u0 = 0.166666672f * (rec.max_speed_car % 6);
                packet.u1 = 0.166666672f * (rec.max_speed_car % 6 + 1);
                packet.v0 = 0.142857149f * (rec.max_speed_car / 6);
                packet.v1 = 0.142857149f * (rec.max_speed_car / 6 + 1);
                packet.x = x + 26;
                packet.y = y + 111;
                packet.scale_x = 0.100000009f;
                packet.scale_y = 0.0857142955f;
                packet.z = 0.0900000036f;
                SprToBuf(&packet);
            } else {
                packet = sprite_default_packet;
                packet.image = 0x9E2D;
                packet.flags = 10;
                packet.u0 = 0.833333373f;
                packet.u1 = 1.0f;
                packet.v0 = 0.857142925f;
                packet.v1 = 1.0f;
                packet.x = x + 26;
                packet.y = y + 111;
                packet.scale_x = 0.100000009f;
                packet.scale_y = 0.0857142955f;
                packet.z = 0.0900000036f;
                SprToBuf(&packet);
            }
            packet = sprite_default_packet;
            packet.image = 0x9E28;
            packet.flags = 5;
            packet.u0 = 0.0f;
            packet.u1 = 1.0f;
            packet.v0 = 0.75f;
            packet.v1 = 0.875f;
            packet.x = x + 62;
            packet.y = y + 112;
            packet.scale_x = 1.0f;
            packet.scale_y = 0.125f;
            packet.z = 0.09f;
            packet.color = green2;
            SprToBuf(&packet);
            font_set_scale(0.720000029f, 0.720000029f);
            font_set_pos(x + 95, y + 122);
            font_printf("%02d;%02d<%03d", rec.best_lap_minutes, rec.best_lap_seconds, rec.best_lap_ms);
            if (rec.best_lap_car < 41) {
                packet = sprite_default_packet;
                packet.image = 0x9E2D;
                packet.flags = 10;
                packet.u0 = 0.166666672f * (rec.best_lap_car % 6);
                packet.u1 = 0.166666672f * (rec.best_lap_car % 6 + 1);
                packet.v0 = 0.142857149f * (rec.best_lap_car / 6);
                packet.v1 = 0.142857149f * (rec.best_lap_car / 6 + 1);
                packet.x = x + 226;
                packet.y = y + 111;
                packet.scale_x = 0.100000009f;
                packet.scale_y = 0.0857142955f;
                packet.z = 0.0900000036f;
                SprToBuf(&packet);
            } else {
                packet = sprite_default_packet;
                packet.image = 0x9E2D;
                packet.flags = 10;
                packet.u0 = 0.833333373f;
                packet.u1 = 1.0f;
                packet.v0 = 0.857142925f;
                packet.v1 = 1.0f;
                packet.x = x + 226;
                packet.y = y + 111;
                packet.scale_x = 0.100000009f;
                packet.scale_y = 0.0857142955f;
                packet.z = 0.0900000036f;
                SprToBuf(&packet);
            }
        }
    }
}
/* fzgx:end sel_disp_ac_course_record */

/* fzgx:begin sel_disp_left_right_arrows */

#define sel_pad_view ((SelPadButtons *)&pad_buttons)

void sel_disp_left_right_arrows(const RaceSelect *select, s32 y) {
    s16 move_time;
    u32 angle;
    u32 elapsed_angle;
    f32 pulse;
    s32 i;
    s16 id = select->cup;
    if (sels_get_cup_course_num(id) >= 2) {
        move_time = select->cursor_move_time[select->port];
        for (i = 0; i < 4; i++) {
            if (pad_status[i].err != -1 &&
                (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31))) {
                if (PAD_BIT(sel_pad_view[i].repeat_buttons, 1) || PAD_BIT(sel_pad_view[i].repeat_analog, 1) ||
                    PAD_BIT(sel_pad_view[i].repeat_buttons, 0) || PAD_BIT(sel_pad_view[i].repeat_analog, 0)) {
                    move_time = select->cursor_move_time[i];
                    if (PAD_BIT(sel_pad_view[i].repeat_buttons, 1) || PAD_BIT(sel_pad_view[i].repeat_analog, 1)) {
                        sel_left_right_arrow_side = 0;
                    }
                    if (PAD_BIT(sel_pad_view[i].repeat_buttons, 0) || PAD_BIT(sel_pad_view[i].repeat_analog, 0)) {
                        sel_left_right_arrow_side = 1;
                    }
                }
            }
        }
        elapsed_angle = (game_frame_count - (s16)move_time) * 21;
        angle = 180;
        if (elapsed_angle <= 180) angle = elapsed_angle;
        pulse = mathutil_sin((s32)(182.04444885253906f * (f32)angle));
        sel_disp_side_arrow(38, y, sel_left_right_arrow_side == 1 ? pulse : 0.0f, 1);
        sel_disp_side_arrow(38, y, sel_left_right_arrow_side == 0 ? pulse : 0.0f, 0);
    }
}

#undef sel_pad_view
/* fzgx:end sel_disp_left_right_arrows */

/* fzgx:begin sel_disp_side_arrow */
void sel_disp_side_arrow(s32 x, s32 y, f32 t, s32 flag) {
    FontDrawPacket packet;
    static const GXColor color = {0, 240, 240, 255};

    packet = sprite_default_packet;
    packet.image = 0x9A00;
    packet.y = y;
    packet.z = 40.0f;
    packet.color = color;
    packet.scale_x *= 1.0f + 0.1411764770746231f * t;
    packet.scale_y *= 1.0f + 0.1411764770746231f * t;
    packet.color_add.r = packet.color_add.g = packet.color_add.b = 109.07058715820312f * t;
    if (flag) {
        packet.x = x;
        packet.x -= (f32)(10.0f * (72.0f * t / 255.0f));
        packet.flags = 0x8000A;
        SprToBuf(&packet);
    } else {
        packet.x = 640.0f - x;
        packet.x += (f32)(10.0f * (72.0f * t / 255.0f));
        packet.flags = 10;
        SprToBuf(&packet);
    }
}
/* fzgx:end sel_disp_side_arrow */

/* fzgx:begin sel_disp_car_view */
void sel_disp_car_view(void) {
    FontDrawPacket desc;
    SelParam param;
    s16 col;
    s16 row;
    s16 car;

    param.cam_pos_and_intr[0] = 0.0f;
    param.cam_pos_and_intr[1] = 0.0f;
    param.cam_pos_and_intr[2] = -15.0f;
    param.cam_pos_and_intr[3] = 0.0f;
    param.cam_pos_and_intr[4] = 0.0f;
    param.cam_pos_and_intr[5] = 0.0f;
    param.cars = sel_car_models;
    param.custom_cars = sel_custom_car_models;
    param.lod = sel_config_car_lod;
    param.player_states = ((u8 *)race_select.screen_states) + (s16)(mode_current_submode - SMD_SEL_MODE) * 0x94 + 0x24;
    param.id = race_select.port;

    car = race_select.players[param.id].car;
    if (car >= 41 && car <= 48 && mode_current_submode == SMD_SEL_CUST_LOAD) {
        return;
    }

    desc = sprite_default_packet;
    desc.x = (s32)(screen_is_wide() ? 72 : 88);
    car = race_select.players[param.id].car;
    desc.y = 366.0f;
    if (car == CAR_SCARP) {
        desc.y += 19.0f;
    }
    if (car == CAR_RROCK) {
        desc.y += 10.0f;
    }
    desc.z = 60.0f;
    desc.flags = 0x400000A;
    desc.vertex_callback = sel_car_view_vertex_callback;
    if (sel_half_size_views[0] != 0) {
        desc.scale_x *= 2.0f;
        desc.scale_y *= 2.0f;
    }

    render_view_init( sel_car_views, screen_get_fb_width() >> 1, screen_get_efb_height() >> 1);
    sel_car_views[0].fov_y = 55.0f;
    sel_find_car_cell(&col, &row, race_select.players[param.id].car, 0);
    param.bits[param.id] = !!(sel_car_map[row][col].flags & 0x80000000);
    render_view_draw_as_sprite(sel_car_views, &desc, (RenderViewCallback)sels_car_view_callback, &param);
}
/* fzgx:end sel_disp_car_view */

/* fzgx:begin sel_disp_car_view_ac */
void sel_disp_car_view_ac(void) {
    s16 car;
    s16 a;
    s16 b;
    FontDrawPacket init;
    SelCarDesc desc;

    desc.cam_pos_x = 0.5f;
    desc.cam_pos_y = -4.5f;
    desc.cam_pos_z = -17.5f;
    desc.cam_intr_x = 0.5f;
    desc.cam_intr_y = 0.0f;
    desc.cam_intr_z = 0.0f;
    desc.cars = sel_car_models;
    desc.custom_cars = sel_custom_car_models;
    desc.lod = sel_config_car_lod;
    desc.player_states = race_select.screen_states[(s16)(mode_current_submode - SMD_SEL_MODE)].player_states;
    desc.idx = race_select.port;
    desc.link_index = (u8)link_get_own_index();
    car = race_select.players[desc.idx].car;
    init = sprite_default_packet;
    init.x = 320.0f;
    init.y = (f32)(car < 41 ? sels_car_view_y_offsets[car] + 0xCD : 0xCD);
    init.flags = 0x400000A;
    init.vertex_callback = sel_car_view_vertex_callback;
    init.z = 89.0f;
    if (sel_half_size_views[0] != 0) {
        init.scale_x *= 2.0f;
        init.scale_y *= 2.0f;
    }
    init.scale_x *= (init.scale_y *= 0.627451f);
    render_view_init(sel_car_views, 640, 400);
    sel_car_views[0].fov_y = 30.0f;
    sel_find_car_cell(&a, &b, car, 0);
    desc.flags[desc.idx] = (sel_car_map[b][a].flags & 0x80000000) != 0;
    render_view_draw_as_sprite(sel_car_views, &init, (RenderViewCallback)sels_car_view_callback, &desc);
}
/* fzgx:end sel_disp_car_view_ac */

/* fzgx:begin sel_car_view_vertex_callback */
void sel_car_view_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    GXColor color;

    color.a = 0xff;
    gx_cache_set_tev_kcolor(3, color);
    gx_cache_set_tev_kalpha_sel(0, 0x1f);
    gx_cache_set_tev_alpha_in(0, 4, 7, 6, 7);
    gx_cache_set_tev_alpha_op(0, 0xe, 0, 0, 0, 0);
}
/* fzgx:end sel_car_view_vertex_callback */

/* fzgx:begin sel_disp_pilot_view */
/* label x: right-aligned against the screen edge, narrower in widescreen */

#define SEL_LABEL_X() (640.0f - (f32)(screen_is_wide() ? 0x48 : 0x58))

void sel_disp_pilot_view(void) {
    FontDrawPacket pkt2;
    FontDrawPacket pkt;
    FontDrawPacket pkt3;
    s16 row;
    s16 col;
    s16 sel;
    s16 v;
    s32 q;
    s32 r;
    s32 player;
    s32 flag;
    s32 w;
    s8 load_state;
    RenderView *view;

    if (race_select.flags & 0x100) {
        player = (s16)race_select.port;
        v = sels_get_stock_car(race_select.players[player].car);
        sel_find_car_cell(&col, &row, race_select.players[player].car, 0);
        if (!(sel_car_map[row][col].flags & 0x80000000)) {
            /* card icon */
            pkt = sprite_default_packet;
            pkt.image = 0x9C04;
            q = v / 6;
            r = v % 6;
            pkt.x = 0.0078431377f + (f32)r / 6.0f;
            pkt.y = 0.0078431377f + (f32)q / 7.0f;
            pkt.scale_x *= 0.14901961f;
            pkt.scale_y *= 0.14117648f;
            sprite_add_mask(&pkt);

            /* label */
            pkt2 = sprite_default_packet;
            pkt2.image = 0xA000;
            w = screen_is_wide() ? 0x48 : 0x58;
            pkt2.x = 640.0f - (f32)w;
            pkt2.y = 366.0f;
            pkt2.z = 85.0f;
            pkt2.flags = 0x0400000A;
            sprite_set_cell_grid(0, 0, 0x78, 0x78, 6, 7);
            sprite_set_cell(&pkt2, pkt2.image, r, q);
            pkt2.vertex_callback = sel_noise_vertex_callback;
            flag = (game_frame_count - race_select.cursor_move_time[player] > 30 ||
                    (race_select.decision_time[player] != 0 && race_select.decision_ok[player] != 0)) ? 1 : 0;
            pkt2.vertex_callback_param = (f32)flag;
            sprite_use_mask(&pkt2);
            SprToBuf(&pkt2);
        }
    } else {
        sel = race_select.port;
        pkt3 = sprite_default_packet;
        pkt3.x = SEL_LABEL_X();
        pkt3.y = 366.0f;
        pkt3.z = 85.0f;
        load_state = sel_pilot_view_load_states[sel].load_state;
        pkt3.vertex_callback_param = (f32)(load_state == 4);
        pkt3.flags = 0x0400000A;
        pkt3.vertex_callback = sel_noise_vertex_callback;
        view = sel_rob_views;
        if (load_state == 4) {
            render_view_init( view, 0x70, 0x70);
            view->fov_y = 30.0f;
            render_view_draw_to_image(view, (RenderViewCallback)sel_pilot_view_callback, &sel);
        }
        if (sel_half_size_views[0]) {
            pkt3.scale_x *= 2.0f;
            pkt3.scale_y *= 2.0f;
        }
        sprite_add_pixels(&pkt3, view->format, view->texture_width, view->texture_height, view->image);
    }
}
#undef SEL_LABEL_X
/* fzgx:end sel_disp_pilot_view */

/* fzgx:begin sel_disp_pilot_view_ac */
/* FILE-SCOPE */
void sel_disp_pilot_view_ac(void) {
    s8 *tab;
    RenderView *p;
    s16 idx;
    FontDrawPacket view_pkt;
    FontDrawPacket pkt;

    idx = race_select.port;

    pkt = sprite_default_packet;
    pkt.image = 0x9E1F;
    sprite_add_mask(&pkt);

    view_pkt = sprite_default_packet;
    tab = &sel_pilot_view_load_states[0].load_state;
    view_pkt.x = 586.0f;
    view_pkt.y = 172.0f;
    view_pkt.z = 400.0f;
    view_pkt.vertex_callback_param = (f32)(tab[idx * 0x14] == 4);
    view_pkt.flags = 0x500000B;
    view_pkt.vertex_callback = sel_noise_vertex_callback;
    view_pkt.alpha = 0.7f;
    sprite_use_mask(&view_pkt);

    p = sel_rob_views;
    if (tab[idx * 0x14] == 4) {
        render_view_init(p, bitmap_get_image_width(pkt.image), bitmap_get_image_height(pkt.image));
        p->fov_y = 30.0f;
        render_view_draw_to_image(p, (RenderViewCallback)sel_pilot_view_callback_ac, (void *)&idx);
    }

    if (sel_half_size_views[0]) {
        view_pkt.scale_x *= 2.0f;
        view_pkt.scale_y *= 2.0f;
    }

    sprite_add_pixels(&view_pkt, p->format, p->texture_width, p->texture_height, p->image);
}
/* fzgx:end sel_disp_pilot_view_ac */

/* fzgx:begin sel_pilot_view_callback */
#define GAME_VEC3_H

s32 sel_pilot_view_callback(s16 *id) {
    Vec3 pos;
    Vec3 intr;
    Vec3 a;
    Vec3 b;
    s16 col;
    s16 row;
    u32 flag;
    s16 n;
    u32 intr_x;

    sel_disp_wave_rings();

    pos.x = 0.55 * -mathutil_sin(0xEEE);
    pos.y = 0.83f;
    pos.z = 0.55 * -mathutil_sin(0x4EEE);
    intr.x = 0.0f;
    intr.y = 0.83f;
    intr.z = 0.0f;

    if (sel_pilot_view_load_states[*id].load_state == (s32)4) {
        sel_find_car_cell(&col, &row, race_select.players[*id].car, 0);
        n = *id;
        flag = sel_car_map[row][col].flags >> 31;
        intr_x = ((u32 *)&intr)[0];
        ((u32 *)&b)[1] = ((u32 *)&intr)[1];
        ((u32 *)&b)[0] = intr_x;
        ((u32 *)&b)[2] = ((u32 *)&intr)[2];
        a = pos;
        sels_disp_rob(n, &a, &b, sel_pilots, sel_partner_robs[0], flag);
    }
    return 0;
}
/* fzgx:end sel_pilot_view_callback */

/* fzgx:begin sel_pilot_view_callback_ac */
s32 sel_pilot_view_callback_ac(s16 *id) {
    s16 k = sels_get_car_chara_id(race_select.players[*id].car);
    /* 41 entries: an s16 angle in degrees, then four floats */
    SelPilotViewCamera table[41] = {
        {16, 0.5600000023841858f, 0.8899999856948853f, 0.019999999552965164f, 0.8799999952316284f},
        {15, 0.4699999988079071f, 0.8100000023841858f, 0.009999999776482582f, 0.8100000023841858f},
        {19, 0.47999998927116394f, 0.9100000262260437f, 0.0f, 0.8399999737739563f},
        {23, 0.49000000953674316f, 0.8999999761581421f, -0.009999999776482582f, 0.8399999737739563f},
        {17, 0.5199999809265137f, 0.8799999952316284f, 0.009999999776482582f, 0.8399999737739563f},
        {36, 0.5699999928474426f, 0.8600000143051147f, 0.009999999776482582f, 0.8500000238418579f},
        {13, 0.4699999988079071f, 0.8700000047683716f, 0.009999999776482582f, 0.8399999737739563f},
        {24, 0.5699999928474426f, 1.0700000524520874f, -0.009999999776482582f, 0.8899999856948853f},
        {23, 0.6399999856948853f, 0.8899999856948853f, 0.019999999552965164f, 0.7900000214576721f},
        {5, 0.4699999988079071f, 0.8799999952316284f, 0.009999999776482582f, 0.8299999833106995f},
        {17, 0.6299999952316284f, 0.8899999856948853f, 0.05999999865889549f, 0.7900000214576721f},
        {11, 0.4399999976158142f, 0.75f, 0.0f, 0.8500000238418579f},
        {22, 0.4399999976158142f, 0.8799999952316284f, 0.009999999776482582f, 0.8399999737739563f},
        {18, 0.47999998927116394f, 0.8500000238418579f, 0.009999999776482582f, 0.8500000238418579f},
        {29, 0.6800000071525574f, 0.9599999785423279f, 0.029999999329447746f, 0.8100000023841858f},
        {0, 0.3700000047683716f, 1.0f, 0.029999999329447746f, 0.8600000143051147f},
        {11, 0.5f, 0.8700000047683716f, 0.009999999776482582f, 0.8399999737739563f},
        {20, 0.4300000071525574f, 0.8999999761581421f, 0.03999999910593033f, 0.8299999833106995f},
        {15, 0.6299999952316284f, 0.8600000143051147f, 0.0f, 0.8700000047683716f},
        {3, 0.5199999809265137f, 0.7900000214576721f, 0.009999999776482582f, 0.8500000238418579f},
        {5, 0.5f, 0.8500000238418579f, 0.009999999776482582f, 0.8600000143051147f},
        {21, 0.5799999833106995f, 0.7599999904632568f, 0.009999999776482582f, 0.8399999737739563f},
        {8, 0.44999998807907104f, 0.8899999856948853f, 0.029999999329447746f, 0.8600000143051147f},
        {30, 0.49000000953674316f, 0.9200000166893005f, 0.009999999776482582f, 0.8500000238418579f},
        {0, 0.4399999976158142f, 0.8799999952316284f, 0.009999999776482582f, 0.8600000143051147f},
        {22, 0.4300000071525574f, 0.8899999856948853f, 0.0f, 0.800000011920929f},
        {16, 0.5199999809265137f, 0.6899999976158142f, 0.019999999552965164f, 0.8500000238418579f},
        {6, 0.4699999988079071f, 0.75f, -0.009999999776482582f, 0.8500000238418579f},
        {25, 0.5899999737739563f, 0.8399999737739563f, 0.029999999329447746f, 0.8199999928474426f},
        {5, 0.5099999904632568f, 0.8600000143051147f, 0.0f, 0.8399999737739563f},
        {4, 0.4699999988079071f, 0.949999988079071f, 0.009999999776482582f, 0.8199999928474426f},
        {16, 0.6600000262260437f, 0.9900000095367432f, 0.03999999910593033f, 0.8799999952316284f},
        {11, 0.44999998807907104f, 0.8899999856948853f, 0.009999999776482582f, 0.8399999737739563f},
        {6, 0.699999988079071f, 1.2899999618530273f, -0.009999999776482582f, 0.8500000238418579f},
        {3, 0.4699999988079071f, 0.8700000047683716f, 0.009999999776482582f, 0.9100000262260437f},
        {8, 0.47999998927116394f, 0.9200000166893005f, 0.0f, 0.8399999737739563f},
        {6, 0.4399999976158142f, 0.8299999833106995f, 0.0f, 0.7900000214576721f},
        {7, 0.4099999964237213f, 0.9700000286102295f, 0.009999999776482582f, 0.8199999928474426f},
        {17, 0.7300000190734863f, 0.8899999856948853f, 0.029999999329447746f, 0.8100000023841858f},
        {0, 0.9599999785423279f, 0.8700000047683716f, 0.019999999552965164f, 0.8500000238418579f},
        {5, 0.46000000834465027f, 0.8199999928474426f, -0.019999999552965164f, 0.8500000238418579f},
    };
    SelPilotViewCamera *e;
    Vec3 pos;
    Vec3 intr;
    s16 col;
    s16 row;
    s16 n;
    u32 flag;
    Vec3 a;
    Vec3 b;
    u32 intr_x;

    if ((u32)k > 40 ? 0 : k >= 0) {
        e = &table[k];
    } else {
        e = table;
    }
    pos.x = e->dist * -mathutil_sin((s32)(182.04444885253906f * e->angle));
    pos.y = e->pos_y;
    pos.z = e->dist * -mathutil_sin((s16)((s32)(182.04444885253906f * e->angle) + 0x4000));
    intr.x = e->intr_x;
    intr.y = e->intr_y;
    intr.z = 0.0f;

    if (sel_pilot_view_load_states[*id].load_state == 4) {
        sel_find_car_cell(&col, &row, race_select.players[*id].car, 0);
        n = *id;
        flag = sel_car_map[row][col].flags >> 31;
        /* word copies in sel_pilot_view_callback's order: retail loads x, z, y and stores y first */
        intr_x = ((u32 *)&intr)[0];
        ((u32 *)&b)[1] = ((u32 *)&intr)[1];
        ((u32 *)&b)[0] = intr_x;
        ((u32 *)&b)[2] = ((u32 *)&intr)[2];
        a = pos;
        sels_disp_rob(n, &a, &b, sel_pilots, sel_partner_robs[0], flag);
    }
    return 0;
}
/* fzgx:end sel_pilot_view_callback_ac */

/* fzgx:begin sel_window_cover_vertex_callback */
void sel_window_cover_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    SelRect *rect = &sel_window_cover_rects[(s16)packet->vertex_callback_param];

    gx_cache_set_scissor(rect->x, rect->y, rect->w, rect->h);
}
/* fzgx:end sel_window_cover_vertex_callback */

/* fzgx:begin sel_circle_cover_vertex_callback */
void sel_circle_cover_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    SelRect *rect = &sel_circle_cover_rects[(s16)packet->vertex_callback_param];

    gx_cache_set_scissor(rect->x, rect->y, rect->w, rect->h);
}
/* fzgx:end sel_circle_cover_vertex_callback */

/* fzgx:begin sel_disp_player_window_covers */
static void sel_disp_window_cover(u8 player, f32 t, s16 x, f32 y) {
    FontDrawPacket packet;
    f32 scale;
    f32 slide;

    scale = (f32)screen_get_xfb_height() / 480.0f;
    slide = 88.0f * CLAMP_LOW_FIRST(t, 0.0f, 1.0f);
    sel_window_cover_rects[player].x = sprite_get_wide_x(x);
    sel_window_cover_rects[player].y = y * scale;
    sel_window_cover_rects[player].w = sprite_get_wide_width(144);
    sel_window_cover_rects[player].h = 116.0f * scale;
    packet = sprite_default_packet;
    packet.image = SEL_ICON(0x9D0D);
    packet.x = (f32)x - slide;
    packet.y = y;
    packet.z = 5.0f;
    packet.flags = 0x4000005;
    packet.vertex_callback = sel_window_cover_vertex_callback;
    packet.vertex_callback_param = (f32)player;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = SEL_ICON(0x9D0E);
    packet.x = (f32)(x + 144) + slide;
    packet.y = y;
    packet.z = 5.0f;
    packet.flags = 0x4000007;
    packet.vertex_callback = sel_window_cover_vertex_callback;
    packet.vertex_callback_param = (f32)player;
    SprToBuf(&packet);
}

static void sel_disp_circle_cover(u8 player, f32 t, s16 x, f32 y) {
    FontDrawPacket packet;
    f32 scale;
    f32 slide;

    scale = (f32)screen_get_xfb_height() / 480.0f;
    slide = 16.0f * CLAMP_LOW_FIRST(t, 0.0f, 1.0f);
    sel_circle_cover_rects[player].x = sprite_get_wide_x(x);
    sel_circle_cover_rects[player].y = y * scale;
    sel_circle_cover_rects[player].w = sprite_get_wide_width(28);
    sel_circle_cover_rects[player].h = 28.0f * scale;
    packet = sprite_default_packet;
    packet.image = 0x9D06;
    packet.x = (f32)x - slide;
    packet.y = y;
    packet.z = 1.0f;
    packet.flags = 0x4000005;
    packet.vertex_callback = sel_circle_cover_vertex_callback;
    packet.vertex_callback_param = (f32)player;
    SprToBuf(&packet);
    packet.image = 0x9D07;
    packet.x = (f32)(x + 28) + slide;
    packet.y = y;
    packet.z = 1.0f;
    packet.flags = 0x4000007;
    packet.vertex_callback = sel_circle_cover_vertex_callback;
    packet.vertex_callback_param = (f32)player;
    SprToBuf(&packet);
}

void sel_disp_player_window_covers(s16 player, u8 window) {
    f32 t;

    t = 0.0f;
    if (player != -1) {
        if (fade_is_active() != 0) {
            if (fade_is_fade_in() != 0) {
                t = fade_get_progress();
            } else {
                t = 1.0f - fade_get_progress();
            }
        } else {
            t = 1.0f;
        }
    }
    sel_disp_window_cover(window, t, window * 150 + 23, 340.0f);
    sel_disp_circle_cover(window, t, window * 150 + 15, 335.0f);
}
/* fzgx:end sel_disp_player_window_covers */

/* fzgx:begin sel_disp_player_window_pilots */
void sel_disp_player_window_pilots(void) {
    s16 i;
    s16 a;
    s16 b;
    s16 j;
    FontDrawPacket pkt;
    FontDrawPacket pkt2;
    s32 n; /* views used so far */

    if (race_select.flags & 0x100) {
        for (i = 0; i < 4; i++) {
            s16 id;
            s16 v;
            u8 r;
            id = race_select.players[i].car;
            v = sels_get_stock_car(id);
            r = sels_get_player_order(i);
            if (id != -1) {
                if (id >= 0x36) {
                    v = (game_get_machine_records_ptr() + id - 54)->car;
                }
                sel_find_car_cell(&a, &b, id, 0);
                if (!(sel_car_map[b][a].flags & 0x80000000)) {
                    pkt = sprite_default_packet;
                    pkt.x = (f32)(s32)(r * 0x96 + 0x17);
                    pkt.y = 397.0f;
                    pkt.z = 90.0f;
                    pkt.flags = 9;
                    pkt.image = 0xA000;
                    sprite_set_cell_grid(0, 0, 0x78, 0x78, 6, 7);
                    sprite_set_cell(&pkt, pkt.image, v % 6, v / 6);
                    SprToBuf(&pkt);
                }
            }
        }
    } else {
        n = 0;
        for (j = 0; j < 4; j++) {
            s16 id;
            u8 r;
            id = race_select.players[j].car;
            r = sels_get_player_order(j);
            if (id != -1 && sel_pilot_view_load_states[j].load_state == 4 && id < 0x36) {
                pkt2 = sprite_default_packet;
                pkt2.x = (f32)(s32)(r * 0x96 + 0x5f);
                pkt2.y = 397.0f;
                pkt2.z = 90.0f;
                pkt2.flags = 10;
                if (sel_half_size_views[0] != 0) {
                    pkt2.scale_x *= 2.0f;
                    pkt2.scale_y *= 2.0f;
                }
                render_view_init(&sel_rob_views[n], 0x91, 0x72);
                sel_rob_views[n].fov_y = 30.0f;
                render_view_draw_as_sprite(&sel_rob_views[n], &pkt2, (RenderViewCallback)sel_player_window_pilot_view_callback, &j);
                n++;
            }
        }
    }
}
/* fzgx:end sel_disp_player_window_pilots */

/* fzgx:begin sel_player_window_pilot_view_callback */
s32 sel_player_window_pilot_view_callback(s16 *id) {
    Vec3 pos;
    Vec3 intr;
    s16 col;
    s16 row;
    s16 n;
    u32 flag;
    Vec3 a;
    Vec3 b;
    u32 intr_x;

    pos.x = 0.49 * -mathutil_sin(0xEEE);
    pos.y = 0.86f;
    pos.z = 0.49 * -mathutil_sin(0x4EEE);
    intr.x = -0.06f;
    intr.y = pos.y;
    intr.z = 0.0f;

    if (sel_pilot_view_load_states[*id].load_state == 4) {
        sel_find_car_cell(&col, &row, race_select.players[*id].car, 0);
        n = *id;
        flag = sel_car_map[row][col].flags >> 31;
        /* word copies in sel_pilot_view_callback's order: retail loads x, z, y and stores y first */
        intr_x = ((u32 *)&intr)[0];
        ((u32 *)&b)[1] = ((u32 *)&intr)[1];
        ((u32 *)&b)[0] = intr_x;
        ((u32 *)&b)[2] = ((u32 *)&intr)[2];
        a = pos;
        sels_disp_rob(n, &a, &b, sel_pilots, sel_partner_robs[0], flag);
    }
    return 0;
}
/* fzgx:end sel_player_window_pilot_view_callback */

/* fzgx:begin sel_disp_magcard_data_message */
static inline f32 clampf(f32 v, f32 lo, f32 hi) {
    if (v < lo) {
        return lo;
    }
    lo = hi;
    if (v > lo) {
        return lo;
    }
    return v;
}

void sel_disp_magcard_data_message(s16 x, s16 y) {
    f32 b;
    f32 c;
    f32 a;
    s32 player;
    f32 t;
    f32 k;
    FontDrawPacket sprite;
    f32 r;
    static const GXColor white = {0xFF, 0xFF, 0xFF, 0x00};

    c = b = a = 1.0f;
    player = race_select.port;
    if ((s32)sel_magcard_load_state == 0) {
        return;
    }

    if (fade_is_active() != 0 && fade_is_fade_in() != 0) {
        t = fade_get_progress();
        if (t < 0.25f) {
            k = 4.0f * t;
            b = clampf(k, 0.0f, 1.0f);
            a = 0.0f;
            c = a;
        } else if (t < 0.5f) {
            k = 4.0f * (t - 0.25f);
            a = clampf(k, 0.0f, b);
            c = 0.0f;
        } else if (t < 0.75f) {
            k = 4.0f * (t - 0.5f);
            c = clampf(k, 0.0f, b);
        }
    }

    if (sel_get_screen_step( &race_select, mode_current_submode) == 1) {
        t = (f32)(game_frame_count - race_select.decision_time[(s16)player]) / 15.0f;
        if (t < 0.25f) {
            k = 4.0f * t;
            k = clampf(k, 0.0f, 1.0f);
            c = 1.0f - k;
            a = 1.0f;
            b = 1.0f;
        } else if (t < 0.5f) {
            k = 4.0f * (t - 0.25f);
            b = 1.0f;
            k = clampf(k, 0.0f, 1.0f);
            a = 1.0f - k;
            c = 0.0f;
        } else if (t < 0.75f) {
            k = 4.0f * (t - 0.5f);
            k = clampf(k, 0.0f, 1.0f);
            b = 1.0f - k;
            a = 0.0f;
            c = 0.0f;
        } else {
            b = 0.0f;
            a = 0.0f;
            c = 0.0f;
        }
    }

    if (sel_get_screen_step( &race_select, mode_current_submode) < 2) {
        font_reset();
        sprite = sprite_default_packet;
        t = 1.0f;
        sprite.x = x;
        sprite.y = y;
        sprite.z = 2.0f;
        sprite.flags = 10;
        sprite.image = 2;
        sprite.alpha = b;
        k = 36.0f + 12.0f * (f32)(30.0f * a);
        sprite_draw_nine_slice_tiled(&sprite, 0x12, 0x2d,
                   (s32)(k * t),
                   (s32)(45.0f + 21.0f * (f32)(4.0f * a)));
        font_set_align(1);
        font_enable_flags(0x80000000);
        font_set_z(1.0f);
        font_set_scale(0.6f, 0.6f);
        font_set_alpha(c);
        font_enable_shadow();
        font_set_spacing(0.0f, 9.0f);
        font_set_pos(x, y - 42);
        font_set_color(white);
        font_printf((sel_get_message(0, (s16)main_language)));
    }
}
/* fzgx:end sel_disp_magcard_data_message */

/* fzgx:begin SelMagCardDataDisp */
void SelMagCardDataDisp(void) {
    Config config;
    FontDrawPacket desc;
    FontDrawPacket last;
    s16 id;
    s16 car;
    RaceSelect *state;

    mem_util_set(&config, 0, 0x68);
    state = &race_select;
    config.id = state->port;
    config.a = sel_pilots;
    config.b = sel_partner_robs;
    config.custom_cars = sel_custom_car_models;
    sel_disp_magcard_data_message(320, 200);
    if (race_select.flags & 0x80000000) {
        return;
    }
    desc = sprite_default_packet;
    desc.x = 320.0f;
    desc.y = 205.0f;
    desc.z = 256.0f;
    desc.flags = 10;
    if (sel_half_size_views[0]) {
        desc.scale_x *= 2.0f;
        desc.scale_y *= 2.0f;
    }
    config.cam_pos_x = 0.5f;
    config.cam_pos_y = -4.5f;
    config.cam_pos_z = -17.5f;
    config.cam_intr_x = 0.5f;
    config.cam_intr_y = 0.0f;
    config.cam_intr_z = 0.0f;
    config.link_index = (u8)link_get_own_index();
    render_view_draw_as_sprite(sel_car_views, &desc, (RenderViewCallback)sels_car_view_callback, &config);
    desc = sprite_default_packet;
    desc.x = 442.0f;
    desc.y = 200.0f;
    desc.z = 10.0f;
    desc.flags = 10;
    if (sel_half_size_views[0]) {
        desc.scale_x *= 2.0f;
        desc.scale_y *= 2.0f;
    }
    config.cam_pos_x = 0.0f;
    config.cam_pos_y = 0.5f;
    config.cam_pos_z = -2.9f;
    config.cam_intr_x = 0.0f;
    config.cam_intr_y = 0.5f;
    config.cam_intr_z = 0.0f;
    render_view_init(sel_rob_views, 640, 396);
    sel_rob_views[0].fov_y = 30.0f;
    render_view_draw_as_sprite(sel_rob_views, &desc, (RenderViewCallback)sels_rob_view_callback, &config);
    SelS_DispSpriteBG();
    sels_disp_ac_bg_objects();
    sels_disp_ac_card_icons();
    sels_disp_ac_card_lights();
    sels_disp_message_bar(sel_get_message(1, (s16)main_language));
    sels_disp_ac_button_guide(0x1000000, 0);
    id = state->port;
    car = race_select.players[(s16)id].car;
    sels_disp_bottom_frame_1p(0, 1, 0, 0.0f);
    sels_disp_car_name(213, 366, 6, car, LANGUAGE_ENGLISH, id, 0, 1.0f, 1.0f);
    sels_disp_car_name_translated(213, 355, 0.5f, 0.5f, 1, car, (s16)main_language, id, 0);
    sels_disp_car_weight(id, 0, 1);
    sels_disp_car_ratings(car, id, 0, 373.0f, 354.0f, 68.0f, 1.0f, 1.0f);
    sels_disp_pilot_name(448, 276, 1, car, 0, 0.64f, 0.66f);
    sels_disp_pilot_name_japanese(448, 296, 0.5f, 0.5f, 1, car, (s16)main_language, 0);
    SelS_DispPolygonBG((void *)1);
    {
        Text table[13][6] = {
            {{160.0f, "NAME", "%s"}, {160.0f, "NAME", "%s"}, {160.0f, "NAME", "%s"}, {160.0f, "NAME", "%s"}, {160.0f, "NAME", "%s"}, {160.0f, "NAME", "%s"}},
            {{132.0f, "Issue Date", "%02d/%02d/%02d %02d:%02d"}, {132.0f, "Issue Date", "%02d/%02d/%02d %02d:%02d"}, {132.0f, "Issue Date", "%02d/%02d/%02d %02d:%02d"}, {132.0f, "Issue Date", "%02d/%02d/%02d %02d:%02d"}, {132.0f, "Issue Date", "%02d/%02d/%02d %02d:%02d"}, {160.0f, "\x8D\xEC\x90\xAC\x93\xFA", "%02d/%02d/%02d %02d:%02d"}},
            {{82.0f, "Need Renewal after", "%dPlay"}, {82.0f, "Need Renewal after", "%dPlay"}, {82.0f, "Need Renewal after", "%dPlay"}, {82.0f, "Need Renewal after", "%dPlay"}, {82.0f, "Need Renewal after", "%dPlay"}, {106.0f, "LICENSE\x8DX\x90V\x82\xDC\x82\xC5", "%d\x89\xF1"}},
            {{132.0f, "Played for", "%dTime"}, {132.0f, "Played for", "%dTime"}, {132.0f, "Played for", "%dTime"}, {132.0f, "Played for", "%dTime"}, {132.0f, "Played for", "%dTime"}, {138.0f, "\x83v\x83\x8C\x83" "C\x89\xF1\x90\x94", "%d\x89\xF1"}},
            {{126.0f, "PILOT RANK", "%s"}, {126.0f, "PILOT RANK", "%s"}, {126.0f, "PILOT RANK", "%s"}, {126.0f, "PILOT RANK", "%s"}, {126.0f, "PILOT RANK", "%s"}, {126.0f, "PILOT RANK", "%s"}},
            {{124.0f, "PILOT POINT", "%dpt"}, {124.0f, "PILOT POINT", "%dpt"}, {124.0f, "PILOT POINT", "%dpt"}, {124.0f, "PILOT POINT", "%dpt"}, {124.0f, "PILOT POINT", "%dpt"}, {124.0f, "PILOT POINT", "%dpt"}},
            {{116.0f, "PILOT POINTS", "%dpts"}, {116.0f, "PILOT POINTS", "%dpts"}, {116.0f, "PILOT POINTS", "%dpts"}, {116.0f, "PILOT POINTS", "%dpts"}, {116.0f, "PILOT POINTS", "%dpts"}, {116.0f, "PILOT POINTS", "%dpts"}},
            {{32.0f, "More points to get the parts", "You can get the parts."}, {32.0f, "More points to get the parts", "You can get the parts."}, {32.0f, "More points to get the parts", "You can get the parts."}, {32.0f, "More points to get the parts", "You can get the parts."}, {32.0f, "More points to get the parts", "You can get the parts."}, {128.0f, "\x83p\x81[\x83" "c\x83Q\x83" "b\x83g", "\x83o\x81[\x83" "c\x83Q\x83" "b\x83g\x89\xC2\x94\\\x82\xC5\x82\xB7"}},
            {{32.0f, "More points to get the parts", "%dpt"}, {32.0f, "More points to get the parts", "%dpt"}, {32.0f, "More points to get the parts", "%dpt"}, {32.0f, "More points to get the parts", "%dpt"}, {32.0f, "More points to get the parts", "%dpt"}, {86.0f, "\x83p\x81[\x83" "c\x83Q\x83" "b\x83g\x82\xDC\x82\xC5 \x82\xA0\x82\xC6", "%dpt"}},
            {{32.0f, "More points to get the parts", "%dpts"}, {32.0f, "More points to get the parts", "%dpts"}, {32.0f, "More points to get the parts", "%dpts"}, {32.0f, "More points to get the parts", "%dpts"}, {32.0f, "More points to get the parts", "%dpts"}, {86.0f, "\x83p\x81[\x83" "c\x83Q\x83" "b\x83g\x82\xDC\x82\xC5 \x82\xA0\x82\xC6", "%dpts"}},
            {{0.0f, "Number of Rivals You've Destroyed", "%d"}, {0.0f, "Number of Rivals You've Destroyed", "%d"}, {0.0f, "Number of Rivals You've Destroyed", "%d"}, {0.0f, "Number of Rivals You've Destroyed", "%d"}, {0.0f, "Number of Rivals You've Destroyed", "%d"}, {148.0f, "\x91\x8D\x8C\x82\x94j\x90\x94", "%d\x91\xE4"}},
            {{82.0f, "Need Renewal after", "%dPlays"}, {82.0f, "Need Renewal after", "%dPlays"}, {82.0f, "Need Renewal after", "%dPlays"}, {82.0f, "Need Renewal after", "%dPlays"}, {82.0f, "Need Renewal after", "%dPlays"}, {106.0f, "LICENSE\x8DX\x90V\x82\xDC\x82\xC5", "%d\x89\xF1"}},
            {{132.0f, "Played for", "%dTimes"}, {132.0f, "Played for", "%dTimes"}, {132.0f, "Played for", "%dTimes"}, {132.0f, "Played for", "%dTimes"}, {132.0f, "Played for", "%dTimes"}, {138.0f, "\x83v\x83\x8C\x83" "C\x89\xF1\x90\x94", "%d\x89\xF1"}},
        };
        sel_disp_magcard_data_row(24, 67, &table[0][main_language], "\x82\xB3\x82\xCE\x82\xCC\x82\xDD\x82\xBB\x82\xC9\x82\xA0\x82\xB0");
        sel_disp_magcard_data_row(24, 101, &table[1][main_language], 2, 12, 3, 16, 31);
        sel_disp_magcard_data_row(24, 135, &table[11][main_language], 99);
        sel_disp_magcard_data_row(24, 169, &table[12][main_language], 999);
        sel_disp_magcard_data_row(24, 203, &table[4][main_language], "\x83J\x83\x8C\x81[\x82\xC8\x82\xF1\x82\xCE\x82\xF1R");
        sel_disp_magcard_data_row(24, 237, &table[6][main_language], 99999);
        sel_disp_magcard_data_row(24, 271, &table[9][main_language], 12345);
        sel_disp_magcard_data_row(24, 305, &table[10][main_language], 9999);
    }
    last = sprite_default_packet;
    last.x = 41.0f;
    last.y = 217.0f;
    last.z = 9.0f;
    last.flags = 10;
    last.image = 0x9500;
    sprite_draw_rank_icon(&last, 0);
}
/* fzgx:end SelMagCardDataDisp */

/* fzgx:begin SelCautionDisp */
void SelCautionDisp(void) {
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = 0x9F3A;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 100.0f;
    packet.flags = 15;
    SprToBuf(&packet);
    packet.flags = 0x8000D;
    SprToBuf(&packet);
    packet.flags = 0x100007;
    SprToBuf(&packet);
    packet.flags = 0x180005;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9F41;
    packet.x = 172.0f;
    packet.y = 298.0f;
    packet.z = 80.0f;
    packet.color.r = (255.0f * (1.0f + mathutil_sin((s32)(65536.0f * (game_frame_count % 60) / 60.0f)))) / 2.0f;
    packet.color.g = (255.0f * (1.0f + mathutil_sin((s32)(65536.0f * (game_frame_count % 60) / 60.0f)))) / 2.0f;
    packet.color.b = (255.0f * (1.0f + mathutil_sin((s32)(65536.0f * (game_frame_count % 60) / 60.0f)))) / 2.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9F03;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 60.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.x = 313.0f;
    packet.y = 230.0f;
    packet.z = 50.0f;
    packet.image = 0x9F04;
    SprToBuf(&packet);
}
/* fzgx:end SelCautionDisp */

/* fzgx:begin SelMagCardCheckDisp */

void SelMagCardCheckDisp(void) {
}
/* fzgx:end SelMagCardCheckDisp */

/* fzgx:begin SelMagCardBuyDisp */

void SelMagCardBuyDisp(void) {
}
/* fzgx:end SelMagCardBuyDisp */

/* fzgx:begin SelMagCardSucceedDisp */

void SelMagCardSucceedDisp(void) {
}
/* fzgx:end SelMagCardSucceedDisp */

/* fzgx:begin SelMagNameInputDisp */
void SelMagNameInputDisp(void) {
    sels_disp_time_left();
}
/* fzgx:end SelMagNameInputDisp */

/* fzgx:begin SelChallengerStandbyDisp */
void SelChallengerStandbyDisp(void) {
    sels_disp_time_left();
    sel_disp_challenger_common();
}
/* fzgx:end SelChallengerStandbyDisp */

/* fzgx:begin SelChallengerWaitDisp */
void SelChallengerWaitDisp(void) {
    sels_disp_time_left();
    sel_disp_challenger_common();
}
/* fzgx:end SelChallengerWaitDisp */

/* fzgx:begin sel_disp_challenger_common */
char *sel_captions_waiting_new_challenger[6] = {"Waiting for a new challenger", "", "", "", "", "\x91\xCE\x90\xED\x8E\xD2\x82\xF0\x91\xD2\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B"};
char *sel_captions_waiting_new_challengers[6] = {"Waiting for new challengers", "", "", "", "", "\x91\xCE\x90\xED\x8E\xD2\x82\xF0\x91\xD2\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B"};


void sel_disp_challenger_common(void) {
    FontDrawPacket packet;
    SelChallengerTestEntry entry;
    f32 t;
    u32 frame;
    s32 n;
    s32 i;
    SelChallengerTestEntry *e;

    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_ac_card_icons();
    sels_disp_ac_button_guide(0, 1);
    if (mode_current_submode == SMD_SEL_CHALLENGER_STANDBY) {
        if (race_select.screen_states->opponent_waiting != 0) {
            sels_disp_message_bar((void *)sels_wait_messages[main_language]);
        } else {
            sels_disp_message_bar(sel_get_message(2, main_language));
        }
    } else {
        sels_disp_message_bar(sel_get_message(3, main_language));
    }
    sel_disp_challenger_title();
    font_reset();
    font_set_pos(320.0f, 428.0f);
    font_set_align((u8)(1));
    font_set_scale(0.800000011920929f, 0.800000011920929f);
    font_set_space_scale(0.5f);
    font_enable_flags(0x80000000);
    font_printf("%s", sel_captions_waiting_new_challenger[main_language]);
    sel_disp_challenger_waiting();

    frame = game_mode_frame_count;
    if (frame < 30) {
        t = frame / 30.0f;
        t *= t;
        t *= t;
    } else {
        t = 1.0f;
    }
    packet = sprite_default_packet;
    packet.image = 0x9E19;
    packet.y = 239.0f;
    packet.z = 0.10999999940395355f;
    packet.alpha = 0.30000001192092896f;
    if (game_frame_count % 120 > 60) {
        packet.flags = 9;
        packet.u0 = 0.0f;
        packet.u1 = 0.37662336230278015f;
        packet.scale_x = 0.37662336230278015f;
        packet.x = 46.0f + 640.0f * (1.0f - t);
        SprToBuf(&packet);
        packet.flags = 9;
        packet.u0 = 0.9090909361839294f;
        packet.u1 = 1.0f;
        packet.scale_x = 0.09090909361839294f;
        packet.x = 278.0f + 640.0f * (1.0f - t);
        SprToBuf(&packet);
        packet.flags = 9;
        packet.u0 = 0.41558441519737244f;
        packet.u1 = 0.8116883039474487f;
        packet.scale_x = 0.3961038887500763f;
        packet.x = 334.0f + 640.0f * (1.0f - t);
        SprToBuf(&packet);
        packet.flags = 9;
        packet.u0 = 0.8831169009208679f;
        packet.u1 = 0.9090909361839294f;
        packet.scale_x = 0.025974025949835777f;
        packet.x = 578.0f + 640.0f * (1.0f - t);
        SprToBuf(&packet);
    } else {
        packet.flags = 10;
        packet.u1 = 0.8831169009208679f;
        packet.scale_x = 0.8831169009208679f;
        packet.x = 320.0f + 640.0f * (1.0f - t);
        SprToBuf(&packet);
    }

    packet = sprite_default_packet;
    packet.image = 0x9E24;
    packet.flags = 6;
    packet.z = 0.10500000417232513f;
    packet.scale_y = 0.375f;
    packet.x = 480.0f;
    packet.y = 203.0f;
    SprToBuf(&packet);
    packet.y = 272.0f;
    SprToBuf(&packet);
    packet.rotation_z = 0x8000;
    packet.x = 160.0f;
    packet.y = 206.0f;
    SprToBuf(&packet);
    packet.y = 275.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x9E24;
    packet.flags = 6;
    packet.z = 0.11500000208616257f;
    packet.scale_y = 8.25f;
    packet.x = 480.0f;
    packet.y = 205.0f;
    {
        GXColor color = {0x00, 0x00, 0x00, 0xFF};
        packet.color = color;
    }
    SprToBuf(&packet);
    packet.rotation_z = 0x8000;
    packet.x = 160.0f;
    packet.y = 271.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x9E1B;
    packet.flags = 10;
    packet.z = 0.10500000417232513f;
    packet.alpha = 0.20000000298023224f;
    packet.x = 148.0f;
    packet.y = 147.0f;
    SprToBuf(&packet);
    packet.flags &= ~0x80000;
    packet.flags |= 0x100000;
    packet.x = 148.0f;
    packet.y = 330.0f;
    SprToBuf(&packet);
    packet.flags |= 0x80000;
    packet.flags &= ~0x100000;
    packet.x = 492.0f;
    packet.y = 147.0f;
    SprToBuf(&packet);
    packet.flags |= 0x80000;
    packet.flags |= 0x100000;
    packet.x = 492.0f;
    packet.y = 330.0f;
    SprToBuf(&packet);

    e = &entry;
    for (i = 0; i < 2; i++) {
        n = 4 - i;
        entry.slot = i;
        entry.player = i;
        entry.can_join = 1;
        entry.has_card = 1;
        entry.has_entered = 1;
        entry.has_selected_mode = 1;
        entry.name_terminator = 0;
        entry.unread_word = i * 11234;
        entry.unread_halfword_20 = i * i * 3;
        entry.unread_halfword_22 = n * 2;
        entry.participation_count_0 = n * 4;
        entry.best_rank_0 = 0;
        entry.participation_count_1 = n * 3;
        entry.best_rank_1 = i + 2;
        entry.participation_count_2 = n * 2;
        entry.best_rank_2 = (i + 2) * 2;
        entry.participation_count_3 = n;
        entry.best_rank_3 = (i + 2) * 3;
        entry.participation_count_4 = 0;
        entry.best_rank_4 = (i + 2) * 4;
        entry.participation_count_5 = -n;
        entry.best_rank_5 = (i + 2) * 5;
        sprintf(e->name, "\x83W\x83\x83\x83\x93\x83{\x82\xD3\x82\xB6\x82\xBD");
        sel_disp_challenger_entry((struct SelChallengerEntry *)e);
    }
}
/* fzgx:end sel_disp_challenger_common */

/* fzgx:begin sel_disp_card_all_frame */
void sel_disp_card_all_frame(void) {
    FontDrawPacket packet;
    f32 bottom_mirror_z;
    u32 bottom_mirror_image;
    f32 bottom_mirror_y;
    f32 bottom_mirror_x;
    f32 bottom_z;
    u32 bottom_image;
    f32 bottom_y;
    f32 bottom_x;
    f32 top_mirror_z;
    u32 top_mirror_image;
    f32 top_mirror_y;
    f32 top_mirror_x;
    u32 top_flags;
    u32 top_image;
    f32 top_z;
    f32 top_y;
    f32 top_x;
    f32 bar_y;
    f32 bar_x;
    f32 right_y;
    f32 right_x;
    f32 zero;
    static const GXColor top_color = {0x16, 0x18, 0x46, 0xFF};
    static const GXColor top_mirror_color = {0x16, 0x18, 0x46, 0xFF};
    static const GXColor bottom_color = {0x16, 0x18, 0x46, 0xFF};
    static const GXColor bottom_mirror_color = {0x16, 0x18, 0x46, 0xFF};
    /* frame */
    packet = sprite_default_packet;
    zero = (0.0f);
    packet.image = (0x10000 - 26107);
    packet.x = zero;
    packet.y = zero;
    packet.z = (1e+02f);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    right_x = (3.2e+02f);
    right_y = (0.0f);
    packet.image = (0x10000 - 26107);
    packet.x = right_x;
    packet.y = right_y;
    packet.z = (1.2e+02f);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    bar_x = (0.0f);
    bar_y = (436.0f);
    packet.image = (0x10000 - 26111);
    packet.x = bar_x;
    packet.y = bar_y;
    packet.z = (3e+02f);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    top_x = (3.2e+02f);
    top_y = (44.0f);
    top_z = (4e+02f);
    top_image = (0x10000 - 26085);
    top_flags = (0x100000 + 7);
    packet.image = top_image;
    packet.x = top_x;
    packet.y = top_y;
    packet.z = top_z;
    packet.flags = top_flags;
    packet.color = top_color;
    packet.alpha = (0.5f);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    top_mirror_x = (3.2e+02f);
    top_mirror_y = (44.0f);
    top_mirror_image = (0x10000 - 26085);
    top_mirror_z = (4e+02f);
    packet.image = top_mirror_image;
    packet.x = top_mirror_x;
    packet.y = top_mirror_y;
    packet.z = top_mirror_z;
    packet.flags = 0x180000;
    packet.color = top_mirror_color;
    packet.alpha = (0.5f);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    bottom_x = (3.2e+02f);
    bottom_y = (388.0f);
    bottom_image = (0x10000 - 26085);
    bottom_z = (4e+02f);
    packet.image = bottom_image;
    packet.x = bottom_x;
    packet.y = bottom_y;
    packet.z = bottom_z;
    packet.flags = 7;
    packet.color = bottom_color;
    packet.alpha = (0.5f);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    bottom_mirror_x = (3.2e+02f);
    bottom_mirror_y = (388.0f);
    bottom_mirror_image = (0x10000 - 26085);
    bottom_mirror_z = (4e+02f);
    packet.image = bottom_mirror_image;
    packet.x = bottom_mirror_x;
    packet.y = bottom_mirror_y;
    packet.z = bottom_mirror_z;
    packet.flags = 0x80000;
    packet.color = bottom_mirror_color;
    packet.alpha = (0.5f);
    SprToBuf(&packet);
}
/* fzgx:end sel_disp_card_all_frame */

/* fzgx:begin sel_disp_magcard_data_row */

void sel_disp_magcard_data_row(u32 x, u32 y, const struct SelCardDataRow *row, ...) {
    char text[512];
    FontDrawPacket packet;
#ifdef __MWERKS__
    Sig_parse_format_va_list args;
    u32 label_color;
    static const GXColor color = {0xA0, 0xFF, 0x00, 0xFF};
    s32 width_units = (s32)row->value_width;
    f32 f;
    const char *label = row->label;
    const char *format = row->format;
    __builtin_va_info(&args);
    vsprintf(text, format, &args);
#else
    va_list args;
    u32 label_color;
    static const GXColor color = {0xA0, 0xFF, 0x00, 0xFF};
    s32 width_units = (s32)row->value_width;
    f32 f;
    const char *label = row->label;
    const char *format = row->format;
    va_start(args, row);
    vsprintf(text, format, args);
    va_end(args);
#endif

    font_reset();
    font_set_pos((f32)(s32)(x + 14), (f32)(s32)(y - 4));
    font_enable_flags(0x80000000);
    font_set_scale((0.416666657f), (0.416666657f));
    font_set_color(color);
    font_set_space_scale((0.5f));
    font_set_z((10.0f));
    font_print(label);

    packet = sprite_default_packet;
    f = (f32)(s32)x;
    packet.image = 0x10000 - 25046;
    packet.x = f;
    packet.y = (f32)(s32)y;
    packet.z = (20.0f);
    sprite_draw_nine_slice((void *)&packet, (216.0f), (27.0f), (8.0f), (8.0f));

    packet = sprite_default_packet;
    packet.image = 0x10000 - 25045;
    sprite_set_image_rect(&packet, packet.image, 8, 0, 4, 4);

    packet.x = (f32)(s32)(x + 208);
    packet.y = (f32)(s32)y;
    packet.z = (19.0f);
    packet.scale_x *= (f32)width_units / 4.0f;
    packet.flags = 7;
    SprToBuf(&packet);

    font_reset();
    font_set_align(10);
    font_set_pos((f32)(s32)(x + 207), (f32)(s32)(y + 14));
    font_enable_flags(0x80000000);
    font_set_scale((0.583333313f), (0.583333313f));
    font_set_space_scale((0.5f));
    font_set_z((10.0f));
    font_print_fit_width((176.0f), (FontStateView *)text);
}
/* fzgx:end sel_disp_magcard_data_row */

/* fzgx:begin sel_disp_ac_entry */
char *sel_captions_pilot_rank_points[3][6] = {
    {"PILOT RANK", NULL, NULL, NULL, NULL, "PILOT RANK"},
    {"PILOT POINT", NULL, NULL, NULL, NULL, "PILOT POINT"},
    {"Number of Rivals You've Destroyed", NULL, NULL, NULL, NULL, "\x91\x8D\x8C\x82\x94j\x90\x94"},
};
char *sel_captions_participating_count[6] = {"Participating", NULL, NULL, NULL, NULL, "\x91\x96\x8Ds\x89\xF1\x90\x94"};
char *sel_captions_best_result[6] = {"Best Result ", NULL, NULL, NULL, NULL, "\x8D\xC5\x8D\x82\x8F\x87\x88\xCA"};
char *sel_captions_first_place_count[6] = {"1st Place", NULL, NULL, NULL, NULL, "1\x88\xCA\x82\xCC\x89\xF1\x90\x94"};
char *sel_captions_winning_percent[3][6] = {
    {"Winning %", NULL, NULL, NULL, NULL, "\x8F\x9F\x97\xA6"},
    {"", NULL, NULL, NULL, NULL, ""},
    {"", NULL, NULL, NULL, NULL, ""},
};
char *sel_captions_unit_cars[6] = {"", NULL, NULL, NULL, NULL, "\x91\xE4"};
char *sel_captions_participation_times_unit[6] = {"Time", NULL, NULL, NULL, NULL, "\x89\xF1"};
char *sel_captions_place_unit[6] = {" Place", NULL, NULL, NULL, NULL, "\x88\xCA"};
char *sel_captions_first_place_times_unit[6] = {"Time", NULL, NULL, NULL, NULL, "\x89\xF1"};
char *sel_captions_percent_unit[6] = {"%", NULL, NULL, NULL, NULL, "%"};
char *sel_captions_no_entry[6] = {"NO ENTRY", NULL, NULL, NULL, NULL, "NO ENTRY"};
char *sel_captions_player_no_card[6] = {"%dP NO CARD", NULL, NULL, NULL, NULL, "%dP NO CARD"};
char *sel_captions_player_is_playing[6] = {"No.%d\n\n is playing.\nYou can not join this race.", NULL, NULL, NULL, NULL, "No.%d\n\n\x83v\x83\x8C\x83" "C\x92\x86\x82\xC5\x82\xB7\x81" "B\n\x82\xB1\x82\xCC\x83\x8C\x81[\x83X\x82\xC9\x82\xCD\x8EQ\x89\xC1\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B"};
char *sel_captions_challenger_no_card[6] = {"No.%d\n\nNO CARD", NULL, NULL, NULL, NULL, "No.%d\n\nNO CARD"};
char *sel_captions_player_waiting[6] = {"No.%d\n\nWaiting for challengers.", NULL, NULL, NULL, NULL, "No.%d\n\n\x83G\x83\x93\x83g\x83\x8A\x81[\x8E\xF3\x95t\x92\x86\x82\xC5\x82\xB7\x81" "B"};
char *sel_captions_player_selecting_mode[6] = {"No.%d\n\nSelecting a mode.", NULL, NULL, NULL, NULL, "No.%d\n\n\x83\x82\x81[\x83h\x91I\x91\xF0\x92\x86\x82\xC5\x82\xB7\x81" "B"};
char *sel_captions_player_number[2][6] = {
    {"No.%d\n\n", NULL, NULL, NULL, NULL, "No.%d\n\n"},
    {"No.%d\n\n", NULL, NULL, NULL, NULL, "No.%d\n\n"},
};
char *sel_captions_race_participating[6] = {"Participating", NULL, NULL, NULL, NULL, "\x83\x8C\x81[\x83X\x8EQ\x89\xC1"};

static inline const char *selection_string(char **table) {return table[main_language];}



void sel_disp_ac_entry(struct SelAcEntry *entry) {


    s32 y;
    s32 text_y;
    u32 vb4;
    u32 t;
    f32 unused_float_a;
    f32 half_uv;
    f32 unused_float_b;
    f32 unused_float_c;
    f32 ratio;
    char buf[0x100];
    FontDrawPacket packet;
    GXColor flash_color;
    static const GXColor color0 = {0x00, 0x00, 0x00, 0x00};
    static const GXColor color1 = {0x60, 0x60, 0x60, 0xFF};
    static const GXColor color2 = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor color3 = {0xA0, 0xFF, 0x00, 0xFF};
    static const GXColor color4 = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor color5 = {0xA0, 0xFF, 0x00, 0xFF};
    static const GXColor color6 = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor color7 = {0xA0, 0xFF, 0x00, 0xFF};
    static const GXColor color8 = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor color9 = {0xA0, 0xFF, 0x00, 0xFF};
    static const GXColor color10 = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor color11 = {0xA0, 0xFF, 0x00, 0xFF};
    static const GXColor color12 = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor color13 = {0xA0, 0xFF, 0x00, 0xFF};
    static const GXColor color14 = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor color15 = {0xA0, 0xFF, 0x00, 0xFF};
    static const GXColor color16 = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor color17 = {0xA0, 0xFF, 0x00, 0xFF};
    static const GXColor color18 = {0xFF, 0xFF, 0xFF, 0x00};



    y = entry->slot;

    y = y * 53 + 74;
    packet = sprite_default_packet;
    packet.image = 0x9E2B;
    packet.flags = 5;
    if ((s32)entry->slot == (s32)((u32)link_get_own_index() & 0xFF)) {
        flash_color = color0;
        flash_color.r = (u8)(s32)((120.0) * PPC_FABS(((f64)mathutil_sin((s16)(game_frame_count << 9)))));
        flash_color.g = (u8)(s32)((80.0) * PPC_FABS(((f64)mathutil_sin((s16)(game_frame_count << 9)))));
        packet.color_add = flash_color;
    }
    packet.x = (356.0f);
    packet.y = (f32)y;
    sprite_draw_nine_slice(&packet, (240.0f), (50.0f), (8.0f), (8.0f));
    if ((s32)entry->has_entered == 0) {
        font_reset();
        font_set_align(9);
        font_enable_flags(0x80000000);
        font_set_pos((476.0f), (f32)(y + 25));
        font_set_scale((0.666666687f), (0.666666687f));
        font_set_color(color1);
        font_printf(selection_string(sel_captions_no_entry));
        return;
    }
    if ((s32)entry->has_card == 0) {
        font_reset();
        font_set_align(9);
        font_enable_flags(0x80000000);
        font_set_pos((476.0f), (f32)(y + 25));
        font_set_scale((0.666666687f), (0.666666687f));
        font_printf(sel_captions_player_no_card[main_language], entry->player + 1);
        return;
    }
    font_reset();
    font_set_align(8);
    font_set_spacing((0.0f), (4.0f));
    font_set_scale((0.458333343f), (0.5f));
    font_set_space_scale((0.300000012f));
    font_enable_flags(0x80000000);
    text_y = y + 12;
    packet = sprite_default_packet;
    packet.image = 0x9E14;
    packet.flags = 10;
    half_uv = (0.5f);
    vb4 = entry->player;
    packet.u0 = half_uv * (f32)(s32)((s32)vb4 % 2);
    packet.u1 = half_uv + packet.u0;
    packet.v0 = half_uv * (f32)(s32)((s32)vb4 / 2);
    packet.v1 = half_uv + packet.v0;
    packet.x = (373.0f);
    packet.y = (f32)(y + 12);
    packet.scale_x = (0.400000006f);
    packet.scale_y = (0.280000001f);
    packet.z = (0.0900000036f);
    SprToBuf(&packet);
    font_set_align(8);
    font_set_pos((385.0f), (f32)text_y);
    font_set_color(color2);
    font_print_fit_width((62.0f), (FontStateView *)"\x82\xD9\x82\xE8\x82\xB1\x82\xB5 \x83m\x83\x8A\x82\xB1");
    packet = sprite_default_packet;
    packet.image = 0x9500;
    packet.x = (426.0f);
    packet.y = (f32)text_y;
    packet.z = (0.0799999982f);
    packet.scale_x = (0.800000012f);
    packet.scale_y = (0.800000012f);
    packet.flags = 10;
    sprite_draw_rank_icon(&packet, 0);
    font_set_align(10);
    font_set_pos((50.0f) + packet.x, (f32)text_y);
    font_print_fit_width((120.0f), (FontStateView *)"\x83" "A\x83\x8D\x83}\x83" "e\x83\x89\x83s\x81[\x82`\x8B\x89\x83\x89\x83" "C\x83Z\x83\x93\x83X");
    font_set_align(8);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_pos((367.0f), (f32)(text_y + 14));
        font_set_color(color3);
        font_set_align(8);
        font_printf_fit_width((50.0f), "%s", sel_captions_participating_count[main_language]);
        font_set_pos((474.0f), (f32)(text_y + 14));
        font_set_color(color4);
        font_set_align(10);
        if (main_language == LANGUAGE_JAPANESE || (u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)] < 2) {
            font_printf_fit_width((50.0f), "%d%s", (u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)], sel_captions_participation_times_unit[main_language]);
        } else {
            font_printf_fit_width((50.0f), "%d%ss", (u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)], sel_captions_participation_times_unit[main_language]);
        }
    } else {
        font_set_pos((361.0f), (f32)(text_y + 14));
        font_set_color(color5);
        font_set_align(8);
        font_printf_fit_width((65.0f), "%s", sel_captions_participating_count[main_language]);
        font_set_pos((479.0f), (f32)(text_y + 14));
        font_set_color(color6);
        font_set_align(10);
        if (main_language == LANGUAGE_JAPANESE || (u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)] < 2) {
            font_printf_fit_width((50.0f), "%d%s", (u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)], sel_captions_participation_times_unit[main_language]);
        } else {
            font_printf_fit_width((54.0f), "%d%ss", (u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)], sel_captions_participation_times_unit[main_language]);
        }
    }
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_pos((481.0f), (f32)(text_y + 14));
        font_set_color(color7);
        font_set_align(8);
        font_printf_fit_width((50.0f), "%s", sel_captions_first_place_count[main_language]);
        font_set_pos((588.0f), (f32)(text_y + 14));
        font_set_color(color8);
        font_set_align(10);
        if (main_language == LANGUAGE_JAPANESE || (u32)entry->first_place_counts[ax_get_course_index(sel_ac_course_id)] < 2) {
            font_printf_fit_width((50.0f), "%d%s", (u32)entry->first_place_counts[ax_get_course_index(sel_ac_course_id)], sel_captions_first_place_times_unit[main_language]);
        } else {
            font_printf_fit_width((50.0f), "%d%ss", (u32)entry->first_place_counts[ax_get_course_index(sel_ac_course_id)], sel_captions_first_place_times_unit[main_language]);
        }
    } else {
        font_set_pos((479.0f), (f32)(text_y + 14));
        font_set_color(color9);
        font_set_align(8);
        font_printf_fit_width((50.0f), "%s", sel_captions_first_place_count[main_language]);
        font_set_pos((592.0f), (f32)(text_y + 14));
        font_set_color(color10);
        font_set_align(10);
        if (main_language == LANGUAGE_JAPANESE || (u32)entry->first_place_counts[ax_get_course_index(sel_ac_course_id)] < 2) {
            font_printf_fit_width((50.0f), "%d%s", (u32)entry->first_place_counts[ax_get_course_index(sel_ac_course_id)], sel_captions_first_place_times_unit[main_language]);
        } else {
            font_printf_fit_width((62.0f), "%d%ss", (u32)entry->first_place_counts[ax_get_course_index(sel_ac_course_id)], sel_captions_first_place_times_unit[main_language]);
        }
    }
    if (main_language == LANGUAGE_JAPANESE) {
        if ((u32)entry->best_ranks[ax_get_course_index(sel_ac_course_id)] == 0) {
            sprintf(buf, "---");
        } else {
            sprintf(buf, "%2d", entry->best_ranks[ax_get_course_index(sel_ac_course_id)]);
        }
        font_set_pos((367.0f), (f32)(text_y + 28));
        font_set_color(color11);
        font_set_align(8);
        font_printf_fit_width((50.0f), "%s", sel_captions_best_result[main_language]);
        font_set_pos((474.0f), (f32)(text_y + 28));
        font_set_color(color12);
        font_set_align(10);
        font_printf_fit_width((50.0f), "%s%s%s", buf, ordinal_get_suffix(entry->best_ranks[ax_get_course_index(sel_ac_course_id)]), sel_captions_place_unit[main_language]);
    } else {
        if ((u32)entry->best_ranks[ax_get_course_index(sel_ac_course_id)] == 0) {
            sprintf(buf, "---");
        } else {
            sprintf(buf, "%2d", entry->best_ranks[ax_get_course_index(sel_ac_course_id)]);
        }
        font_set_pos((362.0f), (f32)(text_y + 28));
        font_set_color(color13);
        font_set_align(8);
        font_printf_fit_width((67.0f), "%s", sel_captions_best_result[main_language]);
        font_set_pos((479.0f), (f32)(text_y + 28));
        font_set_color(color14);
        font_set_align(10);
        font_printf_fit_width((54.0f), "%s%s%s", buf, ordinal_get_suffix(entry->best_ranks[ax_get_course_index(sel_ac_course_id)]), sel_captions_place_unit[main_language]);
    }
    if (main_language == LANGUAGE_JAPANESE) {
        if ((u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)] != 0) {
            ratio = (f32)(u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)];
            unused_float_b = (f32)(u32)entry->first_place_counts[ax_get_course_index(sel_ac_course_id)] / ratio;
            half_uv = (100.0f) * unused_float_b;
            half_uv = (0.5f) + half_uv;
            sprintf(buf, "%d", (u32)half_uv);
        } else {
            sprintf(buf, "0");
        }
        font_set_pos((481.0f), (f32)(text_y + 28));
        font_set_color(color15);
        font_set_align(8);
        font_printf_fit_width((50.0f), "%s", sel_captions_winning_percent[0][main_language]);
        font_set_pos((588.0f), (f32)(text_y + 28));
        font_set_color(color16);
        font_set_align(10);
        font_printf_fit_width((50.0f), "%s%s", buf, sel_captions_percent_unit[main_language]);
    } else {
        if ((u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)] != 0) {
            ratio = (f32)(u32)entry->participation_counts[ax_get_course_index(sel_ac_course_id)];
            unused_float_b = (f32)(u32)entry->first_place_counts[ax_get_course_index(sel_ac_course_id)] / ratio;
            half_uv = (100.0f) * unused_float_b;
            half_uv = (0.5f) + half_uv;
            sprintf(buf, "%d", (u32)half_uv);
        } else {
            sprintf(buf, "0");
        }
        font_set_pos((482.0f), (f32)(text_y + 28));
        font_set_color(color17);
        font_set_align(8);
        font_printf_fit_width((61.0f), "%s", sel_captions_winning_percent[0][main_language]);
        font_set_pos((593.0f), (f32)(text_y + 28));
        font_set_color(color18);
        font_set_align(10);
        font_printf_fit_width((50.0f), "%s%s", buf, sel_captions_percent_unit[main_language]);
    }
}
/* fzgx:end sel_disp_ac_entry */

/* fzgx:begin sel_disp_challenger_entry */
/* The cursor locals follow F-Zero AX (disc GFZJ8P Rev C, fzD.sel.rel, 0x90027258), the little-optimized build of
 * this function: the two halves share one column (x), one line (y) and one counter, the column is set once per half
 * and the calls subtract from it, and b is reused for the line the two columns start from. The numbers are GX's. */
void sel_disp_challenger_entry(struct SelChallengerEntry *entry) {
    char buf[256];
    FontDrawPacket sp;
    s32 a;
    s32 b;
    s32 i;
    s32 x;
    s32 y;

    a = entry->slot % 2 == 0 ? 0x4E : 0x142;
    b = entry->slot / 2 == 0 ? 0x45 : 0x10B;

    sp = sprite_default_packet;
    sp.image = 0x9E2B;
    sp.flags = 5;

    if (entry->slot == (link_get_own_index() & 0xFF)) {
        GXColor color = {0, 0, 0, 0};
        color.r = (u8)(s32)((120.0) * PPC_FABS(mathutil_sin((s16)(game_frame_count << 9))));
        color.g = (u8)(s32)((80.0) * PPC_FABS(mathutil_sin((s16)(game_frame_count << 9))));
        sp.color_add = color;
    }

    sp.x = (f32)a;
    sp.y = (f32)b;
    sprite_draw_nine_slice(&sp, 240.0f, 142.0f, 8.0f, 8.0f);

    if (entry->has_selected_mode == 0) {
        font_reset();
        font_set_align((u32)(9));
        font_enable_flags(0x80000000);
        font_set_pos((f32)(a + 0x78), (f32)(b + 0x47));
        font_set_scale((0.583333313f), (0.583333313f));
        font_set_space_scale((0.5f));
        font_printf(sel_captions_player_selecting_mode[main_language], entry->player + 1);
    } else if (entry->has_entered == 0) {
        font_reset();
        font_set_align((u32)(9));
        font_enable_flags(0x80000000);
        font_set_pos((f32)(a + 0x78), (f32)(b + 0x47));
        font_set_scale((0.583333313f), (0.583333313f));
        font_set_space_scale((0.5f));
        if (mode_current_submode == SMD_SEL_CHALLENGER_STANDBY) {
            font_printf(sel_captions_player_waiting[main_language], entry->player + 1);
        } else {
            s32 d;
            s32 n;
            n = link_get_own_index();
            d = entry->player;
            if (d == (n & 0xFF)) {
                s32 c;
                font_printf(sel_captions_player_number[0][main_language], d + 1);
                c = 0x1BA;
                if (entry->slot % 2 == 0) {
                    c = 0xC6;
                }
                sel_own_entry_x = c;
                if (entry->slot / 2 == 0) {
                    sel_own_entry_y = 0x8C;
                } else {
                    sel_own_entry_y = 0x152;
                }
            } else {
                font_printf(sel_captions_player_waiting[main_language], d + 1);
            }
        }
    } else if (entry->has_card == 0) {
        font_reset();
        font_set_align((u32)(9));
        font_enable_flags(0x80000000);
        font_set_pos((f32)(a + 0x78), (f32)(b + 0x47));
        font_set_scale((0.583333313f), (0.583333313f));
        font_set_space_scale((0.5f));
        font_printf(sel_captions_challenger_no_card[main_language], entry->player + 1);
    } else if (entry->can_join == 0) {
        font_reset();
        font_set_align((u32)(9));
        font_enable_flags(0x80000000);
        font_set_pos((f32)(a + 0x78), (f32)(b + 0x47));
        font_set_scale((0.583333313f), (0.583333313f));
        { GXColor playing_text_color = {96, 96, 96, 255};
          font_set_color(playing_text_color); }
        font_set_space_scale((0.5f));
        font_printf(sel_captions_player_is_playing[main_language], entry->player + 1);
    } else {
        font_reset();
        font_set_align((u32)(8));
        font_set_spacing((0.0f), (4.0f));
        font_set_scale((0.458333343f), (0.5f));
        font_enable_flags(0x80000000);

        y = b + 0xF;
        { GXColor number_label_color = {160, 255, 0, 255};
          font_set_color(number_label_color); }
        font_set_pos((f32)(a + 0xA), (f32)y);
        font_printf("No.%d ", entry->player + 1);
        { GXColor entry_text_color = {255, 255, 255, 0};
          font_set_color(entry_text_color); }
        font_printf("%s\n", (char *)entry + 0x43);
        y += (14.0f);
        { GXColor points_label_color = {160, 255, 0, 255};
          font_set_color(points_label_color); }
        font_set_align((u32)(8));
        font_set_pos((f32)(a + 0xA), (f32)y);
        font_printf("%s",sel_captions_pilot_rank_points[0][main_language]);
        { GXColor points_value_color = {255, 255, 255, 0};
          font_set_color(points_value_color); }
        font_set_align((u32)(10));
        font_set_pos((f32)(a + 0xE6), (f32)y);
        font_printf("");
        font_set_pos((f32)(a + 0xEA), (f32)y);
        font_set_align((u32)(10));

        sp = sprite_default_packet;
        sp.image = 0x9500;
        sp.x = (f32)(a + 0x71);
        sp.y = (f32)y;
        sp.z = (0.0f);
        sp.flags = 10;
        sp.scale_x = (0.699999988f);
        sp.scale_y = (0.699999988f);
        font_print_fit_width((110.0f), (FontStateView *)"\x82\xC6\x82\xC4\x82\xE0\x82\xA0\x82\xF1\x82\xE7\x82\xC1\x82\xAB\x81[\x83\x89\x83" "C\x83Z\x83\x93\x83X");
        sprite_draw_rank_icon(&sp, 0);

        y += 28.0f;
        b = y;
        font_set_scale((0.5f), (0.5f));

        y = b;
        x = a + 10;
        for (i = 0; i < 6; i++) {
            font_set_pos(x, y);
            font_set_space_scale((0.5f));
            font_set_align((u32)(8));
            { GXColor course_name_color = {160, 255, 0, 255};
              font_set_color(course_name_color); }
            font_printf_fit_width((80.0f), "%s", sel_ac_course_names[i][main_language]);
            { GXColor overridden_course_color = {255, 255, 255, 0};
              font_set_color(overridden_course_color); }
            { GXColor participating_text_color = {160, 255, 0, 255};
              font_set_color(participating_text_color); }
            font_set_space_scale((1.0f));
            y += 14.0f;
        }
        font_set_align((u32)(8));
        if (main_language == LANGUAGE_JAPANESE) {
            y = b - 14.0f;
            x = a + 0x66;
            font_set_pos(x - 6, y);
            font_printf_fit_width((70.0f), "%s",sel_captions_race_participating[main_language]);
            y += 14.0f;
            for (i = 0; i < 6; i++) {
                font_set_pos(x, y);
                sprintf(buf,"%3d", entry->participation_counts[i]);
                if (main_language == LANGUAGE_JAPANESE || entry->participation_counts[i] < 2) {
                    font_set_align((u32)(8));
                    { GXColor overridden_single_color = {160, 255, 0, 255};
                      font_set_color(overridden_single_color); }
                    { GXColor single_value_color = {255, 255, 255, 0};
                      font_set_color(single_value_color); }
                    font_printf_fit_width((36.0f), "%s", buf);
                    { GXColor single_unit_color = {160, 255, 0, 255};
                      font_set_color(single_unit_color); }
                    font_printf_fit_width((28.0f), "%s",sel_captions_participation_times_unit[main_language]);
                } else {
                    font_set_align((u32)(8));
                    { GXColor overridden_plural_color = {160, 255, 0, 255};
                      font_set_color(overridden_plural_color); }
                    { GXColor plural_value_color = {255, 255, 255, 0};
                      font_set_color(plural_value_color); }
                    font_printf_fit_width((36.0f), "%s", buf);
                    { GXColor plural_unit_color = {160, 255, 0, 255};
                      font_set_color(plural_unit_color); }
                    font_printf_fit_width((28.0f), "%ss",sel_captions_participation_times_unit[main_language]);
                }
                y += 14.0f;
            }
            y = b - 14.0f;
            x = a + 0xBC;
            font_set_pos(x - 6, y);
            font_printf_fit_width((59.0f), "%s",sel_captions_best_result[main_language]);
            y += 14.0f;
            for (i = 0; i < 6; i++) {
                font_set_pos(x, y);
                if (entry->best_ranks[i] == 0) {
                    sprintf(buf,"---", entry->best_ranks[i]);
                } else {
                    sprintf(buf,"%2d", entry->best_ranks[i]);
                }
                font_set_align((u32)(8));
                { GXColor overridden_rank_color = {160, 255, 0, 255};
                  font_set_color(overridden_rank_color); }
                { GXColor rank_value_color = {255, 255, 255, 0};
                  font_set_color(rank_value_color); }
                font_printf_fit_width((24.0f), "%s%s", buf, ordinal_get_suffix(entry->best_ranks[i]));
                { GXColor place_unit_color = {160, 255, 0, 255};
                  font_set_color(place_unit_color); }
                font_printf_fit_width((28.0f), "%s",sel_captions_place_unit[main_language]);
                y += 14.0f;
            }
        } else {
            y = b - 14.0f;
            x = a + 0x66;
            font_set_pos(x - 6, y);
            font_printf_fit_width((70.0f), "%s",sel_captions_race_participating[main_language]);
            y += 14.0f;
            for (i = 0; i < 6; i++) {
                font_set_pos(x - 8, y);
                sprintf(buf,"%3d", entry->participation_counts[i]);
                if (main_language == LANGUAGE_JAPANESE || entry->participation_counts[i] < 2) {
                    font_set_align((u32)(8));
                    { GXColor overridden_other_lang_color = {160, 255, 0, 255};
                      font_set_color(overridden_other_lang_color); }
                    { GXColor other_lang_value_color = {255, 255, 255, 0};
                      font_set_color(other_lang_value_color); }
                    font_printf_fit_width((36.0f), "%s", buf);
                    { GXColor other_lang_unit_color = {160, 255, 0, 255};
                      font_set_color(other_lang_unit_color); }
                    font_printf_fit_width((39.0f), "%s",sel_captions_participation_times_unit[main_language]);
                } else {
                    font_set_align((u32)(8));
                    { GXColor overridden_other_lang_plural_color = {160, 255, 0, 255};
                      font_set_color(overridden_other_lang_plural_color); }
                    { GXColor other_lang_plural_value_color = {255, 255, 255, 0};
                      font_set_color(other_lang_plural_value_color); }
                    font_printf_fit_width((36.0f), "%s", buf);
                    { GXColor other_lang_plural_unit_color = {160, 255, 0, 255};
                      font_set_color(other_lang_plural_unit_color); }
                    font_printf_fit_width((39.0f), "%ss",sel_captions_participation_times_unit[main_language]);
                }
                y += 14.0f;
            }
            y = b - 14.0f;
            x = a + 0xBC;
            font_set_pos(x - 14, y);
            font_set_space_scale((0.5f));
            font_printf_fit_width((66.0f), "%s",sel_captions_best_result[main_language]);
            font_set_space_scale((1.0f));
            y += 14.0f;
            for (i = 0; i < 6; i++) {
                font_set_pos(x - 14, y);
                if (entry->best_ranks[i] == 0) {
                    sprintf(buf,"---", entry->best_ranks[i]);
                } else {
                    sprintf(buf,"%2d", entry->best_ranks[i]);
                }
                font_set_align((u32)(8));
                { GXColor overridden_other_lang_rank_color = {160, 255, 0, 255};
                  font_set_color(overridden_other_lang_rank_color); }
                { GXColor other_lang_rank_value_color = {255, 255, 255, 0};
                  font_set_color(other_lang_rank_value_color); }
                font_printf_fit_width((24.0f), "%s%s", buf, ordinal_get_suffix(entry->best_ranks[i]));
                { GXColor s8 = {160, 255, 0, 255};
                  font_set_color(s8); }
                font_printf_fit_width((28.0f), "%s",sel_captions_place_unit[main_language]);
                y += 14.0f;
            }
        }
    }
}
/* fzgx:end sel_disp_challenger_entry */

/* fzgx:begin sel_disp_challenger_title */
void sel_disp_challenger_title(void) {
    FontDrawPacket loc;

    loc = sprite_default_packet;
    loc.image = 0x10000 - 26089;
    loc.x = (167.0f);
    loc.y = (38.0f);
    loc.z = (9e+01f);
    loc.flags = 10;
    SprToBuf(&loc);
}
/* fzgx:end sel_disp_challenger_title */

/* fzgx:begin SelCardAllDisp */
void SelCardAllDisp(void) {
    
    s32 old_page;
    s32 index;
    f32 progress;
    s32 timer;

    old_page = sel_card_all_page;
    index = sel_get_card_all_page(0, 0, 1);
    sel_card_all_page = index;
    if (old_page != index) {
        timer = 10;
        sel_card_all_prev_page = old_page;
        sel_card_all_slide_timer = timer;
    }
    timer = sel_card_all_slide_timer - 1;
    sel_card_all_slide_timer = MAX(timer, 0);
    SelS_DispPolygonBG((void *)1);
    sels_disp_time_left();
    sel_disp_card_all_heading(sel_magcard_texts[0][main_language]);
    sel_disp_card_all_frame();
    sel_disp_card_all_dialog(sel_card_all_page, sel_card_all_slide_timer, 0, 1.0f);
    if (sel_card_all_page >= 12 && sel_card_all_page <= 18) {
        progress = 0.5f + 0.5f * (f32)sel_card_all_slide_timer / 10.0f;
        sel_disp_card_all_dialog(sel_card_all_prev_page, 0, 0, progress);
    } else {
        sel_disp_card_all_dialog(sel_card_all_prev_page, sel_card_all_slide_timer, 1, 1.0f);
    }
    sel_disp_card_all_magcard_choice(sel_card_all_page, sel_card_all_prev_page, sel_card_all_slide_timer);
    sel_disp_card_all_message_box(sel_card_all_page, sel_card_all_slide_timer, 0);
    sel_disp_card_all_memcard_status();
}
/* fzgx:end SelCardAllDisp */

/* fzgx:begin sel_get_card_all_page */
int sel_get_card_all_page(int state, int use_second_page, int is_available) {
    int result;

    if (is_available == 0) {
        return 7;
    }

    switch (state) {
    case 0:
        result = 1;
        break;
    case 1:
        result = 100;
        break;
    case 2:
        result = 3;
        break;
    case 4:
        result = 5;
        break;
    case 5:
        result = 2;
        break;
    case 6:
        result = 6;
        break;
    case 8:
        result = 16;
        break;
    case 9:
        if (use_second_page) {
            result = 109;
        } else {
            result = 108;
        }
        break;
    case 10:
        if (use_second_page) {
            result = 9;
        } else {
            result = 8;
        }
        break;
    case 11:
        if (use_second_page) {
            result = 111;
        } else {
            result = 110;
        }
        break;
    case 12:
        if (use_second_page) {
            result = 11;
        } else {
            result = 10;
        }
        break;
    case 13:
        result = 12;
        break;
    case 14:
        result = 13;
        break;
    case 15:
        result = 101;
        break;
    case 18:
        result = 15;
        break;
    case 19:
        result = 17;
        break;
    case 20:
        result = 18;
        break;
    default:
        result = 999;
        break;
    }
    return result;
}
/* fzgx:end sel_get_card_all_page */

/* fzgx:begin sel_disp_card_all_heading */
/* Unknown retail object: .rodata 0x111C..0x11B0, initializers of a function the link stripped. No surviving reader. */
static const u32 sel_unread_card_all_words[37] = {0x00000000, 0x606060FF, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0xA0FF00FF, 0xFFFFFF00, 0xA0FF00FF, 0x43A20000, 0x43EC8000, 0x439B8000, 0x43990000, 0x439C0000, 0x43CE0000, 0x43D10000, 0x43988000, 0x43C58000, 0x43C90000};
void sel_disp_card_all_heading(const char *text) {
    font_reset();
    font_set_pos(320.0f, 27.0f);
    font_enable_flags(0x80000000);
    font_set_align(1);
    font_set_scale(SEL_PAL(0.6666667f, 0.8333333f), SEL_PAL(0.6666667f, 0.75f));
    font_set_space_scale(0.5f);
    font_printf(text);
}
/* fzgx:end sel_disp_card_all_heading */

/* fzgx:begin sel_fill_card_all_dialog */
s32 sel_fill_card_all_dialog(s32 page, SelectDialog *dialog) {
    mem_util_set(dialog, 0, sizeof(*dialog));
    if (((u32)(page - 0x64) <= 1) || ((u32)(page - 1) <= 2) || ((u32)(page - 5) <= 1) || (page == 7)) {
        switch (page) {
        case 1:
        case 0x64:
        case 0x65:
            dialog->title = sel_magcard_texts[1][main_language];
            dialog->panels[0].title = (FontStateView *)sel_magcard_texts[2][main_language];
            dialog->panels[1].title = (FontStateView *)sel_magcard_texts[3][main_language];
            dialog->panels[0].message = "";
            dialog->panels[1].message = "";
            dialog->panels[0].icon = 6;
            dialog->panels[1].icon = 7;
            if (page == 1) {
                dialog->side = 1;
            } else if (page == 0x64) {
                dialog->panels[0].choice_state = 1;
                dialog->panels[1].choice_state = 2;
            } else if (page == 0x65) {
                dialog->side = 2;
                dialog->panels[0].choice_state = 2;
                dialog->panels[1].choice_state = 1;
            }
            break;
        case 2:
            dialog->panels[0].message = sel_magcard_texts[4][main_language];
            dialog->panels[0].icon = 10;
            break;
        case 3:
            dialog->title = sel_magcard_texts[5][main_language];
            dialog->panels[0].message = sel_magcard_texts[6][main_language];
            dialog->panels[0].icon = 10;
            break;
        case 5:
            dialog->title = sel_magcard_texts[5][main_language];
            dialog->panels[0].message = sel_magcard_texts[7][main_language];
            dialog->panels[0].icon = 10;
            break;
        case 6:
            dialog->title = sel_magcard_texts[5][main_language];
            dialog->panels[0].message = sel_magcard_texts[8][main_language];
            dialog->panels[0].icon = 10;
            break;
        case 7:
            dialog->side = 1;
            dialog->title = sel_magcard_texts[9][main_language];
            dialog->panels[1].title = (FontStateView *)sel_magcard_texts[10][main_language];
            dialog->panels[1].message = "";
            dialog->panels[1].icon = 7;
            break;
        }
        return 1;
    }
    return 0;
}
/* fzgx:end sel_fill_card_all_dialog */

/* fzgx:begin sel_disp_card_all_dialog */

void sel_disp_card_all_dialog(s32 page, u32 slide_timer, s32 is_sliding_out, f32 alpha) {
 s32 x_offset;
 f32 x;
 f32 h, w;
 FontDrawPacket pkt;
 SelectDialog storage;
 SelectDialog *dialog = &storage;
 if (!sel_fill_card_all_dialog(page, dialog)) return;
 if ((s32)is_sliding_out != 0) {
   if (dialog->side == 2) {
     x_offset=(s32)(640.0f*(f32)(s32)(10-slide_timer)/10.0f);
   } else return;
 } else if (dialog->side==1) {
   x_offset=(s32)(-640.0f*(f32)(s32)slide_timer/10.0f);
 } else x_offset=0;
 x=320.0f+(f32)x_offset;
 pkt = sprite_default_packet;
 pkt.image=0x9F26;
 pkt.x=x; pkt.y=67.0f; pkt.z=80.0f;
 pkt.alpha*=alpha; pkt.flags=6;
 w = 500.0f; h = 275.0f;
 sprite_draw_nine_slice_tiled(&pkt,30,30,(s32)w,(s32)h);
 pkt = sprite_default_packet;
 pkt.image=18;
 pkt.x=x; pkt.y=67.0f; pkt.z=90.0f;
 pkt.scale_x*=494.0f/(f32)(u32)bitmap_get_image_width(18);
 pkt.scale_y*=269.0f/(f32)bitmap_get_image_height(pkt.image);
 pkt.alpha=0.5f*alpha;
 pkt.color.r=40; pkt.color.g=80; pkt.color.b=80;
 pkt.flags=6;
 SprToBuf(&pkt);
 if (dialog->title) {
 font_reset(); font_set_pos(x,90.0f);
 font_set_align(1); font_enable_flags(0x80000000);
 font_set_space_scale(0.5f);
 font_set_scale(0.8333333134651184f,0.8333333134651184f);
 font_set_spacing(-1.0f,0.0f);
 font_set_alpha(alpha);
 {
 GXColor title_color = { 0x00, 0xFF, 0xFF, 0x00 };
 font_set_color(title_color);
 }
 font_set_vertex_callback(sprite_outline_callback);
 font_set_vertex_callback_param(1.0f); font_print(dialog->title);
 }
 dialog->panels[0].x=x_offset; dialog->panels[0].y=121; dialog->panels[0].height=104; dialog->panels[0].icon_y=176;
 dialog->panels[1].x=x_offset; dialog->panels[1].y=232; dialog->panels[1].height=80; dialog->panels[1].icon_y=286;
 if ((s32)is_sliding_out) { dialog->panels[0].slide_timer=0; dialog->panels[1].slide_timer=0; }
 else { dialog->panels[0].slide_timer=slide_timer; dialog->panels[1].slide_timer=slide_timer; }
 if (dialog->panels[0].message && dialog->panels[1].message) {
 if (dialog->panels[0].choice_state==1) {
 f32 c, t, k, d, s;
 c=CLAMP_LOW_FIRST((f32)dialog->panels[0].slide_timer/10.0f, 0.0f, 1.0f);
 dialog->panels[0].y=(s32)(121.0f+32.0f*(1.0f-c));
 dialog->panels[0].icon_y=(s32)(176.0f+32.0f*(1.0f-c));
 }
 if (dialog->panels[1].choice_state==1) {
 f32 c, t, k, d, s;
 c=CLAMP_LOW_FIRST((f32)dialog->panels[1].slide_timer/10.0f, 0.0f, 1.0f);
 dialog->panels[1].y=(s32)(232.0f-67.0f*(1.0f-c));
 dialog->panels[1].icon_y=(s32)(286.0f-67.0f*(1.0f-c));
 }
 sel_disp_card_all_dialog_panel( &dialog->panels[0],alpha); sel_disp_card_all_dialog_panel( &dialog->panels[1],alpha);
 } else if (dialog->panels[0].message) {
 dialog->panels[0].y=175; sel_disp_card_all_dialog_panel( &dialog->panels[0],alpha);
 } else if (dialog->panels[1].message) {
 dialog->panels[1].y=160; dialog->panels[1].icon_y=214; sel_disp_card_all_dialog_panel( &dialog->panels[1],alpha);
 }
}
/* fzgx:end sel_disp_card_all_dialog */

/* fzgx:begin sel_disp_card_all_dialog_panel */
void sel_disp_card_all_dialog_panel(const SelDialogPanel *dialog, f32 alpha) {
    f32 z;
    f32 fade;
    f32 a;
    f32 w;
    FontDrawPacket param;

    z = 60.0f;
    fade = 1.0f;
    if (dialog->choice_state == 1) {
        z = 50.0f;
    }
    if (dialog->choice_state == 2) {
        fade = CLAMP_LOW_FIRST((f32)dialog->slide_timer / 10.0f, 0.0f, 1.0f);
    }
    if (dialog->title != NULL) {
        param = sprite_default_packet;
        param.image = 0x9F0F;
        param.x = 320.0f + (f32)dialog->x;
        param.y = (f32)dialog->y;
        param.z = 5.0f + z;
        param.flags = 6;
        if (dialog->choice_state == 1) {
            param.color_add.r = 0x80;
            param.color_add.g = 0x80;
            param.color_add.b = 0x80;
        }
        w = (f32)dialog->height;
        param.alpha = a = fade * alpha;
        sprite_draw_nine_slice_margins(&param, 424.0f, w, 8.0f, 8.0f, 31.0f, 8.0f);
        font_reset();
        font_set_pos(320.0f + (f32)dialog->x, (f32)(dialog->y + 6));
        font_set_align(1);
        font_set_scale(0.7083333f, 0.7083333f);
        {
            GXColor color = { 0xFF, 0xF2, 0x00, 0x00 };
            font_set_color(color);
        }
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        font_set_alpha(a);
        font_set_z(z - 5.0f);
        font_print_fit_width(394.0f, dialog->title);
        sel_disp_card_all_panel_icon(dialog->icon, dialog->x + 0xB8, dialog->icon_y, z, a);
        font_reset();
        font_set_pos((f32)(dialog->x + 0xF5), (f32)(dialog->y + 0x30));
        font_set_align(8);
        font_set_scale(0.5416667f, 0.5416667f);
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        font_set_alpha(a);
        font_set_z(z - 5.0f);
        font_print(dialog->message);
    } else {
        param = sprite_default_packet;
        a = fade * alpha;
        param.image = 12;
        param.x = 320.0f + (f32)dialog->x;
        param.y = (f32)dialog->y;
        param.z = 5.0f + z;
        param.flags = 6;
        param.alpha = a;
        sprite_draw_nine_slice(&param, 424.0f, 80.0f, 8.0f, 8.0f);
        sel_disp_card_all_panel_icon(dialog->icon, dialog->x + 0xB8, dialog->y + 0x26, z, a);
        font_reset();
        font_set_pos((f32)(dialog->x + 0xF5), (f32)(dialog->y + 0x26));
        font_set_align(8);
        font_set_scale(0.5416667f, 0.5416667f);
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        font_set_alpha(a);
        font_set_z(z - 5.0f);
        font_print(dialog->message);
    }
}
/* fzgx:end sel_disp_card_all_dialog_panel */

/* fzgx:begin sel_disp_card_all_magcard_choice */
void sel_disp_card_all_magcard_choice(s32 a, s32 b, s32 c) {
    s32 x_offset = 0;
    s32 wheel_angle = 0;
    f32 box_alpha = 1.0f;
    u32 choice_flags = 0;

    if (((u32)(a - 8) <= 3) || ((u32)(a - 0x6c) <= 2) || a == 0x6f) {
        if (((u32)(b - 8) <= 3) || ((u32)(b - 0x6c) <= 2) || b == 0x6f) {
            if (a >= 100) {
                wheel_angle = (s32)(8192.0f * mathutil_sin((s32)(65536.0f * (f32)(c % 20) / 20.0f)));
            } else {
                wheel_angle = (s32)(-8192.0f * mathutil_sin((s32)(65536.0f * (f32)(c % 20) / 20.0f)));
            }
        } else {
            x_offset = (s32)(-640.0f * (f32)c / 10.0f);
        }
    } else if (((u32)(b - 8) <= 3) || ((u32)(b - 0x6c) <= 2) || b == 0x6f) {
        a = b;
        choice_flags = 0x20000000;
        box_alpha = 0.5f + (0.5f * (f32)c) / 10.0f;
    } else {
        return;
    }

    sel_disp_ac_steering_wheel(x_offset, wheel_angle);
    switch (a) {
    case 8:    choice_flags |= 0xd0000000; break;
    case 9:    choice_flags |= (0x80000000 | 0x40000000); break;
    case 10:   choice_flags |= 0x48000000; break;
    case 11:   choice_flags |= 0x40000000; break;
    case 0x6c: choice_flags |= 0x90000000; break;
    case 0x6d: choice_flags |= 0x80000000; break;
    case 0x6e: choice_flags |= 0x08000000; break;
    case 0x6f: break;
    }
    sel_disp_card_all_magcard_choice_boxes(x_offset, choice_flags, box_alpha);
}
/* fzgx:end sel_disp_card_all_magcard_choice */

/* fzgx:begin sel_disp_card_all_magcard_choice_boxes */
static inline u32 sel_choice_side_image(s32 base, s32 side) {
    return side == 0 ? base + 1 : base;
}

void sel_disp_card_all_magcard_choice_boxes(u32 x_offset, u32 choice_flags, f32 alpha) {
    f32 textureWidthFloat;
    f32 box_height;
    s32 side;
    f32 textTextureWidth_f;
    f32 width;
    f32 textPadding;
    s32 tex;
    FontDrawPacket packet;
    FontDrawPacket base;
    f32 xs[2] = {165.0f, 475.0f};
    char text[16];
    box_height = 240.0f;
    textureWidthFloat = 220.0f;
    for (side = 0; side < 2; side++) {
        base = sprite_default_packet;
        base.alpha = alpha;
        base.x = (f32)(s32)x_offset + xs[side];
        packet = base;
        packet.image = 0x9f26;
        packet.y = 86.0f;
        packet.z = 80.0f;
        packet.flags = 6;
        sprite_draw_nine_slice_tiled(&packet, 30, 30, (s32)textureWidthFloat, (s32)box_height);
        packet = base;
        packet.image = 18;
        packet.y = 92.0f;
        packet.z = 90.0f;
        packet.scale_x *= 214.0f / (f32)bitmap_get_image_width(18);
        packet.scale_y *= 230.0f / (f32)bitmap_get_image_height(packet.image);
        packet.alpha *= 0.5f;
        if ((((s32)choice_flags & (1 << 30)) != 0 && side == 1) || (((s32)choice_flags & (1 << 30)) == 0 && side == 0)) {
            if (((s32)choice_flags & (1 << 29)) != 0) {
                packet.color.r = 80;
                packet.color.g = 160;
                packet.color.b = 160;
            } else {
                packet.color.r = 40.0f + (f32)(40.0f * mathutil_sin((s32)((65536.0f * (f32)(game_frame_count % 60)) / 60.0f)));
                packet.color.g = 80.0f + (f32)(80.0f * mathutil_sin((s32)((65536.0f * (f32)(game_frame_count % 60)) / 60.0f)));
                packet.color.b = 80.0f + (f32)(80.0f * mathutil_sin((s32)((65536.0f * (f32)(game_frame_count % 60)) / 60.0f)));
            }
        } else {
            packet.color.r = 0;
            packet.color.g = 0;
            packet.color.b = 0;
        }
        packet.flags = 6;
        SprToBuf(&packet);
        packet = base;
        packet.image = sel_choice_side_image(0x9f1b, side);
        packet.y = 110.0f;
        packet.z = 67.0f;
        packet.flags = 6;
        SprToBuf(&packet);
        {
        s32 language_offset_y[6] = {5, 0, 0, 0, 0, 0};
        packet = base;
        if (((s32)choice_flags & (1 << 31)) != 0) {
            tex = (side == 0) ? 0x9f21 : 0x9f22;
        } else {
            tex = (side == 0) ? 0x9f12 : 0x9f13;
        }
        packet.image = tex;
        packet.y = 188.0f + (f32)language_offset_y[main_language];
        packet.z = 67.0f;
        packet.flags = 10;
        SprToBuf(&packet);
        packet = base;
        packet.image = 0x9F19;
        packet.y = 260.0f;
        packet.z = 70.0f;
        packet.flags = 10;
        SprToBuf(&packet);
        if (side == 0) {
            packet = base;
            packet.image = 0x9f07;
            packet.y = 260.0f;
            packet.z = 68.0f;
            packet.flags = 10;
            SprToBuf(&packet);
        }
        if (side == 1 && (((s32)choice_flags & (1 << 28)) != 0 || ((s32)choice_flags & (1 << 27)) != 0)) {
            sprintf(text, "%d", 0);
            font_reset();
            font_set_type(39);
            font_set_spacing(-10.0f, 0.0f);
            width = font_get_max_width(text);
            textTextureWidth_f = (f32)(u16)bitmap_get_image_width(0x9f09);
            textPadding = 6.0f;
            font_set_pos(base.x - (width = (textTextureWidth_f + (width + textPadding)) / 2.0f), 248.0f);
            font_set_alpha(base.alpha);
            font_print(text);
            packet = base;
            packet.x += width;
            packet.image = 0x9f09;
            packet.y = 248.0f;
            packet.z = 68.0f;
            packet.alpha = alpha;
            packet.flags |= 7;
            SprToBuf(&packet);
            font_reset();
            font_enable_flags(0x80000000);
            font_set_pos(base.x, 274.0f);
            font_set_align(1);
            font_set_scale(0.5416666865348816f, 0.5416666865348816f);
            font_set_space_scale(0.5f);
            font_set_alpha(alpha);
            font_set_vertex_callback(sprite_outline_callback);
            font_set_vertex_callback_param(1.0f);
            if (((s32)choice_flags & (1 << 28)) != 0) {
                font_printf_fit_width(180.0f, sel_magcard_texts[11][main_language], 0);
            } else {
                font_printf_fit_width(180.0f, sel_magcard_texts[12][main_language], 0);
            }
        }
        }
    }
}
/* fzgx:end sel_disp_card_all_magcard_choice_boxes */

/* fzgx:begin sel_disp_card_all_message_box */
void sel_disp_card_all_message_box(s32 page, s32 slide_timer, s32 unused_value) {
    char *value;
    s32 index;
    s32 inRange;

    if (page - 12 < 0) {
        index = 0;
    } else {
        index = MIN(6, page - 12);
    }

    switch (index) {
    case 0:
        value = sel_magcard_texts[13][main_language];
        break;
    case 1:
        value = sel_magcard_texts[14][main_language];
        break;
    case 2:
        value = "";
        break;
    case 3:
        value = sel_magcard_texts[15][main_language];
        break;
    case 4:
        value = sel_magcard_texts[16][main_language];
        break;
    case 5:
        value = sel_magcard_texts[17][main_language];
        break;
    case 6:
        value = sel_magcard_texts[18][main_language];
        break;
    }

    inRange = page - 12 > 6 ? 0 : !(page - 12 < 0);
    if (inRange) {
        /* Depth of this message box. The text is drawn 0.0005 in front of its
         * frame, as sprite_draw_text_in_frame and sprite_draw_text_in_window (font.c) do with their z parameter. */
        f32 z = 0.005f;

        font_reset();
        font_enable_flags(0x80000000);
        font_set_pos((3.2e+02f), (204.0f));
        font_set_z(z - 0.0005);
        font_set_scale((0.625f), (0.625f));
        font_set_align((u32)(9));
        font_set_space_scale((0.5f));
        font_print_fit_width((466.0f), (FontStateView *)value);
        sprite_draw_frame(0, (3.2e+02f), (204.0f),
            (5e+02f), (37.5f) + font_get_height((const char *)(value)),
            z);
    }
}
/* fzgx:end sel_disp_card_all_message_box */

/* fzgx:begin sel_disp_card_all_panel_icon */
#define K(o) ((o)==0x44 ? 1.0f : (o)==0x48 ? 0.5f : (o)==0x58 ? 320.0f : (o)==0x78 ? 65536.0f : (o)==0x110 ? 0.7f : (o)==0x254 ? 2.0f : (o)==0x30C ? 12.0f : (o)==0x390 ? 120.0f : (o)==0x3A0 ? 34.0f : (o)==0x65C ? 32.0f : (o)==0x814 ? 89.0f : (o)==0x1268 ? -28.0f : (o)==0x126C ? 390.0f : (o)==0x1270 ? -2.0f : -18.0f)

#define DRAW() SprToBuf(&packet)

#define COPY() (packet = base)

#define GRID() sprite_set_cell_grid(0, 0, 48, 48, 5, 1)

#define CELL(col,row) sprite_set_cell(&packet, packet.image, col, row)

#define ICON(col) COPY(); packet.image = 0x9F14; GRID(); CELL(col,0); packet.flags = 10; DRAW()

#define BLINK(col) if (game_frame_count % 60 > 30) { COPY(); packet.image = 0x9F15; sprite_set_cell_grid(0,0,18,16,2,1); CELL(col,0); packet.x += K(0x1274); packet.y += K(0x254); packet.z += K(0x1270); DRAW(); }

#define PULSE() COPY(); packet.image = 0x9F02; packet.alpha *= K(0x48) + (f32)((f32)(K(0x48) * (K(0x44) + mathutil_sin((s32)(K(0x78) * (f32)(game_frame_count % 120) / K(0x390))))) / 2.0f); packet.flags = 10; DRAW()

#define SMALL() packet.scale_x *= K(0x110); packet.scale_y *= K(0x110); packet.image = 0x9F07; packet.z += K(0x1270); DRAW()

void sel_disp_card_all_panel_icon(s32 icon, s32 x, s32 y, s32 z, f32 alpha) {
    FontDrawPacket packet;
    FontDrawPacket base;

    base = sprite_default_packet;
    base.x = (f32)x;
    base.y = (f32)y;
    base.z = (f32)z;
    base.alpha = alpha;
    switch (icon) {
    case 1: case 3: case 4: case 6:
        COPY();
        packet.image = 0x9F18;
        packet.x += K(0x1268);
        packet.flags = 10;
        DRAW();
        PULSE();
        COPY();
        packet.image = 0x9F14;
        GRID();
        if (icon == 1) { CELL(0,0); }
        else if (icon == 3) { CELL(0,2); }
        else if (icon == 4 || icon == 6) { CELL(0,0); }
        packet.flags = 10;
        packet.x += K(0x3A0);
        DRAW();
        if (icon == 6) {
            struct SelLanguageOffsets offsets = { {-10, 0, 0, 0, 0, 0} };
            COPY();
            packet.image = 0x9F08;
            packet.x += K(0x814);
            packet.x += (f32)offsets.a[main_language];
            packet.flags = 9;
            DRAW();
            font_reset();
            font_enable_flags(0x80000000);
            font_set_space_scale(K(0x48));
            font_set_alpha(alpha);
            font_set_z(packet.z);
            font_set_vertex_callback(sprite_outline_callback);
            font_set_vertex_callback_param(K(0x44));
            if (main_language == LANGUAGE_JAPANESE) {
                font_set_pos(K(0x58) + (f32)(x - 179), K(0x65C) + packet.y);
            } else {
                font_set_pos(K(0x58) + (f32)(x - 179), K(0x65C) + packet.y - K(0x30C));
            }
            font_set_align((u32)(1));
            font_set_scale(K(0x48), K(0x48));
            font_print_fit_width(K(0x126C), (FontStateView *)sel_memcard_texts[28][main_language]);
        }
        break;
    case 2: case 5: case 7:
        COPY();
        packet.image = 0x9F18;
        packet.x += K(0x1268);
        packet.flags = 10;
        DRAW();
        SMALL();
        PULSE();
        COPY();
        packet.image = 0x9F14;
        GRID();
        if (icon == 2) { CELL(0,0); }
        else if (icon == 5 || icon == 7) { CELL(2,0); }
        packet.flags = 10;
        packet.x += K(0x3A0);
        DRAW();
        if (icon == 7) {
            struct SelLanguageOffsets offsets = { {-10, 0, 0, 0, 0, 0} };
            COPY();
            packet.image = 0x9F00;
            packet.x += K(0x814);
            packet.x += (f32)offsets.a[main_language];
            packet.flags = 9;
            DRAW();
        }
        break;
    case 8: { ICON(0); BLINK(1); break; }
    case 9: { ICON(1); BLINK(1); break; }
    case 10: { ICON(0); BLINK(0); break; }
    case 11: { ICON(1); BLINK(0); break; }
    case 12: { ICON(0); break; }
    case 13: { ICON(0); break; }
    case 14: { ICON(2); break; }
    case 15: { ICON(0); break; }
    case 16: { ICON(4); break; }
    case 17:
        COPY(); packet.image = 0x9F18; packet.flags = 10; DRAW();
        SMALL();
        break;
    case 18:
        COPY(); packet.image = 0x9F1A; packet.flags = 10; DRAW();
        packet.scale_x *= K(0x110);
        packet.scale_y *= K(0x110);
        packet.image = 0x9F07;
        packet.z = (f32)(z - 2);
        DRAW();
        break;
    case 19: { ICON(3); break; }
    }
}

/* Unknown retail object: no function of this TU reads it */
char sel_default_record_text[] = "\x82\xC6\x82\xAB\x82\xA6\x82\xBE\x82\xB1\x82\xA4\x82\xB6\x82\xBE  99:59:999";
#undef K
#undef DRAW
#undef COPY
#undef GRID
#undef CELL
#undef ICON
#undef BLINK
#undef PULSE
#undef SMALL
/* fzgx:end sel_disp_card_all_panel_icon */

/* fzgx:begin sel_disp_card_all_memcard_status */
void sel_disp_card_all_memcard_status(void) {
    FontDrawPacket packet;
    s32 result;
    s32 fadeOut;
    s32 i;
    s32 side;
    u8 count;
    f32 alpha;
    f32 x;
    f32 width;
    u32 flags;

    packet = sprite_default_packet;
    packet.image = 0x9F39;
    packet.x = 320.0f;
    packet.y = 344.0f;
    packet.z = 50.0f;
    packet.flags = 6;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9F16;
    packet.x = 150.0f;
    packet.y = 407.0f;
    packet.z = 30.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9F1A;
    packet.x = 500.0f;
    packet.y = 407.0f;
    packet.z = 30.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    count = bitmap_get_image_width(packet.image);
    width = (s32)(u16)bitmap_get_image_width(packet.image) / (s32)count;
    fadeOut = count - 10;
    side = 0;
    do {
        for (i = 0; i < count; i++) {
            alpha = i < 10 ? (f32)i / 10.0f : i > fadeOut ? 1.0f - (f32)(i - fadeOut) / 10.0f : 1.0f;
            packet = sprite_default_packet;
            packet.image = 0x9F06;
            sprite_set_image_rect(&packet, packet.image, (s16)(width * (f32)((game_frame_count + i) % count)), 0, (s16)width, (s16)bitmap_get_image_height(packet.image));
            if (side == 0) {
                x = 20.0f + width * (f32)(count - i);
            } else {
                x = 544.0f + (f32)i * width;
            }
            packet.x = x;
            packet.y = 379.0f;
            packet.z = 20.0f;
            flags = side == 0 ? 0x80000 : 0;
            packet.flags |= flags;
            packet.alpha = alpha;
            SprToBuf(&packet);
        }
        side++;
    } while (side < 2);
    font_reset();
    font_set_pos(317.0f, 407.0f);
    font_set_align(9);
    font_enable_flags(0x80000000U);
    font_set_space_scale(0.5f);
    font_set_scale(0.583333313f, 0.583333313f);
    if (memcard_enabled != 0) {
        font_set_z(1.0f);
        if (memcard_is_card_inserted(1) == 0) {
            sel_card_all_data_ready = 0;
            if (sels_is_time_over() != 0) {
                font_printf(sel_memcard_texts[7][main_language]);
                return;
            }
            font_set_pos(320.0f, 427.0f);
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_scale(0.458333343f, 0.458333343f);
            } else {
                font_set_scale(0.541666687f, 0.541666687f);
            }
            font_printf(sel_memcard_texts[17][main_language]);
            packet = sprite_default_packet;
            packet.image = 0x9F23;
            packet.x = 320.0f;
            packet.y = 374.0f;
            packet.z = 40.0f;
            packet.flags = 6;
            SprToBuf(&packet);
            return;
        }
        if ((sels_is_time_over() != 0) && (&sel_is_game_data_load_started == NULL)) {
            font_printf(sel_memcard_texts[7][main_language]);
            return;
        }
        if (CARDProbeEx(1, NULL, NULL) == -2) {
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_pos(329.0f, 407.0f);
            }
            font_printf(sel_memcard_texts[6][main_language]);
            return;
        }
        if ((memcard_get_busy_slots() != 0) || (memcard_is_card_available(1) == 0)) {
            font_printf(sel_memcard_texts[0][main_language]);
            return;
        }
        if ((memcard_has_succeeded() != 0) || (sel_is_game_data_loaded() != 0)) {
            sel_card_all_data_ready = 1;
            font_set_spacing(-2.0f, 0.899999976f);
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_pos(317.0f, 417.0f);
            }
            font_printf(sel_memcard_texts[15][main_language]);
            return;
        }
        result = memcard_get_result();
        memcard_forget_game_card();
        switch (result) {
        case -4:
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_pos(329.0f, 407.0f);
                font_set_scale(0.5f, 0.5f);
            } else {
                font_set_scale(0.5f, 0.5f);
            }
            font_printf(sel_memcard_texts[2][main_language]);
            return;
        case -5:
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_pos(328.0f, 407.0f);
                font_set_scale(0.458333343f, 0.458333343f);
            } else {
                font_set_scale(0.583333313f, 0.583333313f);
            }
            font_printf(sel_memcard_texts[5][main_language]);
            return;
        case -6:
        case -124:
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_pos(335.0f, 407.0f);
                font_set_scale(0.5f, 0.5f);
            } else {
                font_set_scale(0.541666687f, 0.541666687f);
            }
            font_printf(sel_memcard_texts[3][main_language]);
            return;
        case -13:
            font_set_scale(0.5f, 0.5f);
            font_printf(sel_memcard_texts[4][main_language]);
            return;
        default:
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_scale(0.583333313f, 0.583333313f);
            } else {
                font_set_scale(0.666666687f, 0.666666687f);
            }
            font_printf(sel_memcard_texts[1][main_language]);
            return;
        }
    } else {
        font_set_scale(0.541666687f, 0.541666687f);
        font_printf(sel_memcard_texts[19][main_language]);
    }
}
/* fzgx:end sel_disp_card_all_memcard_status */

/* fzgx:begin sel_disp_challenger_waiting */
void sel_disp_challenger_waiting(void) {
    FontDrawPacket packet;
    s32 x;
    s32 i;
    s32 t;

    if (!sel_is_challenger_standby_done()) {
        sel_challenger_waiting_shown[0] = 1;
        packet = sprite_default_packet;
        packet.image = 0x9e1a;
        packet.flags = 9;
        packet.y = 240.0f;
        packet.z = 0.08f;
        for (i = 0, x = 140; i < 60; i++, x += 6) {
            packet.x = x;
            packet.scale_x = 1.0f;
            t = (s32)(game_mode_frame_count % 320) - i;
            if (t > 0 && t < 20) {
                packet.scale_y = mathutil_sqrt(20.0f / (t + 1));
                packet.alpha = t / 20.0f;
            } else if (t > 220 && t < 240) {
                packet.scale_y = mathutil_sqrt(20.0f / (241 - t));
                packet.alpha = (240 - t) / 20.0f;
            } else if (t >= 20 && t <= 220) {
                packet.scale_y = 1.0f;
                packet.alpha = 1.0f;
            } else if (t <= 0 || t >= 240) {
                packet.alpha = 0.0f;
            }
            packet.u0 = i / 60.0f;
            packet.u1 = (i + 1) / 60.0f;
            packet.scale_x *= 0.016666667f;
            SprToBuf(&packet);
        }
    }
}
/* fzgx:end sel_disp_challenger_waiting */

/* fzgx:begin sel_get_message */
char *sel_get_message(s16 row, s16 column) {
    return sel_messages[row][column];
}
/* fzgx:end sel_get_message */

/* fzgx:begin sel_disp_car_cardt */
void sel_disp_car_cardt(s32 value) {
    /* Unused in retail too: its initializer is in the pool (0x1298) before the image table. */
    static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    u32 images[41] = {
        0x2100, 0x2B00, 0xF00, 0x1500, 0xE00, 0x2C00, 0x600, 0xC00, 0x1100, 0x1700, 0x1B00, 0x2700, 0xA00, 0x400,
        0x700, 0x2600, 0x1000, 0x1400, 0x2300, 0x1600, 0x1F00, 0x2900, 0x1C00, 0x2A00, 0x1300, 0x2D00, 0x1A00, 0x1900,
        0x800, 0x500, 0xB00, 0xD00, 0x2400, 0x1D00, 0x1800, 0x2800, 0x2500, 0x1E00, 0x1200, 0x2200, 0x2000,
    };
    static const GXColor cyan = {0x00, 0xFF, 0xFF, 0x00};
    FontDrawPacket packet;
    MachineRecord *table;

    packet = sprite_default_packet;
    if ((u16)(value - 0x2d) <= 2 || (s16)value == 0x30) {
        table = sels_get_machine_records();
        if (table[(s16)value - 0x29].flags & 0x40000000) {
            packet.image = 0x900;
        } else {
            packet.image = images[table[(s16)value - 0x29].car];
        }
    } else if ((s16)value >= 0x29) {
        packet.image = 0x900;
    } else {
        packet.image = images[(s16)value];
    }
    packet.x = 76.0f;
    packet.y = 91.0f;
    packet.z = 50.0f;
    packet.color = cyan;
    packet.flags = 0x4000000;
    packet.vertex_callback = sel_noise_vertex_callback;
    packet.vertex_callback_param = 1.0f;
    SprToBuf(&packet);
}
/* fzgx:end sel_disp_car_cardt */

/* fzgx:begin sel_disp_opponent_wait_message */
void sel_disp_opponent_wait_message(void) {
    char *value;

    if (main_language == LANGUAGE_JAPANESE) {
        value = sel_opponent_wait_texts[0];
    } else {
        value = sel_opponent_wait_texts[1];
    }

    font_reset();
    font_enable_flags(-2147483648);
    sprite_draw_text_in_frame(0, value,
        (3.2e+02f),
        (2.4e+02f),
        (0.1f),
        (16.0f),
        (1.0f));
}
/* fzgx:end sel_disp_opponent_wait_message */

/* fzgx:begin SelStartYourEngineDisp */
void SelStartYourEngineDisp(void) {
    char text[0x100];
    FontDrawPacket packet;
    u32 lang = main_language == LANGUAGE_JAPANESE ? LANGUAGE_ENGLISH : main_language;
    s16 cup_rows[11] = {0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x21, 0x22};
    s16 classRows[8] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x12, 0x13, 0x14};
    s16 cup;
    s16 sub;
    s32 class_id;
    s32 cls;

    if (game_mode_frame_count <= 1) {
        sel_engine_text_offset[0] = 200.0f;
    }
    sel_engine_text_offset[0] += 0.02f * -sel_engine_text_offset[0];
    sels_find_cup_course(race_select.course, &cup, &sub);
    class_id = race_select.class_id;
    cup = cup < 0 ? 0 : (u32)cup > 10 ? 10 : cup;
    if (class_id < 0) {
        cls = 0;
    } else {
        cls = 7;
        if ((u32)class_id <= 7) {
            cls = class_id;
        }
    }
    if (screen_is_wide()) {
        sprite_save_wide_anchor();
        sprite_clear_wide_anchor();
    }
    packet = sprite_default_packet;
    packet.image = 0x8B01;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 500.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    if (screen_is_wide()) {
        sprite_restore_wide_anchor();
    }
    sprintf(text, "[ %s ]", sel_menu_names[cup_rows[cup]][lang]);
    font_reset();
    font_set_type(8);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_spacing(2.0f, 0.0f);
    font_set_scale(1.0833334f, 1.0833334f);
    font_set_pos(320.0f + sel_engine_text_offset[0], 122.0f);
    font_enable_uppercase();
    font_set_align(9);
    font_set_alpha(1.0f - sel_engine_text_offset[0] / 200.0f);
    font_print(text);
    {
        u32 images[11] = {0xA102, 0xA102, 0xA103, 0xA104, 0xA105, 0xA106, 0xA106, 0xA106, 0xA106, 0xA102, 0xA102};
        packet = sprite_default_packet;
    packet.image = images[cup];
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 50.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    packet.image = 0xA109;
    packet.z = 60.0f;
    sprite_draw_nine_slice(&packet, 116.0f, 92.0f, 32.0f, 28.0f);
    sels_disp_cup_glow(cup, 320, 240, 45, 1.0f);
    }
    sprintf(text, SEL_PAL("[ %s CLASS ]", "[ %s ]"), sel_menu_names[classRows[cls]][lang]);
    font_reset();
    font_set_type(8);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_spacing(2.0f, 0.0f);
    font_set_scale(0.8333333f, 0.8333333f);
    font_set_pos(320.0f - sel_engine_text_offset[0], 354.0f);
    font_enable_uppercase();
    font_set_align(9);
    font_set_alpha(1.0f - sel_engine_text_offset[0] / 200.0f);
    font_print(text);
}
/* fzgx:end SelStartYourEngineDisp */

/* fzgx:begin SelRecordDisp */
void SelRecordDisp(void) {
    RaceSelect *globals;

    sels_disp_course_background(sel_record_course_id, 1, 0);
    globals = &race_select;
    sel_disp_record_navigation(!globals->screen_states->show_password);

    if (globals->screen_states->show_password) {
        sprite_set_wide_anchor(0x140);
        result_draw_title(4, sel_record_course_id);
        sel_disp_record_password();
        sprite_clear_wide_anchor();
    } else {
        result_draw_list(6, &sel_record_course_id);
        record_draw();
    }
}
/* fzgx:end SelRecordDisp */

/* fzgx:begin sel_disp_record_navigation */
void sel_disp_record_navigation(s32 show) {
#if VERSION != VERSION_JPN
    char buf[256];
#endif
    s16 cup;
    s16 index_in_cup;
    f32 time;
    f32 t;
    f32 pulse;

    sels_find_cup_course(sel_record_course_id, &cup, &index_in_cup);
    sels_disp_cup_icons(cup, 0x44, 0x39);

    if (show != 0) {
#if VERSION == VERSION_JPN
        char *names[2] = {"\x83}\x83V\x83\x93\x81@\x81@", "\x83p\x83" "C\x83\x8D\x83" "b\x83g"};
        char buf[256] = "                   ";
#endif
        time = (f32)game_mode_frame_count;
        if (time > 45.0f) {
#if VERSION == VERSION_JPN
            sprintf(buf, "\x83\xB2 \x83N\x83\x8A\x83" "A \x83\xB4 \x83\\\x81[\x83g \x83\xA4 %s", result_show_pilots ? names[0] : names[1]);
#else
            sprintf(buf, sel_messages[33][(s16)main_language],
                    result_show_pilots ? sel_messages[31][(s16)main_language] : sel_messages[32][(s16)main_language]);
#endif
        }
        if (time > 40.0f) {
            font_reset();
            font_enable_flags(0x80000000);
            font_set_space_scale(0.5f);
            /* min(1, (time - 40) / 5): the argument is written twice, as a MIN macro does */
            t = MIN(1.0f, (time - 40.0f) / 5.0f);
            sprite_draw_text_in_frame(0, (void *)((char *)buf), 466.0f, 453.0f, 0.00999999978f, 20.0f, (9.0f + 7.0f * t) / 24.0f);
        }
    }

    if (sel_has_record_course_in_dir(-1) != 0) {
        u32 start = result_ranking_left_time;

        if (game_frame_count - start < 10) {
            pulse = mathutil_sin((s32)(65536.0f * (f32)((s32)(game_frame_count - start) % 20) / 20.0f));
        } else {
            pulse = 0.0f;
        }
        sel_disp_side_arrow(38, 232, pulse, 1);
    }

    if (sel_has_record_course_in_dir(1) != 0) {
        u32 start = result_ranking_right_time;

        if (game_frame_count - start < 10) {
            pulse = mathutil_sin((s32)(65536.0f * (f32)((s32)(game_frame_count - start) % 20) / 20.0f));
        } else {
            pulse = 0.0f;
        }
        sel_disp_side_arrow(38, 232, pulse, 0);
    }
}
/* fzgx:end sel_disp_record_navigation */

/* fzgx:begin sel_has_record_course_in_dir */
s32 sel_has_record_course_in_dir(s32 direction) {
    s16 cup;
    s16 current;
    s16 result;

    cup = 0;
    current = 0;
    result = -1;

    sels_find_cup_course(sel_record_course_id, (void *)(s16 *)(&cup), (void *)(s16 *)(&current));

    if (direction != 0) {
        current += direction;

        while (current >= 0 && current <= 5) {
            result = sels_get_cup_course(cup, current);
            if (cup == 5 &&
                ((current == 5 && game_progress_is_course_owned(0) == 0) ||
                 (current != 5 && game_progress_is_course_owned((u8)(current + 1)) == 0))) {
                result = -1;
            }

            if (result != -1) {
                break;
            }

            current += direction;
        }

        if (result != -1) {
            if (sel_record_course_id != result) {
                return 1;
            }
        }
    }
    return 0;
}
/* fzgx:end sel_has_record_course_in_dir */

/* fzgx:begin sel_disp_record_password */
void sel_disp_record_password(void) {
    TimeRecord *object;
    u64 pair;
    u8 a;
    u8 b;
    u8 c;

    object = ranking_get_top_record(sel_record_course_id);
    pair = password_make_player_id();
    if (object == 0) {
        sel_disp_record_password_panel(object);
    } else {
        if (object->car >= 0x29) {
            a = parts_get_index_in_kind(object->body, 0);
            b = parts_get_index_in_kind(object->cockpit, 1);
            c = parts_get_index_in_kind(object->booster, 2);
        } else {
            a = b = c = 0;
        }
        password_set_data((((object->time & 0xfff)) + ((((object->time >> 12) & 0xff) * 1000) + (((object->time >> 20) & 0xff) * 60000))),
                    object->car, a, b, c, object->balance,
                    sel_record_course_id, memcard_game_data.name, pair, 0);
        password_encode();
        sel_disp_record_password_panel(object);
    }
}
/* fzgx:end sel_disp_record_password */

/* fzgx:begin sel_disp_record_password_panel */
static inline void sel_disp_record_car_name(f32 x, f32 y, s16 id, TimeRecord *obj) {
    sels_disp_car_name_by_parts(x, y, 10, id, 0.9f, 0.9f, (s16)(*((u32 *)&main_language)), obj->body, obj->cockpit, obj->booster, (0.1f));
}

/* gauge needle offset: maps 0..100 onto -15..+15 */

static inline f32 gauge_offset(s32 v) { return (f32)(((v - 50) * 15) / 50); }

void sel_disp_record_password_panel(TimeRecord *record) {
    u32 car;
    s32 balance;
    u32 time_ms;
    u32 packed_time;
    u32 unused_local_a;
    u32 unused_local_b;
    f32 unused_local_c;
    f32 unused_local_d;
    f32 footer_scale;
    void * footer_text;
    u8 time_class;
    u32 unused_local_e;
    f32 text_width;
    void * no_data_text;
    void * bad_data_text;
    void * over_time_text;
    f32 max_width;
    f32 unused_local_f;
    u8 * unused_local_g;
    f32 unused_local_h;
    f32 unused_local_i;
    f32 unused_local_j;
    u32 unused_local_k;
    u32 unused_local_l;
    f32 unused_local_m;
    u32 unused_local_n;
    f64 unused_local_o;
    f32 unused_local_p;
    s32 car_cell;
    s32 unused_local_q;
    f32 unused_local_r;
    u32 unused_local_s;
    f32 unused_local_t;
    s32 unused_local_u;
    u32 unused_local_v;
    s32 unused_local_w;
    u32 unused_local_x;
    f32 unused_local_y;
    u32 unused_local_z;
    u32 unused_local_aa;
    u32 unused_local_ab;
    f32 unused_local_ac;
    FontDrawPacket packet;
    s16 loc_A;
    s16 index_in_cup;
    static const GXColor title_rgba = {0x00, 0xFF, 0x00, 0x00};
    static const GXColor footer_rgba = {0xFF, 0x80, 0x00, 0x00};
    static const GXColor name_rgba = {0xFF, 0xFF, 0xFF, 0x00};
    static const GXColor password_rgba = {0xFF, 0xFF, 0xFF, 0x00};
    /* frame */
    f32 pulse_alpha;
    u8 * unused_local_ad;
    f32 unused_local_ae;
    u8 * unused_local_af;
    int unused_local_ag;
    int unused_local_ah;
    int unused_local_ai;
    int unused_local_aj;
    u32 unused_local_ak;
    int unused_local_al;
    u32 unused_local_am;
    /* Slide-in offset. pilotpoint's pilotpoint_draw_password draws this same panel and moves
     * it by dx (needle: (346.0f + ...) - dx, emblem: 166.0f - dx). Here the
     * panel stays in place. */
    f32 dx = 0.0f;
    /* Panel origin; the machine data row is placed relative to it, as in F-Zero AX. */
    f32 x0 = 38.0f;
    f32 y0 = 214.0f;
    
    
    if (record == 0) {
    balance = 0;
    time_ms = 0;
    car = 0;
    } else {
    packed_time = record->time;
    car = record->car;
    balance = record->balance;
    time_ms = (packed_time & 0xFFF) + ((((packed_time >> 12) & 0xFF) * 1000) + (((packed_time >> 20) & 0xFF) * 60000));
    }
    pulse_alpha = (0.15f) * mathutil_sin((s16)(game_frame_count * 1092));
    packet = sprite_default_packet;
    packet.image = (0x10000 - 28411);
    packet.x = (38.0f);
    packet.y = (222.0f);
    packet.z = (0.101f);
    packet.flags = 5;
    SprToBuf(&packet);
    font_reset();
    font_set_color(title_rgba);
    font_set_align(9);
    font_set_pos((3.2e+02f), (236.0f));
    font_set_scale((0.6666667f), (0.75f));
    font_enable_flags(0x80000000);
    font_printf((const char *)((u8 *)("Your Record PASSWORD")));
    font_set_pos((216.0f), (316.0f));
    font_set_scale((0.5f), (0.41666666f));
    font_printf((const char *)((u8 *)("MACHINE DATA")));
    font_set_pos((4.6e+02f), (316.0f));
    font_printf((const char *)((u8 *)("BEST TOTAL TIME")));
    font_reset();
    font_set_color(footer_rgba);
    font_set_align(9);
    font_set_pos((3.2e+02f), (426.0f));
    font_enable_flags(0x80000000);
    footer_scale = (0.5f);
    font_set_scale(footer_scale, footer_scale);
#if VERSION == VERSION_JPN
    if (main_language == LANGUAGE_JAPANESE) font_printf("\x82\xB1\x82\xEA\x82\xCD\x83" "C\x83\x93\x83^\x81[\x83l\x83" "b\x83g\x83\x89\x83\x93\x83L\x83\x93\x83O\x97p\x83p\x83X\x83\x8F\x81[\x83h\x82\xC5\x82\xB7");
    else font_printf("Enter your password at the F-ZERO official website\n(/bcffff00/http://f-zero.jp/bcff8000/) to join the Internet Ranking! ");
#else
    footer_text = sel_messages[27][(s16)main_language];
    font_printf((const char *)footer_text);
#endif
    sprite_draw_frame( NULL, (3.2e+02f), (426.0f), (504.0f), (32.0f), (0.101f));
    font_reset();
    font_enable_shadow();
    font_set_color(name_rgba);
    font_set_align(9);
    font_enable_flags(0x80000000);
    font_set_z((0.09f));
    font_set_scale((0.625f), (0.7083333f));
    font_set_pos((3.2e+02f), (148.0f));
    font_printf("NAME: %s", memcard_game_data.name);
    sprite_draw_frame( NULL, (3.2e+02f), (148.0f), (504.0f), (4e+01f), (0.101f));
    font_set_scale((0.625f), (0.7083333f));
    font_set_pos((3.2e+02f), (192.0f));
    font_printf((const char *)((u8 *)("ID: %s")), ((u8 *)(password_get_player_id_string())));
    sprite_draw_frame( NULL, (3.2e+02f), (192.0f), (504.0f), (4e+01f), (0.101f));
    font_reset();
    font_enable_shadow();
    font_set_color(password_rgba);
    font_set_align(9);
    font_enable_flags(0x80000000);
    font_set_z((0.09f));
    font_set_pos((3.1e+02f), (278.0f));
    font_set_scale((1.25f), (1.0833334f));
    sels_find_cup_course(sel_record_course_id, (void *)&loc_A, (void *)&index_in_cup);
    time_class = 0;
    switch (loc_A) {
    case 3:
        switch (index_in_cup) {
        case 2: case 3: case 4: time_class = 1; break;
        }
        break;
    case 4:
        switch (index_in_cup) {
        case 0: case 3: time_class = 1; break;
        }
        break;
    case 5:
        switch (index_in_cup) {
        case 3: time_class = 1; break;
        case 4: time_class = 2; break;
        }
        break;
    }
#if VERSION != VERSION_JPN
    font_set_space_scale((0.5f));
#endif
    if (record == 0) {
#if VERSION == VERSION_JPN
        font_printf("\x83" "f\x81[\x83^\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81" "B");
#else
        no_data_text = sel_messages[28][(s16)main_language];
        font_print_fit_width((5.2e+02f), (FontStateView *)no_data_text);
#endif
        return;
    }
    if ((time_class == 0 && time_ms < 20000U) ||
        (time_class == 1 && time_ms < 80000U) ||
        (time_class == 2 && time_ms < 140000U)) {
#if VERSION == VERSION_JPN
        font_printf("\x95s\x90\xB3\x82\xC8\x83" "f\x81[\x83^\x82\xC5\x82\xB7\x81" "B");
#else
        bad_data_text = sel_messages[29][(s16)main_language];
        font_print_fit_width((5.2e+02f), (FontStateView *)bad_data_text);
#endif
        return;
    }
    if ((time_class == 0 && time_ms > 282143U) ||
        (time_class == 1 && time_ms > 342143U) ||
        (time_class == 2 && time_ms > 402143U)) {
#if VERSION == VERSION_JPN
        font_printf("\x8BK\x92\xE8\x83^\x83" "C\x83\x80\x82\xC9\x92" "B\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B");
#else
        over_time_text = sel_messages[30][(s16)main_language];
        font_print_fit_width((5.2e+02f), (FontStateView *)over_time_text);
#endif
        return;
    }
    {
    text_width = font_get_width((const char *)password_get_string());
    max_width = (5e+02f);
    if (text_width > max_width) {
        font_set_scale(((3e+01f) * (max_width / text_width)) / (24.0f), (1.0833334f));
    }
    font_printf("%s", password_get_string());
    packet = sprite_default_packet;
    pulse_alpha = (0.3f) + pulse_alpha;
    packet.image = 0x9104;
    packet.x = (3.1e+02f);
    packet.y = (2.8e+02f);
    packet.z = (0.099f);
    packet.flags = 11;
    packet.color.r = 0;
    packet.color.g = 255;
    packet.color.b = 255;
    packet.alpha = pulse_alpha;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9104;
    packet.x = (3.1e+02f);
    packet.y = (2.8e+02f);
    packet.z = (0.099f);
    packet.flags = 0x80009;
    packet.color.r = 0;
    packet.color.g = 255;
    packet.color.b = 255;
    packet.alpha = pulse_alpha;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9102;
    packet.x = 298.0f + x0;
    packet.y = 130.0f + y0;
    packet.flags = 10;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9103;
    packet.x = ((298.0f + x0) + gauge_offset(balance)) - dx;
    packet.y = 130.0f + y0;
    packet.flags = 10;
    packet.z = packet.z - (0.001f);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9106;
    sprite_set_cell_grid(0, 0, 64, 64, 6, 7);
    car_cell = (s32)car < 0 ? 0 : ((s32)car <= 41 ? (s32)car : 41);
    sprite_set_cell(&packet, packet.image, (s16)(car_cell % 6), (s16)(car_cell / 6));
    packet.x = 238.0f + x0;
    packet.y = 130.0f + y0;
    packet.flags = 10;
    packet.z = (0.099f);
    SprToBuf(&packet);
    font_set_pos(422.0f + x0, 130.0f + y0);
    font_set_scale((1.0f), (1.0833334f));
    font_printf((const char *)("%01d'%02d\"%03d"), time_ms / 1000 / 60, time_ms / 1000 % 60, time_ms % 1000);
    sel_disp_record_car_name(118.0f + x0 - dx, 130.0f + y0, (s16)car, record);
    }
}
/* fzgx:end sel_disp_record_password_panel */

/* fzgx:begin sel_hide_custom_car_models */
void sel_hide_custom_car_models(void) {
    sel_custom_car_models_hidden = 1;
}
/* fzgx:end sel_hide_custom_car_models */

/* fzgx:begin sel_show_custom_car_models */
void sel_show_custom_car_models(void) {
    sel_custom_car_models_hidden = 0;
}
/* fzgx:end sel_show_custom_car_models */
