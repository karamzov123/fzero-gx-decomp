#include "dolphin/gx/GXStruct.h"
#include "game/main_rel/parts.h"
#include "game/rob.h"
#include "game/machine_record.h"
#include "rel/main_rel/course_background.h"
#include "game/pad_state.h"
#include "game/scene_models.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/objput_api.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/machine_display.h"
#include "rel/main_rel/car_name.h"
#include "types.h"
#include "game/render_view.h"
#include "game/vec3.h"
#include "version.h"
#include "rel/main_rel/sprite_color.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "msl/math.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"
#include "rel/main_rel/custom_memcard.h"
#include "rel/main_rel/burner.h"
#include "fpscr_trunc.h"
#include "psvec.h"

typedef struct SelVec3 {
    f32 x;
    f32 y;
    f32 z;
} SelVec3;



struct ButtonGuideGaps {
    u32 english; u32 german; u32 french; u32 spanish; u32 italian; u32 japanese;
};

struct ButtonGuideTextSizes {
    u32 english; u32 german; u32 french; u32 spanish; u32 italian; u32 japanese;
};

typedef struct {
    char s[17]; } SelPlayerNameText;

typedef struct { char s[29]; } SelPlayerTitleText;

typedef struct { u8 r, g, b, a; } Rgba;

typedef struct { Rgba e[5]; } Tbl;


typedef struct {
    u16 player;
    u8 port_low_to_player_states[0x1E];
    RenderView *car_views;
    u8 rob_views_and_settings[0x14];
    f32 cam_pos_x;
    f32 cam_pos_y;
    f32 cam_pos_z;
    f32 cam_intr_x;
    f32 cam_intr_y;
    f32 cam_intr_z;
} CarViews2pContext;
#include "game/game_main.h"
extern f32 get_aspect_ratio(void);
extern f64 pow(f64, f64);
extern void sprite_draw_now(void *);
extern s8 screen_is_wide(void);
extern u16 bitmap_get_image_height(u32 value);
extern void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far);
extern u32 av_material_set_light_mask(u32 lights);

extern void sprite_set_wide_anchor(u32 value);
extern void sprite_clear_wide_anchor(void);
extern void objput_set_alpha(f32 alpha);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void get_perspective(f32 *fovy, f32 *aspect, f32 *near, f32 *far);
extern void mathutil_mtxA_from_view_look_at_roll(SelVec3 *, SelVec3 *, s16);
extern void av_material_set_tex_mtx(u32 index, void *transform);
extern MachineRecord *sels_get_machine_records(void);
extern MachineRecord *game_get_machine_records_ptr();
extern void font_set_color(GXColor value);
extern s16 sels_get_car_chara_id(s16);
extern void sels_disp_pilot_name_japanese_fit(s16, s16, s32, s16, s16, int, int, f32, f32);
extern void font_printf_fit_width(f32, const char *, ...);
extern void parts_get_info(s16 part, void *out);

extern void sels_get_car_ratings(int index, void* body, void* boost, void* grip, s16 player);
extern void sprite_set_cell_grid(u16 origin_x, u16 origin_y, u16 width, u16 height, u16 columns, u16 rows);
extern void sprite_set_cell(FontDrawPacket *packet, u32 image, s16 x, s16 y);
extern void sels_get_custom_car_ratings(s32 car, u8* body, u8* boost, u8* grip, s16 player);
extern u8 memcard_get_busy_slots(void);
extern void sels_accel_graph_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices);
extern int sels_is_player_decided(s16);
extern f32 mathutil_sin(u32);
extern u8 sels_get_player_order(u8);
extern void sels_disp_car_ratings_row(u32, u32, s16, s16);
extern void sels_disp_pilot_name(s16, s16, s32, s16, s32, f32, f32);
extern void sels_disp_pilot_name_japanese(s16, s16, f32, f32, s32, s16, s16, s32);
extern void parts_calc_record_parameters(s16, MachineParameterRecord *);
extern void car_phys_apply_balance(MachineParameterRecord *, f32);
extern void car_phys_sim_accel(MachineParameterRecord *, f32 *, f32 *);
extern void draw2d_begin(void);
extern void draw2d_points(s16 *x, s16 *y, GXColor *color, u32 n);
extern void draw2d_end(void);
extern u8 link_is_player_present(u8);
extern int link_is_off(void);
extern void link_get_player_car(u8 player, u8 *car, s8 *car_color);
extern void sels_disp_accel_graph(f32 value, s32 x, s32 y, s32 w, s32 h, s16 car, s16 index);
extern s32 sels_player_decided[];
extern u8 link_get_own_index(void);
#if VERSION == VERSION_PAL
#endif
#if VERSION == VERSION_PAL
extern s32 sels_disp_button_guide_text(s32 draw, s32 x, s32 y, s32 width, s32 height, const char* text);
#else
extern s32 sels_disp_button_guide_text(s32, s32, s32, s32, const char*);
#endif
extern const char *sels_get_message_text(s16, s16);
extern void sels_disp_course_music_toggle(u8);
extern void sels_find_cup_course(s16 value, s16 *cup, s16 *index);
extern void sels_disp_course_background(u8, int, int);
extern void sels_disp_cup_icons(s16, s32, s32);
extern void sels_disp_course_name(s16);
extern void sels_disp_window_deco_5_courses(s32, s32);
extern u32 game_get_submode_frames(void);
extern s16 sels_get_cup_course(s16 cup, s16 index);
extern void sels_disp_course_difficulty(s16);
extern f32 sels_next_course_scroll;
extern s32 sels_get_time_left(void);
extern int memcard_is_card_inserted(int index);
extern void sprite_draw_nine_slice(FontDrawPacket *, f32, f32, f32, f32);
extern int car_get_own_player_index(void);
extern void sprite_draw_rank_icon(void *packet, u8 idx);
extern void font_print_fit_width(f32 limit, const char *text);
extern void sels_disp_cup_glow(u8 cup, u32 x, u32 y, u32 z, f32 size_scale);
extern void sprite_additive_callback(const FontDrawPacket *packet);
extern s32 sels_disp_ac_control_icon(s32 draw, s32 x, s32 y, u8 button);
#include "game/story_progress.h"
extern void sels_disp_polygon_bg_common(intptr_t draw_corners, s32 reduced);
extern void SelS_DispSpriteBG(void);
extern void sels_disp_button_guide(u32 buttons);
extern u16 screen_get_xfb_height(void);
extern u16 screen_get_fb_width(void);
extern void stage_draw_select(s32 lit, s32 spin, u32 x, u32 y, u32 w, u32 h, f32 scale);
extern void CalcSingleLight(void *value);
extern void sels_disp_message_bar_sized(const char *message, s32 ac_mode);
extern void sels_disp_next_course(u8 course);
extern void sels_disp_cup_glow_at_brightness(u8 cup, s32 x, s32 y, s32 z, f32 size_scale, f32 brightness);
extern void sels_disp_balance_bar(u32 layout, s32 x, s32 y, u32 car, s32 player);
extern void objput_set_mul_color(f32 r, f32 g, f32 b, f32 a);
extern void sels_disp_ax_course_record_window(s32 x, s32 y, u32 image, s32 y_offset);
typedef struct SelImageTable {
    u32 image[41];
} SelImageTable;
extern char *parts_get_car_name(s16, s16, s16, char *, s16);
extern void sels_disp_weight_class(f32, f32, f32, s32, s32, s32, s32, FontVertexCallback);
extern char *sels_get_weight_class_text(f32 farg0, s16 language, char *buffer);
extern void sels_get_stock_car_ratings(int index, u8 *body, u8 *boost, u8 *grip, s16 player);


typedef struct {
    u32 v[8];
} Word32;


extern char sels_str_non[];
extern char help_select_settings_english[];
extern char help_enter_english[];
extern char help_change_color_english[];
extern char help_return_english[];
extern char help_load_ghost_english[];
extern char help_select_ghost_english[];
extern char help_invert_english[];
extern char help_load_garage_english[];
extern char help_peel_off_english[];
extern char sels_str_balance_color_ok[];
extern char sels_str_question_marks_5[];
extern char sels_str_question_marks_7[];
extern char sels_hint_pick_up_all_capsules[];
extern char sels_hint_dodge_falling_boulders[];
extern char sels_hint_use_the_jumps[];
extern char sels_hint_crash_rivals_for_energy[];
extern char sels_hint_get_energy_tanks[];
extern char sels_hint_use_drift_turns[];
extern char sels_hint_use_pit_areas[];
extern char sels_hint_avoid_deathborn_and_mines[];
extern char sels_hint_no_guardrail[];
extern char sels_hint_pick_up_all_capsules[];
extern char sels_hint_dodge_falling_boulders[];
extern char sels_hint_use_the_jumps[];
extern char sels_hint_crash_rivals_for_energy[];
extern char sels_hint_get_energy_tanks[];
extern char sels_hint_use_drift_turns[];
extern char sels_hint_use_pit_areas[];
extern char sels_hint_avoid_deathborn_and_mines[];
extern char sels_hint_no_guardrail[];
extern char sels_caption_very_heavy_load[];
extern char sels_caption_very_heavy_load_jpn[];
extern char sels_caption_heavy_load[];
extern char sels_caption_heavy_load_jpn[];
extern char sels_caption_medium_load[];
extern char sels_caption_medium_load_jpn[];
extern char sels_caption_light_load[];
extern char sels_caption_light_load_jpn[];
extern char sels_caption_very_light_load[];
extern char sels_caption_very_light_load_jpn[];
extern char sels_caption_very_heavy_load[];
extern char sels_caption_very_heavy_load_jpn[];
extern char sels_caption_heavy_load[];
extern char sels_caption_heavy_load_jpn[];
extern char sels_caption_medium_load[];
extern char sels_caption_medium_load_jpn[];
extern char sels_caption_light_load[];
extern char sels_caption_light_load_jpn[];
extern char sels_caption_very_light_load[];
extern char sels_caption_very_light_load_jpn[];
extern char sels_caption_live_camera[];
extern char sels_caption_live_camera_jpn[];
extern char sels_caption_course_map[];
extern char sels_caption_course_map_jpn[];
extern char sels_caption_on[];
extern char sels_caption_on_jpn[];
extern char sels_caption_off[];
extern char sels_caption_off_jpn[];
extern char sels_caption_with[];
extern char sels_caption_without[];
extern char sels_caption_vertical[];
extern char sels_caption_vertical_jpn[];
extern char sels_caption_horizontal[];
extern char sels_caption_horizontal_jpn[];
extern char sels_caption_free_run[];
extern char sels_caption_free_run_jpn[];
extern char sels_caption_lap_s[];
extern char sels_caption_lap_count_jpn[];
extern char sels_caption_handicap[];
extern char sels_caption_handicap_jpn[];
extern char sels_caption_restore[];
extern char sels_caption_restore_jpn[];
extern char sels_caption_cpu[];
extern char sels_caption_class[];
extern char sels_caption_class_jpn[];
extern char sels_caption_fourth_monitor[];
extern char sels_caption_fourth_monitor_jpn[];
extern char sels_caption_split_screen[];
extern char sels_caption_split_screen_jpn[];
extern char sels_caption_ok[];
extern char sels_caption_novice[];
extern char sels_caption_novice_ger[];
extern char sels_caption_novice_fra[];
extern char sels_caption_novice_spa[];
extern char sels_caption_novice_ita[];
extern char sels_caption_novice_jpn[];
extern char sels_caption_standard[];
extern char sels_caption_standard_ger[];
extern char sels_caption_standard_fra[];
extern char sels_caption_standard_spa[];
extern char sels_caption_standard_jpn[];
extern char sels_caption_expert[];
extern char sels_caption_expert_ger[];
extern char sels_caption_expert_fra[];
extern char sels_caption_expert_spa[];
extern char sels_caption_expert_ita[];
extern char sels_caption_expert_jpn[];
extern char sels_caption_master[];
extern char sels_caption_master_ger[];
extern char sels_caption_master_fra[];
extern char sels_caption_master_spa[];
extern char sels_caption_master_ita[];
extern char sels_caption_live_camera[];
extern char sels_caption_live_camera_jpn[];
extern char sels_caption_course_map[];
extern char sels_caption_course_map_jpn[];
extern char sels_caption_on[];
extern char sels_caption_on_jpn[];
extern char sels_caption_off[];
extern char sels_caption_off_jpn[];
extern char sels_caption_vertical[];
extern char sels_caption_vertical_jpn[];
extern char sels_caption_horizontal[];
extern char sels_caption_horizontal_jpn[];
extern char sels_caption_free_run[];
extern char sels_caption_free_run_jpn[];
extern char sels_caption_lap_s[];
extern char sels_caption_lap_count_jpn[];
extern char sels_caption_handicap[];
extern char sels_caption_handicap_jpn[];
extern char sels_caption_restore[];
extern char sels_caption_restore_jpn[];
extern char sels_caption_cpu[];
extern char sels_caption_class[];
extern char sels_caption_class_jpn[];
extern char sels_caption_fourth_monitor[];
extern char sels_caption_fourth_monitor_jpn[];
extern char sels_caption_split_screen[];
extern char sels_caption_split_screen_jpn[];
extern char sels_caption_ok[];
extern char sels_caption_novice[];
extern char sels_caption_novice_ger[];
extern char sels_caption_novice_fra[];
extern char sels_caption_novice_spa[];
extern char sels_caption_novice_ita[];
extern char sels_caption_novice_jpn[];
extern char sels_caption_standard[];
extern char sels_caption_standard_ger[];
extern char sels_caption_standard_fra[];
extern char sels_caption_standard_spa[];
extern char sels_caption_standard_ita[];
extern char sels_caption_standard_jpn[];
extern char sels_caption_expert[];
extern char sels_caption_expert_ger[];
extern char sels_caption_expert_fra[];
extern char sels_caption_expert_spa[];
extern char sels_caption_expert_ita[];
extern char sels_caption_expert_jpn[];
extern char sels_caption_master[];
extern char sels_caption_master_ger[];
extern char sels_caption_master_fra[];
extern char sels_caption_master_spa[];
extern char sels_caption_master_ita[];
typedef struct {
    u8 pad_0[0x320];
    s16 index;
    u8 pad_322[0x6E];
    u32 flags;
    u8 pad_394[0x26];
    s16 lod;
} EmblemTargetCar;
typedef struct {
    u8 projection_and_depth_map[0x40F0];
    u32 emblem;
    u8 pad_40F4[0xC];
} SelEmblemView;
typedef struct SelEmbProjection {
    EmblemTargetCar *car;
    u8 count;
    u8 pad_5[7];
    u32 flags;
    u8 pad_10[0x10];
    SelEmblemView entries[4];
    s32 (*should_skip)(void);
    s32 (*can_draw)(struct SelEmbProjection *);
    u8 pad_10428[4];
    void (*draw)(struct SelEmbProjection *, SelEmblemView *);
} SelEmbProjection;
typedef struct {
    u8 pad0[0x20];
    RenderView *car_views;
    u8 pad24[0x14];
    f32 cam_pos_x;
    f32 cam_pos_y;
    f32 cam_pos_z;
    f32 cam_intr_x;
    f32 cam_intr_y;
    f32 cam_intr_z;
    u8 pad50[0x14];
    s16 link_index;
} OtherCarViewsContext;

typedef struct {
    u8 pad_0[0x18];
    f32 rob_lod_mask;
    f32 player_states;
    RenderView *car_views;
    u8 pad_24[0x14];
    f32 cam_pos_x;
    f32 cam_pos_y;
    f32 cam_pos_z;
    f32 cam_intr_x;
    f32 cam_intr_y;
    f32 cam_intr_z;
    u8 pad_50[0x14];
    u16 link_index;
    u8 pad_66[0x1A];
    void *unused_pointer;
} CarView1pContext;


typedef struct {
    u8 pad_0[0x24];
    RenderView *rob_views;
    u8 pad_28[0x10];
    f32 cam_pos_x;
    f32 cam_pos_y;
    f32 cam_pos_z;
    f32 cam_intr_x;
    f32 cam_intr_y;
    f32 cam_intr_z;
} RobView1pContext;

typedef struct CarViews4pContext {
    s16 player;
    u8 pad_2[0x1E];
    RenderView *car_views;
    u8 pad_24[0x14];
    f32 cam_pos_x;
    f32 cam_pos_y;
    f32 cam_pos_z;
    f32 cam_intr_x;
    f32 cam_intr_y;
    f32 cam_intr_z;
} CarViews4pContext;

struct RobViews2pContext {
    u16 player;
    u8 pad_2[0x22];
    RenderView *rob_views;
    u8 pad_28[0x10];
    f32 cam_pos_x;
    f32 cam_pos_y;
    f32 cam_pos_z;
    f32 cam_intr_x;
    f32 cam_intr_y;
    f32 cam_intr_z;
};

struct RobViews4pContext { s16 index; u8 pad_2[0x22]; RenderView *rob_views; u8 pad_28[0x10]; f32 f[6]; };

void sels_disp_tatebou(s32 left, s32 top, u8 page);

void sels_disp_tatebou_kagi(s32 x, s32 y, u32 side);

void sels_disp_horizontal_bar(s32 x, s32 y);


void sels_disp_bottom_clasps(void);

void sels_disp_bar_crosses_2p(void);

void sels_disp_bar_crosses_4p(void);

void SelS_DispPolygonBG(void *context);

void sels_disp_machine_config_title(void);


void SelS_DispSpriteBG(void);

void sels_disp_bottom_frame_1p(s32 draw_side_images, s32 alternate, s32 wide_sides, f32 farg0);

void sels_disp_car_name(s16 x, s16 y, u32 format, s16 index, s16 language, s16 slot, int unavailable, f32 scale_x, f32 scale_y);

void sels_disp_car_name_translated(s16 x, s16 y, f32 scale_x, f32 scale_y, s32 align, s16 car, s16 language, s16 player, s32 unavailable);

void sels_disp_car_weight(s16 player, s32 unavailable, s32 with_class);

void sels_disp_car_ratings(s32 car, s16 player, s32 unavailable, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);

void sels_disp_balance_bar_1p(s32 x, s32 y, s32 car, s32 slot);

void sels_disp_balance_bar_2p(s32 x, s32 y, s32 car, s32 slot);

void sels_disp_balance_bar_4p(s32 x, s32 y, s32 car, s32 slot);

void sels_disp_message_bar(void* message);

void sels_disp_player_window_2p(s32 x, s32 y, s32 idx);


void sels_disp_player_window_4p(s32 x, s32 y, s32 idx);

void sels_disp_empty_window(u32 x, u32 y);

void sels_disp_other_car_views(OtherCarViewsContext *ctx);

void sels_disp_car_view_1p(CarView1pContext *self);


void sels_disp_rob_view_1p(RobView1pContext* self);


void sels_disp_car_views_2p(CarViews2pContext *ctx);

void sels_disp_car_views_4p(CarViews4pContext *obj);

void sels_disp_rob_views_2p(struct RobViews2pContext *ctx);


void sels_disp_rob_views_4p(struct RobViews4pContext *ctx);

void sels_disp_pilot_name(s16 x, s16 y, s32 align, s16 car, s32 unavailable, f32 scale_x, f32 scale_y);

void sels_disp_pilot_name_japanese(s16 x, s16 y, f32 scaleX, f32 scaleY, s32 align, s16 car, s16 language, s32 unavailable);

void sels_disp_button_guide(u32 buttons);

void sels_disp_ac_button_guide(u32 buttons, s32 alternate);

void sels_set_unavailable_mul_color(void);

void sels_reset_mul_color(void);

void sels_disp_time_left(void);
void sels_disp_ac_bg_objects(void);


void sels_disp_ac_card_icons(void);


void sels_disp_ac_card_lights(void);

void sels_disp_ax_course_record(s32 x, s32 y);
void sels_disp_car_param_graph(s16 x, s16 y, s16 car, s16 player, s32 unavailable);

const char *sels_get_message_text(s16 id, s16 language);

void sels_disp_race_settings(u32 x, u32 y, s32 width, s32 height, s32 is_practice, f32 z);

void sels_disp_menu_window(u32 x, u32 y, u32 full_width, u32 full_height, u32 flags, f32 z, f32 alpha);


u8 sels_get_player_order(u8 player);
void sels_disp_own_player_name(void *ctx);
SelEmbProjection *sels_get_emb_projection(u8 slot);
/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */


char sels_str_non[4] = "NON";

u8 *sels_link_state_names[45] = {
    (u8 *)&sels_str_non,
    (u8 *)"MASTER RECV",
    (u8 *)"MASTER SEND",
    (u8 *)"SLAVE SEND",
    (u8 *)"SLAVE RECV",
    (u8 *)"INIT",
    (u8 *)"TEST",
    (u8 *)"TESTEND",
    (u8 *)"SETUP",
    (u8 *)"SETUP_DONE",
    (u8 *)"SETUP_COUNTER",
    (u8 *)"SETUP_CNT_DONE",
    (u8 *)"UNLINK",
    (u8 *)"COIN",
    (u8 *)"ENTRY_WAIT",
    (u8 *)"CHALLENGER",
    (u8 *)"CHALLENGER_OK",
    (u8 *)"ENTRY",
    (u8 *)"ENTRY_OK",
    (u8 *)"SINGLECHECK",
    (u8 *)"SINGLECHECK_OK",
    (u8 *)"COURSE",
    (u8 *)"COURSE_OK",
    (u8 *)"COURSE_DATA",
    (u8 *)"COURSE_DATA_OK",
    (u8 *)"MACHINE",
    (u8 *)"MACHINE_OK",
    (u8 *)"CONFIG",
    (u8 *)"CONFIG_OK",
    (u8 *)"COUNTERADJUST",
    (u8 *)"LINKWAIT",
    (u8 *)"LINKWAITOK",
    (u8 *)"LINKSEL",
    (u8 *)"LINKDELIVERYSTART",
    (u8 *)"LINKDELIVERY",
    (u8 *)"LINKDELIVERYOK",
    (u8 *)"LINKSELOK",
    (u8 *)"COURSEVIEW",
    (u8 *)"COURSEVIEW_OK",
    (u8 *)"LINKREQ",
    (u8 *)"LINKSTANDBY",
    (u8 *)"LINKOK",
    (u8 *)"LINK",
    (u8 *)"PAUSE",
    (u8 *)"ERROR"
};

char help_controller_disconnected_english[31] = "Controller %d is disconnected\n";

char sels_str_empty[4] = {
    0x00U, 0x00U, 0x00U, 0x00U
};

char help_controller_disconnected_japanese[68] = "\203R\203\223\203g\203\215\201[\203\211%d\202\252\202\312\202\257\202\304\202\242\202\334\202"
    "\267\n\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g%d\202\311\202\263\202\265\202\304"
    "\202\255\202\276\202\263\202\242\000\000";

char help_set_up_machine_english[29] = "Please set up your machine. ";

char help_set_up_machine_japanese[36] = "\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276\202"
    "\263\202\242\201B\000";

#if VERSION == VERSION_JPN
char help_select_settings_english[] = "Please set up your machine. By stick LR. ";
#else
char help_select_settings_english[66] = "Press the Control Stick Left or Right to select Machine Settings.";
#endif
#if VERSION == VERSION_PAL
char help_select_settings_german[] = "Dr\374cke \203\255 nach rechts oder links, um die Einstellung des Gleiters zu w\344hlen.";
char help_select_settings_french[] = "Utilisez le Stick directionnel pour la mise au point de la machine.";
char help_select_settings_spanish[] = "Mueve el Stick de Control a derecha o izquierda para seleccionar la configuraci\363n de la nave.";
char help_select_settings_italian[] = "Muovi il Control Stick a sinistra e a destra per  scegliere le impostazioni vettura.";
#endif

char help_select_settings_japanese[68] = "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\202\314\215\266\211E\202\305"
    "\201A\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276"
    "\202\263\202\242\201B\000";

#if VERSION == VERSION_JPN
char help_enter_english[] = " Decide";
#else
char help_enter_english[7] = " Enter";
#endif
#if VERSION == VERSION_PAL
char help_enter_german[] = " O.K.";
char help_enter_french[] = " Confirmer";
char help_enter_spanish[] = " Confirmar";
char help_enter_italian[] = " Conferma";
#endif

char help_enter_japanese[8] = " \214\210\222\350\000\000";

char help_cancel_english[8] = " Cancel";
#if VERSION == VERSION_PAL
char help_cancel_german[] = " Abbruch";
char help_cancel_french[] = " Annuler";
char help_cancel_spanish[] = " Cancelar";
char help_cancel_italian[] = " Esci";
#endif

char help_cancel_japanese[12] = " \203L\203\203\203\223\203Z\203\213";

#if VERSION == VERSION_JPN
char help_change_color_english[] = " Select color";
#else
char help_change_color_english[14] = " Change Color";
#endif
#if VERSION == VERSION_PAL
char help_change_color_german[] = " Farbe \344ndern";
char help_change_color_french[] = " Changer de couleur";
char help_change_color_spanish[] = " Cambiar color";
char help_change_color_italian[] = " Cambia colore";
#endif

char help_change_color_japanese[8] = " \220F\221\326\202\246";

#if VERSION == VERSION_PAL
char help_return_english[] = " Return";
#else
char help_return_english[9] = " Return ";
#endif
#if VERSION == VERSION_PAL
char help_return_german[] = " Zur\374ck";
char help_return_french[] = " Retour";
char help_return_spanish[] = " Volver";
char help_return_italian[] = " Indietro";
#endif

char help_return_japanese[8] = " \226\337\202\351\000\000";

char help_delete_english[9] = " Delete ";
#if VERSION == VERSION_PAL
char help_delete_german[] = " L\366schen ";
char help_delete_french[] = " Effacer ";
char help_delete_spanish[] = " Borrar ";
char help_delete_italian[] = " Cancella ";
#endif

char help_delete_japanese[8] = " \217\301\202\267\000\000";

#if VERSION == VERSION_JPN
char help_load_ghost_english[] = " Load ghost";
#else
char help_load_ghost_english[12] = " Load Ghost";
#endif
#if VERSION == VERSION_PAL
char help_load_ghost_german[] = " Geist laden";
char help_load_ghost_french[] = " Charger un fant\364me";
char help_load_ghost_spanish[] = " Cargar fantasmas";
char help_load_ghost_italian[] = " Fantasma";
#endif

char help_load_ghost_japanese[16] = " \203S\201[\203X\203g\203\215\201[\203h";

#if VERSION == VERSION_JPN
char help_select_ghost_english[] = " Select ghost";
#else
char help_select_ghost_english[14] = " Select Ghost";
#endif
#if VERSION == VERSION_PAL
char help_select_ghost_german[] = " W\344hle Geist!";
char help_select_ghost_french[] = " S\351lection du fant\364me";
char help_select_ghost_spanish[] = " Elegir fantasma";
char help_select_ghost_italian[] = " Seleziona";
#endif

char help_select_ghost_japanese[16] = " \203S\201[\203X\203g\221I\221\360\000\000";

char help_pen_size_english[10] = " Pen size";

char help_pen_size_japanese[12] = " \203y\203\223\203T\203C\203Y";

char help_rotate_english[8] = " Rotate";
#if VERSION == VERSION_PAL
char help_rotate_german[] = " Drehen";
char help_rotate_french[] = " Pivoter";
char help_rotate_spanish[] = " Girar";
char help_rotate_italian[] = " Ruota";
#endif

char help_rotate_japanese[8] = " \211\361\223]\000\000";

#if VERSION == VERSION_JPN
char help_invert_english[] = " Reflect";
#else
char help_invert_english[8] = " Invert";
#endif
#if VERSION == VERSION_PAL
char help_invert_german[] = " Umdrehen";
char help_invert_french[] = " Inverser";
char help_invert_spanish[] = " Invertir";
char help_invert_italian[] = " Rovescia";
#endif

char help_invert_japanese[8] = " \224\275\223]\000\000";

char help_help_english[6] = " Help";
#if VERSION == VERSION_PAL
char help_help_german[] = " Hilfe";
char help_help_french[] = " Aide";
char help_help_spanish[] = " Ayuda";
char help_help_italian[] = " Aiuto";
#endif

char help_help_japanese[8] = " \203w\203\213\203v";

char help_save_english[6] = " Save";
#if VERSION == VERSION_PAL
char help_save_german[] = " Speichern";
char help_save_french[] = " Sauvegarder";
char help_save_spanish[] = " Guardar";
char help_save_italian[] = " Salva";
#endif

char help_save_japanese[8] = " \203Z\201[\203u";

#if VERSION == VERSION_JPN
char help_load_garage_english[] = " GarageLoad";
#else
char help_load_garage_english[13] = " Load Garage";
#endif
#if VERSION == VERSION_PAL
char help_load_garage_german[] = " Fuhrpark laden";
char help_load_garage_french[] = " Charger le garage";
char help_load_garage_spanish[] = " Cargar garaje";
char help_load_garage_italian[] = " Carica Garage";
#endif

char help_load_garage_japanese[16] = " \203K\203\214\201[\203W\203\215\201[\203h";

char help_select_slot_english[13] = " Select slot";

char help_select_slot_japanese[16] = " \203X\203\215\203b\203g\221I\221\360\000\000";

#if VERSION == VERSION_JPN
char help_peel_off_english[] = " remove emblem";
#else
char help_peel_off_english[11] = " Peel off ";
#endif
#if VERSION == VERSION_PAL
char help_peel_off_german[] = " Abziehen";
char help_peel_off_french[] = " Enlever";
char help_peel_off_spanish[] = " Quitar";
char help_peel_off_italian[] = " Rimuovi";
#endif

char help_peel_off_japanese[8] = " \202\315\202\252\202\267";

#if VERSION != VERSION_JPN
char help_difficulty_english[16] = " Difficulty\201F\000\000";
#if VERSION == VERSION_PAL
char help_difficulty_german[] = " Schwierigkeitsgrad:";
char help_difficulty_french[] = " Difficult\351:";
char help_difficulty_spanish[] = " Dificultad:";
char help_difficulty_italian[] = " Difficolt\340:";
#endif

char help_difficulty_japanese[12] = " \223\357\210\325\223x\201F\000\000";

char help_next_course_english[23] = "The Next Course is %s.";
#if VERSION == VERSION_PAL
char help_next_course_german[] = "Die n\344chste Strecke ist %s.";
char help_next_course_french[] = "Prochaine course: %s.";
char help_next_course_spanish[] = "El siguiente circuito es %s.";
char help_next_course_italian[] = "La prossima pista \350 %s.";
#endif

char help_next_course_japanese[24] = "\216\237\202\314\203R\201[\203X\202\315%s\202\305\202\267\201B\000\000\000";
#endif

#if VERSION == VERSION_PAL
char help_save_changes_english[] = " Save changes";
char help_save_changes_german[] = " \304nderungen speichern";
char help_save_changes_french[] = " Sauvegarder les changements";
char help_save_changes_spanish[] = " Guardar cambios";
char help_save_changes_italian[] = " Salva i cambiamenti";
#endif
/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */

extern char help_controller_disconnected_english[];
extern char sels_str_empty[];
extern char help_controller_disconnected_japanese[];
extern char help_set_up_machine_english[];
extern char help_set_up_machine_japanese[];
extern char help_select_settings_english[];
extern char help_select_settings_japanese[];
extern char help_enter_english[];
extern char help_enter_japanese[];
extern char help_cancel_english[];
extern char help_cancel_japanese[];
extern char help_change_color_english[];
extern char help_change_color_japanese[];
extern char help_return_english[];
extern char help_return_japanese[];
extern char help_delete_english[];
extern char help_delete_japanese[];
extern char help_load_ghost_english[];
extern char help_load_ghost_japanese[];
extern char help_select_ghost_english[];
extern char help_select_ghost_japanese[];
extern char help_pen_size_english[];
extern char help_pen_size_japanese[];
extern char help_rotate_english[];
extern char help_rotate_japanese[];
extern char help_invert_english[];
extern char help_invert_japanese[];
extern char help_help_english[];
extern char help_help_japanese[];
extern char help_save_english[];
extern char help_save_japanese[];
extern char help_load_garage_english[];
extern char help_load_garage_japanese[];
extern char help_select_slot_english[];
extern char help_select_slot_japanese[];
extern char help_peel_off_english[];
extern char help_peel_off_japanese[];
extern char help_difficulty_english[];
extern char help_difficulty_japanese[];
extern char help_next_course_english[];
extern char help_next_course_japanese[];

#if VERSION == VERSION_USA
SelStaticTextTable sels_message_texts = {
    help_controller_disconnected_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_controller_disconnected_japanese,
    help_set_up_machine_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_set_up_machine_japanese,
    help_select_settings_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_select_settings_japanese,
    help_enter_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_enter_japanese,
    help_cancel_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_cancel_japanese,
    help_change_color_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_change_color_japanese,
    help_return_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_return_japanese,
    help_delete_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_delete_japanese,
    help_load_ghost_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_load_ghost_japanese,
    help_select_ghost_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_select_ghost_japanese,
    help_pen_size_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_pen_size_japanese,
    help_rotate_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_rotate_japanese,
    help_invert_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_invert_japanese,
    help_help_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_help_japanese,
    help_save_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_save_japanese,
    help_load_garage_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_load_garage_japanese,
    help_select_slot_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_select_slot_japanese,
    help_peel_off_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_peel_off_japanese,
    help_difficulty_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_difficulty_japanese,
    help_next_course_english,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    sels_str_empty,
    help_next_course_japanese
};
#else
#if VERSION == VERSION_PAL
extern char help_select_settings_german[];
extern char help_select_settings_french[];
extern char help_select_settings_spanish[];
extern char help_select_settings_italian[];
extern char help_enter_german[];
extern char help_enter_french[];
extern char help_enter_spanish[];
extern char help_enter_italian[];
extern char help_cancel_german[];
extern char help_cancel_french[];
extern char help_cancel_spanish[];
extern char help_cancel_italian[];
extern char help_change_color_german[];
extern char help_change_color_french[];
extern char help_change_color_spanish[];
extern char help_change_color_italian[];
extern char help_return_german[];
extern char help_return_french[];
extern char help_return_spanish[];
extern char help_return_italian[];
extern char help_delete_german[];
extern char help_delete_french[];
extern char help_delete_spanish[];
extern char help_delete_italian[];
extern char help_load_ghost_german[];
extern char help_load_ghost_french[];
extern char help_load_ghost_spanish[];
extern char help_load_ghost_italian[];
extern char help_select_ghost_german[];
extern char help_select_ghost_french[];
extern char help_select_ghost_spanish[];
extern char help_select_ghost_italian[];
extern char help_rotate_german[];
extern char help_rotate_french[];
extern char help_rotate_spanish[];
extern char help_rotate_italian[];
extern char help_invert_german[];
extern char help_invert_french[];
extern char help_invert_spanish[];
extern char help_invert_italian[];
extern char help_help_german[];
extern char help_help_french[];
extern char help_help_spanish[];
extern char help_help_italian[];
extern char help_save_german[];
extern char help_save_french[];
extern char help_save_spanish[];
extern char help_save_italian[];
extern char help_load_garage_german[];
extern char help_load_garage_french[];
extern char help_load_garage_spanish[];
extern char help_load_garage_italian[];
extern char help_peel_off_german[];
extern char help_peel_off_french[];
extern char help_peel_off_spanish[];
extern char help_peel_off_italian[];
extern char help_difficulty_german[];
extern char help_difficulty_french[];
extern char help_difficulty_spanish[];
extern char help_difficulty_italian[];
extern char help_next_course_german[];
extern char help_next_course_french[];
extern char help_next_course_spanish[];
extern char help_next_course_italian[];
extern char help_save_changes_english[];
extern char help_save_changes_german[];
extern char help_save_changes_french[];
extern char help_save_changes_spanish[];
extern char help_save_changes_italian[];
#endif
/* each help text in English, German, French, Spanish, Italian, Japanese */
SelStaticTextTable sels_message_texts = {{
#if VERSION == VERSION_PAL
    {help_controller_disconnected_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_controller_disconnected_japanese},
    {help_set_up_machine_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_set_up_machine_japanese},
    {help_select_settings_english, help_select_settings_german, help_select_settings_french, help_select_settings_spanish, help_select_settings_italian, help_select_settings_japanese},
    {help_enter_english, help_enter_german, help_enter_french, help_enter_spanish, help_enter_italian, help_enter_japanese},
    {help_cancel_english, help_cancel_german, help_cancel_french, help_cancel_spanish, help_cancel_italian, help_cancel_japanese},
    {help_change_color_english, help_change_color_german, help_change_color_french, help_change_color_spanish, help_change_color_italian, help_change_color_japanese},
    {help_return_english, help_return_german, help_return_french, help_return_spanish, help_return_italian, help_return_japanese},
    {help_delete_english, help_delete_german, help_delete_french, help_delete_spanish, help_delete_italian, help_delete_japanese},
    {help_load_ghost_english, help_load_ghost_german, help_load_ghost_french, help_load_ghost_spanish, help_load_ghost_italian, help_load_ghost_japanese},
    {help_select_ghost_english, help_select_ghost_german, help_select_ghost_french, help_select_ghost_spanish, help_select_ghost_italian, help_select_ghost_japanese},
    {help_pen_size_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_pen_size_japanese},
    {help_rotate_english, help_rotate_german, help_rotate_french, help_rotate_spanish, help_rotate_italian, help_rotate_japanese},
    {help_invert_english, help_invert_german, help_invert_french, help_invert_spanish, help_invert_italian, help_invert_japanese},
    {help_help_english, help_help_german, help_help_french, help_help_spanish, help_help_italian, help_help_japanese},
    {help_save_english, help_save_german, help_save_french, help_save_spanish, help_save_italian, help_save_japanese},
    {help_load_garage_english, help_load_garage_german, help_load_garage_french, help_load_garage_spanish, help_load_garage_italian, help_load_garage_japanese},
    {help_select_slot_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_select_slot_japanese},
    {help_peel_off_english, help_peel_off_german, help_peel_off_french, help_peel_off_spanish, help_peel_off_italian, help_peel_off_japanese},
    {help_difficulty_english, help_difficulty_german, help_difficulty_french, help_difficulty_spanish, help_difficulty_italian, help_difficulty_japanese},
    {help_next_course_english, help_next_course_german, help_next_course_french, help_next_course_spanish, help_next_course_italian, help_next_course_japanese},
    {help_save_changes_english, help_save_changes_german, help_save_changes_french, help_save_changes_spanish, help_save_changes_italian, sels_str_empty},
#else
    {help_controller_disconnected_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_controller_disconnected_japanese},
    {help_set_up_machine_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_set_up_machine_japanese},
    {help_select_settings_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_select_settings_japanese},
    {help_enter_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_enter_japanese},
    {help_cancel_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_cancel_japanese},
    {help_change_color_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_change_color_japanese},
    {help_return_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_return_japanese},
    {help_delete_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_delete_japanese},
    {help_load_ghost_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_load_ghost_japanese},
    {help_select_ghost_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_select_ghost_japanese},
    {help_pen_size_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_pen_size_japanese},
    {help_rotate_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_rotate_japanese},
    {help_invert_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_invert_japanese},
    {help_help_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_help_japanese},
    {help_save_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_save_japanese},
    {help_load_garage_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_load_garage_japanese},
    {help_select_slot_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_select_slot_japanese},
    {help_peel_off_english, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, help_peel_off_japanese},
#endif
}};
#endif
/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */


s32 sels_stock_car_ratings[41][3] = {
    {5, 1, 3},
    {3, 3, 1},
    {4, 1, 4},
    {2, 4, 1},
    {1, 4, 2},
    {1, 2, 3},
    {2, 3, 2},
    {2, 2, 3},
    {5, 1, 4},
    {5, 2, 2},
    {2, 2, 3},
    {2, 3, 2},
    {5, 1, 3},
    {2, 4, 1},
    {2, 4, 1},
    {3, 1, 4},
    {1, 2, 4},
    {3, 3, 1},
    {3, 3, 1},
    {5, 2, 2},
    {5, 2, 2},
    {5, 1, 3},
    {2, 1, 5},
    {1, 3, 3},
    {2, 1, 5},
    {4, 1, 4},
    {3, 1, 4},
    {5, 2, 2},
    {1, 2, 5},
    {1, 5, 1},
    {1, 2, 4},
    {1, 2, 5},
    {5, 1, 3},
    {3, 3, 1},
    {2, 1, 5},
    {4, 1, 4},
    {2, 3, 2},
    {4, 2, 1},
    {2, 4, 2},
    {1, 4, 2},
    {2, 2, 3},
};

const char *sels_wait_messages[0x6] = {
#if VERSION == VERSION_PAL
    "Please wait a moment.",
    "Bitte warten!",
    "Veuillez patienter un instant.",
    "Espera un momento.",
    "Un momento per favore.",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242\201B"
#else
    "Please wait a moment. ",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B"
#endif
};

char sels_str_debug_acceleration_balance[51] = "\202\251\202\273\202\255\202\266\202\343\202\244\202\265 [ 0.0<->1.0 ] \202\263\202\242\202\261"
    "\202\244\202\273\202\255\202\266\202\343\202\244\202\265\n";

char sels_str_debug_star[3] = "*\n";

char sels_str_format_d[3] = "%d";


extern u32 custom_memcard_last_slot[1605];
extern void sels_disp_machine_config_ac(void *ctx);
extern void sels_disp_machine_config(void *ctx);

char sels_str_null[] = "NULL\n";
/* Shift-JIS: カラー. */
char sels_str_debug_player_color[] = "%dP \x83\x4A\x83\x89\x81\x5B[%d]\n";

u32 sels_music_toggle_time;
void *sels_emblem_car_models[8];
SelEmbProjection *sels_emb_projections[8];
f32 sels_next_course_scroll;
s32 sels_player_decided[4];


extern s16 sels_get_partner_num(s16);

const s16 sels_car_view_y_offsets[42] = {
    -10, -10, -15, 0, 0, 0, 0, 0, 0, 0,
    0, -10, 10, -10, 0, -10, 0, 0, 10, 10,
    10, -10, -10, 0, -10, 0, 0, 0, 0, 10,
    0, 0, 25, 0, -5, -10, -5, 0, 0, 25,
    0, 0,
};

const u32 sels_course_background_image_ids[15] = {
    0x0, 0xb500, 0xb600, 0xad00, 0xb300, 0xb800, 0xb200, 0xb100, 0xae00, 0xb400,
    0xb900, 0xb000, 0xaf00, 0xb700, 0x0,
};

/* LOST CODE (docs/LOST_CODE.md): the code that first used these literals is gone; only their order at the head
 * of .rodata shows that it existed.
 * STRIPPED-FUNCTION STAND-IN, not original code. Retail
 * creates these literals before any function of the file, in this order; the code that created them is not
 * in .text. The link strips this function (strip_allow.txt). */
static void sel_static_disp_stripped_head(f32 *out, s32 index, u32 count) {
    out[0] = 50.0f;
    out[1] = 0.75f;
    out[2] = 0.5f;
    out[3] = 100.0f;
#if VERSION != VERSION_JPN
    out[4] = 12.0f;
#endif
    out[5] = 24.0f;
    out[6] = index;
    out[7] = count;
}

static const u32 sels_rob_pos[3] = {
    0x00000000U, 0x00000000U, 0x00000000U
};

void sels_disp_rob(s16 idx, void *eye, void *target, Rob *robs, Rob *partners, s32 mode) {
    u8 buf[60];
    u32 mask[3];
    s16 e;
    Rob *cur;
    s16 v;
    Rob *p;
    s16 i;

    e = race_select.players[idx].car;
    if (race_select.flags & 0x80000000u) {
        return;
    }

    if (e == -1) {
        return;
    }

    cur = &robs[idx];
    if (0 == cur) {
        OSReport(sels_str_null);
        return;
    }

    mathutil_mtxA_from_view_look_at_roll((SelVec3 *)eye, (SelVec3 *)target, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);

    mask[0] = (*(((sels_rob_pos) + ((0)))));
    mask[1] = (*(((sels_rob_pos) + ((1)))));
    mask[2] = (*(((sels_rob_pos) + ((2)))));
    mathutil_mtxA_from_translate(mask);
    mathutil_mtxA_to_mtx(buf);

    for (v = 0; v < 8; v++) {
        if (race_select.players[idx].color_bit & (1 << v)) {
            break;
        }
    }
    v %= 4;

    mathutil_mtxA_from_mtxB_mult_right(buf);

    cur->pos.x = 0.0f;
    cur->pos.y = 0.0f;
    cur->pos.z = 0.0f;
    rob_set_color(cur, v);
    if (1 == mode) {
        sels_set_unavailable_mul_color();
    }
    rob_draw(cur);
    if (1 == mode) {
        sels_reset_mul_color();
    }

    p = &partners[idx * 2];
    for (i = 0; i < (s16)sels_get_partner_num(e); i++) {
        if (p != 0) {
            p->pos.x = 0.0f;
            p->pos.y = 0.0f;
            p->pos.z = 0.0f;
            if (p->color != v) {
                rob_set_color(p, v);
            }
            if (1 == mode) {
                sels_set_unavailable_mul_color();
            }
            rob_draw(p);
            if (1 == mode) {
                sels_reset_mul_color();
            }
        }
        p = ((1) + p);
    }
}

typedef struct Obj Obj;

struct Obj {
    s16 index;
    u8 pad_2[2];
    Rob *robs;
    Rob *partner_robs;
    u8 pad_c[0x2c];
    Vec3 cam_pos;
    Vec3 cam_intr;
    u32 rob_unavailable[1];
};


s32 sels_rob_view_callback(Obj* obj) {
    Vec3 cam_pos_copy;
    Vec3 cam_intr_copy;
    s16 index;

    cam_intr_copy = obj->cam_intr;
    cam_pos_copy = obj->cam_pos;
    index = obj->index;
    sels_disp_rob(index, &cam_pos_copy, &cam_intr_copy, obj->robs, obj->partner_robs,
                obj->rob_unavailable[index]);
    return 0;
}



typedef struct CarModelView {
    u8 pad_0[0x38c];
    u8 lod_mask;               // 0x38c
    u8 pad_38d[0x2b];
    s16 cv;             // 0x3b8
} CarModelView;

extern void car_draw(CarModelView *, s8, CarModelView *, s16, u8, f32);


struct CarViewContext {
    s16 player;
    u8 pad_2[0xA];
    CarModelView *cars;
    CarPart *custom_cars; /* three for each machine */
    s16 lod;
    u8 pad_16[6];
    void *player_states;
    u8 pad_20[0x18];
    SelVec3 cam_pos;
    SelVec3 cam_intr;
    u32 unavailable[4];
    u8 pad_60[4];
    s16 link_index;
};


#include "game/mode.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
extern u8 link_get_record_index(u8);
extern void parts_set_color_record(void *);
extern uintptr_t car_get_emblem_work(u32 port);
extern void EmbProjectionDummyObjPutMain(SelEmbProjection *);
extern void emb_projection_draw_part_placed(SelEmbProjection *, SelEmblemView *);
extern void emb_projection_draw_on_car(SelEmbProjection *, SelEmblemView *);

/* Unsigned preview angles, indexed by player slot. */
u16 sels_car_view_angle[4];

static inline void sels_update_car_view_angle(u32 index, s32 decided)
{
    if (decided == 0) {
        sels_car_view_angle[index] = (182.04445f * (game_frame_count % 360));
    } else {
        u16 *slot = &sels_car_view_angle[index];
        s32 angle = *slot;
        if (angle < 0x7555) {
            *slot = ((u32)angle + 0.07 * (-5461.0f - (u32)angle));
        } else {
            *slot = ((u32)angle + 0.07 * (60074.0f - (u32)angle));
        }
    }
}

s32 sels_car_view_callback(struct CarViewContext *ctx, f32 unused_value)
{
    RaceSelect *select;
    s16 slot_index;
    s16 car;
    s32 unavailable;
    u8 color_index;
    u32 angle_index;
    s32 is_decided;
    u8 link_car;
    s8 link_color;
    f32 matrix[3][4];
    CarModelView *model;
    MachineRecord *pool;
    MachineRecord *entry;
    s16 index;
    s16 selected;
    SelEmbProjection *object;
    EmblemTargetCar *target;
    u8 old_lod;
    u32 flags;
    u32 bit = 1;
    u8 bits;

    slot_index = ctx->player;
    car = race_select.players[slot_index].car;
    unavailable = ctx->unavailable[slot_index];
    color_index = 0;
    while (color_index < 8) {
        bits = race_select.players[slot_index].color_bit;
        if (bits & (bit << color_index)) {
            break;
        }
        color_index++;
    }
    select = &race_select;
    if ((select->flags & 0x40000000) && !(u8)link_is_off()) {
        if (ctx->link_index != (u8)link_get_own_index()) {
            link_get_player_car(ctx->link_index, &link_car, &link_color);
            if ((s8)link_car != -1) {
                color_index = link_color;
                car = (s8)link_car;
            }
        }
    }
    if (select->flags & 0x80000000) return 0;
    if (car == -1) return 0;
    mathutil_mtxA_from_view_look_at_roll(&ctx->cam_pos, &ctx->cam_intr, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);
    if ((select->flags & 0x40000000) && !(u8)link_is_off()) {
        angle_index = ctx->link_index;
        is_decided = 0;
        if (angle_index == (u8)link_get_own_index()) {
            s16 decided;
            if (mode_current == 1) {
                struct ActiveSlot {
                    s16 decided;
                };
                s32 activeOffset = mode_current_submode * 0x94;
                u8 *activeData = (u8 *)race_select.screen_states;
                activeData += activeOffset;
                decided = ((struct ActiveSlot *)(activeData - 0x7F4))->decided;
            } else {
                decided = *(s16 *)ctx->player_states;
            }
            if (decided) is_decided = 1;
        }
        sels_update_car_view_angle(angle_index, is_decided);
    } else {
        s16 decided;
        angle_index = slot_index;
        if (mode_current == 1) {
            struct ActiveSlot {
                s16 decided;
            };
            s32 activeOffset = mode_current_submode * 0x94;
            u8 *activeData = (u8 *)race_select.screen_states;
            u8 *activeAddress = activeData + activeOffset;
            activeAddress += slot_index * 0x1C;
            decided = ((struct ActiveSlot *)(activeAddress - 0x7F4))->decided;
        } else {
            decided = *(s16 *)((u8 *)ctx->player_states + slot_index * 0x1C);
        }
        sels_update_car_view_angle(angle_index, decided);
    }
    mathutil_mtxA_from_identity();
    mathutil_mtxA_rotate_x(0xEAAA);
    mathutil_mtxA_rotate_y((s16)sels_car_view_angle[angle_index]);
    mathutil_mtxA_scale_uniform(2.0f);
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_to_mtx(matrix);
    if (car < 0x29) {
        model = (CarModelView *)((u8 *)ctx->cars + car * 0x440);
        if (!model) return 0;
        mathutil_mtxA_from_mtxB_mult_right(av_system_mathutil_data->scratchMtx);
        gxutil_load_pos_nrm_mtxA();
        if (unavailable == 1) sels_set_unavailable_mul_color();
        car_draw(model, ctx->lod, model, 0, color_index, 1.0f);
        if (unavailable == 1) sels_reset_mul_color();
    } else if (mode_current_submode != 0x14 && mode_next_submode != 0x14) {
        index = car - 0x29;
        entry = sels_get_machine_records();
        if (entry == game_get_machine_records_ptr()) {
            if ((select->flags & 0x40000000)) {
                if ((u8)link_is_off()) index = slot_index;
                else index = link_get_record_index(ctx->link_index);
            } else index = slot_index;
        }
        entry = (MachineRecord *)((u8 *)entry + index * sizeof(MachineRecord));
        if (!(entry->flags & 0x80000000)) return 0;
        mathutil_mtxA_from_mtxB_mult_right(av_system_mathutil_data->scratchMtx);
        gxutil_load_pos_nrm_mtxA();
        if (entry->flags & 0x40000000) {
            parts_set_color_record(entry);
            parts_draw_car(&ctx->custom_cars[index * 3], ctx->lod, 1.0f);
        } else {
            model = (CarModelView *)((u8 *)ctx->cars + entry->car * 0x440);
            car_draw(model, ctx->lod, model, 0, color_index, 1.0f);
        }
    }
    if (mode_current_submode != 0x14 && mode_next_submode != 0x14) {
        pool = sels_get_machine_records();
        selected = slot_index;
        if (mode_current_submode == 0x10) {
            if (car < 0x29) return 0;
            slot_index = car - 0x29;
            selected = slot_index;
        }
        if (!pool) return 0;
        entry = pool + slot_index;
        if (!(entry->flags & 0x80000000)) return 0;
        if (mode_current_submode == 0x10 || mode_current_submode == 0x12) {
            if (mode_current_submode == 0x10 && race_select.mode == 0) return 0;
            if (selected >= 8) return 0;
            if (entry->entrant.emblem_count == 0) return 0;
            mathutil_mtxA_from_mtxB_mult_right(matrix);
            gxutil_load_pos_nrm_mtxA();
            if (sels_get_emb_projection(selected)) {
                EmbProjectionDummyObjPutMain(sels_get_emb_projection(selected));
            }
        } else if (mode_current_submode == 0x24) {
            object = (void *)car_get_emblem_work((u8)selected);
            if (!object) return 0;
            target = object->car;
            if (selected >= 4) return 0;
            if (entry->entrant.emblem_count == 0) return 0;
            if (!target) return 0;
            if (object) {
                old_lod = target->lod;
                flags = object->flags;
                mathutil_mtxA_from_mtxB_mult_right(matrix);
                gxutil_load_pos_nrm_mtxA();
                if (race_select.mode == 0) {
                    target->lod = 1;
                } else {
                    target->flags &= ~0x200000;
                    target->lod = 0;
                }
                object->draw = emb_projection_draw_part_placed;
                object->flags = 0x20000000;
                EmbProjectionDummyObjPutMain(object);
                object->draw = emb_projection_draw_on_car;
                object->flags = flags;
                target->lod = old_lod;
            }
        }
    }
    return 0;
}

void SelS_MachineConfigDisp(void *ctx) {
    if ((race_select.flags & 0x40000000) != 0) {
        sels_disp_machine_config_ac(ctx);
    } else {
        sels_disp_machine_config(ctx);
    }
}

extern void sels_disp_other_player_names(void);


void sels_disp_machine_config_ac(void *ctx) {
    s32 is_ax_record;
    s16 player;
    s16 car;

    is_ax_record = race_select.mode == 10;
    sels_disp_time_left();
    font_reset();
    if ((race_select.flags & 0x80000000) == 0) {
        sels_disp_rob_view_1p(ctx);
        sels_disp_car_view_1p(ctx);
        if (is_ax_record == 0) {
            sels_disp_other_car_views(ctx);
        }
    }
    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_ac_bg_objects();
    sels_disp_ac_card_icons();
    sels_disp_ac_card_lights();
    sels_disp_machine_config_title();
    if (is_ax_record != 0) {
        sels_disp_ax_course_record(24, 236);
    } else {
        sels_disp_other_player_names();
        sels_disp_own_player_name(ctx);
    }
    if (race_select.screen_states->opponent_waiting != 0) {
        sels_disp_message_bar((void *)sels_wait_messages[main_language]);
    } else {
        sels_disp_message_bar((void *)sels_get_message_text(1, (s16)main_language));
    }
    sels_disp_ac_button_guide(0x30800000, 0);
    player = car_get_own_player_index();
    car = race_select.players[race_select.port].car;
    sels_disp_bottom_frame_1p(0, 1, 0, 0.0f);
    sels_disp_car_name(213, 366 - (main_language == 5 ? 0 : (car > 40 ? 4 : 7)), 6, car, 0, player, 0, 1.0f, 1.0f);
    sels_disp_car_name_translated(213, 355, 0.5f, 0.5f, 1, car, (s16)main_language, player, 0);
    sels_disp_car_param_graph(505, 385, car, player, 0);
    sels_disp_car_weight(player, 0, 1);
    sels_disp_car_ratings(car, player, 0, 373.0f, 354.0f, 68.0f, 1.0f, 1.0f);
    sels_disp_balance_bar_1p(23, 66, car, player);
    sels_disp_pilot_name(442, 276, 1, car, 0, 0.64f, 0.66f);
    sels_disp_pilot_name_japanese(442, 296, 0.5f, 0.5f, 1, car, (s16)main_language, 0);
}


extern u32 custom_memcard_last_slot[1605];

typedef struct {
    u8 pad_0[0xE];
    s16 car;
    u8 pad_10[0x4];
    u8 color_bit;
    u8 pad_15[0xB];
} RaceSelectPlayerView;

typedef struct {
    u8 pad_0[0x14];
    s16 step;
    u8 pad_16[0x7E];
} Rec94;

static const GXColor sels_machine_config_black = {0x00, 0x00, 0x00, 0xFF};

void sels_disp_machine_config(void *ctx) {
    RaceSelect *work;
    s16 slot;
    s16 player;
    s16 index;
    s16 n;
    s16 i;
    u8 bit;
    s32 height;
    s32 sel;
    u8 pos;
    FontDrawPacket packet;
    s32 k;

    sels_disp_time_left();
    font_reset();
    work = &race_select;
    if (!(work->flags & 0x80000000)) {
        if (work->flags & 0x20000000) {
            *(s16 *)ctx = work->port;
            sels_disp_rob_view_1p(ctx);
            sels_disp_car_view_1p(ctx);
        } else if (work->flags & 0x40000) {
            sels_disp_rob_views_2p(ctx);
            sels_disp_car_views_2p(ctx);
        } else {
            sels_disp_rob_views_4p(ctx);
            sels_disp_car_views_4p(ctx);
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (((RaceSelectPlayerView *)work)[i].car != -1) {
                u8 *mask = &((RaceSelectPlayerView *)work)[i].color_bit;
                for (bit = 0; bit < 8; bit++) {
                    if (*mask & (1 << bit)) {
                        break;
                    }
                }
                font_set_pos(320.0f, (i * 24 + 100));
                font_printf(sels_str_debug_player_color, i + 1, bit);
            }
        }
    }

    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_machine_config_title();
    sels_disp_message_bar((void *)sels_get_message_text(2, (s16)main_language));

    if (work->flags & 0x20000000) {
        if (mode_current == 2) {
            sels_disp_button_guide(VERSION_SELECT(0x88000000, 0x84000000, 0x88000000));
        } else if (mode_current == 9) {
            sels_disp_button_guide(VERSION_SELECT(0x08000000, 0x04000000, 0x08000000));
        } else if (work->flags & 0x02000000) {
            sels_disp_button_guide(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
        } else {
            sels_disp_button_guide(VERSION_SELECT(0xA8000000, 0xA4000000, 0xA8000000));
        }
    }

    if (work->flags & 0x20000000) {
        s16 car;

        sel = race_select.port;
        index = sel;
        car = race_select.players[index].car;
        sels_disp_bottom_frame_1p(0, 0, 0, 0.0f);
        sels_disp_car_name(0xE7, 0x16E - ((s32)main_language == 5 ? 0 : (car > 0x28 ? 4 : 7)), 6, car, 0, *(s16 *)ctx, 0, 1.0f, 1.0f);
        sels_disp_car_name_translated(0xE7, 0x163, 0.5f, 0.5f, 1, car, main_language, *(s16 *)ctx, 0);
        sels_disp_car_weight((u8)(sel), 0, 0);
        sels_disp_car_ratings(car, (u8)(sel), 0, 395.0f, 354.0f, 113.0f, 1.0f,
                    1.0f);
        sels_disp_balance_bar_1p(0x12, 0x3A, car, index);
        sels_disp_pilot_name(0x1C0, 0x114, 1, car, 0, 0.64f, 0.66f);
        sels_disp_pilot_name_japanese(0x1C0, 0x128, 0.6f, 0.6f, 1, car, main_language, 0);
    } else {
        packet = sprite_default_packet;
        packet.image = VERSION_SELECT(0x9D11, 0x9D11, 0x9D10);
        packet.x = -2.0f;
        packet.y = 424.0f;
        packet.z = 260.0f;
        SprToBuf(&packet);
        packet.flags = 7;
        packet.x = 640.0f - packet.x;
        SprToBuf(&packet);

        packet = sprite_default_packet;
        packet.image = 0x12;
        packet.x = 20.0f;
        packet.y = 59.0f;
        packet.scale_x *= 600.0f / bitmap_get_image_width(packet.image);
        packet.scale_y *= 396.0f / bitmap_get_image_height(packet.image);
        packet.z = 275.0f;
        packet.color = sels_machine_config_black;
        packet.alpha = 0.5f;
        SprToBuf(&packet);

        sels_disp_tatebou(0xF, 0x38, 0);
        sels_disp_tatebou(0x269, 0x38, 1);
        sels_disp_horizontal_bar(0x7E, 0xFD);
        sels_disp_tatebou_kagi(7, 0x42, 0);
        sels_disp_tatebou_kagi(0x279, 0x42, 1);
        sels_disp_bottom_clasps();

        if (work->flags & 0x40000) {
            sels_disp_bar_crosses_2p();
            for (player = 0, n = 0; player < 4; player++) {
                s16 car = race_select.players[player].car;
                if (car != -1) {
                    switch (n) {
                    case 0:
                        k = player;
                        sels_disp_player_window_2p(0xE, 0x41, k);
                        sels_disp_balance_bar_2p(0x26, 0x7B, car, k);
                        break;
                    case 1:
                        k = player;
                        sels_disp_player_window_2p(0xE, 0x10A, k);
                        sels_disp_balance_bar_2p(0x26, 0x144, car, k);
                        break;
                    }
                    n++;
                }
            }
        } else {
            sels_disp_tatebou(0x13C, 0x38, 0);
            sels_disp_bar_crosses_4p();
            for (slot = 0; slot < 4; slot++) {
                s16 car = race_select.players[slot].car;
                pos = sels_get_player_order(slot);
                if (car != -1) {
                    switch (pos) {
                    case 0:
                        k = slot;
                        sels_disp_player_window_4p(0xE, 0x41, k);
                        sels_disp_balance_bar_4p(0x1E, 0x88, car, k);
                        break;
                    case 1:
                        k = slot;
                        sels_disp_player_window_4p(0x13A, 0x41, k);
                        sels_disp_balance_bar_4p(0x14B, 0x88, car, k);
                        break;
                    case 2:
                        k = slot;
                        sels_disp_player_window_4p(0xE, 0x10A, k);
                        sels_disp_balance_bar_4p(0x1E, 0x151, car, k);
                        break;
                    case 3:
                        k = slot;
                        sels_disp_player_window_4p(0x13A, 0x10A, k);
                        sels_disp_balance_bar_4p(0x14B, 0x151, car, k);
                        break;
                    }
                }
            }
            for (pos = race_select.player_num; pos < 4; pos++) {
                sels_disp_empty_window((pos % 2) * 0x12D + 0x1E, (pos / 2) * 0xC9 + 0x88);
            }
        }
    }

    if (mode_current != 2 && !(work->flags & 0x02000000)) {
        s32 mode;
        s16 step;
        s16 cur = mode_current_submode;

        mode = race_select.mode;
        step = ((Rec94 *)((u8 *)race_select.screen_states - 0x818))[cur].step;
        height = 0x9E;
        if ((s16)mode == 0) {
            if (race_select.player_num == 4) {
                height = 0x7E;
            } else {
                height = 0xAB;
            }
        }
        if (step > 0 || (race_select.slide_flags & 0x80000000)) {
            sels_disp_race_settings(0x140, 0xF0, 0x16D, height, mode == 3, 0.005f);
            sels_disp_menu_window(0x140, 0xF0, 0x16D, height, 10, 0.01f, 1.0f);
        }
    }
}



extern char sels_str_default_name_ushiroyubi[];
extern char sels_str_default_name_ushirogami[];
extern char sels_str_default_name_nyangirasu[];
extern char sels_str_default_name_susan_kumiko[];
extern char sels_str_default_title_ss_license[];
extern char sels_str_default_title_master_license[];
extern char sels_str_default_title_pilot_candidate[];
extern char sels_str_default_title_32_license[];

void sels_disp_other_player_names(void) {
    FontDrawPacket packet;
    char buf[17];
    const char *default_names[4] = {sels_str_default_name_ushiroyubi, sels_str_default_name_ushirogami, sels_str_default_name_nyangirasu, sels_str_default_name_susan_kumiko};
    const char *default_titles[4] = {sels_str_default_title_ss_license, sels_str_default_title_master_license, sels_str_default_title_pilot_candidate, sels_str_default_title_32_license};
    s32 x;
    s32 text_x;
    s32 i;
    s32 n;
    char *name;
    s32 k;

    name = buf;
    for (i = 0, n = 0, k = 0, x = 24, text_x = 67; i < 4; i++) {
        if (i == (u8)link_get_own_index()) {
            n++;
            k++;
        } else if (link_is_player_present(i) != 0) {
            mem_util_set(name, 0, sizeof(buf));
            packet = sprite_default_packet;
            packet.image = 0x9E14;
            sprite_set_cell_grid(0, 0, 0x18, 0x14, 2, 2);
            sprite_set_cell(&packet, packet.image, (s16)(n % 2), (s16)(n / 2));
            packet.x = x;
            packet.y = 258.0f;
            SprToBuf(&packet);
            strncpy(name, default_names[k], 16);
            packet = sprite_default_packet;
            packet.image = 12;
            packet.flags = 5;
            packet.x = x;
            packet.y = 304.0f;
            sprite_draw_nine_slice(&packet, 85.0f, 31.0f, 8.0f, 8.0f);
            font_reset();
            font_set_pos(text_x, 309.0f);
            font_set_align(1);
            font_set_scale(0.41666666f, 0.41666666f);
            font_set_space_scale(0.5f);
            font_set_style(2);
            font_enable_flags(3u << 30);
            font_print_fit_width(80.0f, name);
            font_reset();
            font_set_pos(text_x, 320.0f);
            font_set_align(1);
            font_set_scale(0.375f, 0.375f);
            font_set_space_scale(0.5f);
            font_set_style(2);
            font_enable_flags(3u << 30);
            font_print_fit_width(80.0f, default_titles[k]);
            x += 87;
            text_x += 87;
            n++;
            k++;
        }
    }
}


/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */


char sels_str_default_name_ushiroyubi[20] = "\202\244\202\265\202\353\202\344\202\321\202\263\202\263\202\352\000\000\000";

char sels_str_default_name_ushirogami[20] = "\202\244\202\265\202\353\202\252\202\335\202\320\202\251\202\352\000\000\000";

char sels_str_default_name_nyangirasu[20] = "\201\364\202\311\202\341\202\361\202\254\202\347\202\267\201\364\000\000\000";

char sels_str_default_name_susan_kumiko[20] = "\203X\201[\203U\203\223\201\232\202\255\202\335\202\261\000\000\000";

char sels_str_default_title_ss_license[20] = "\202r\202r\213\211\203\211\203C\203Z\203\223\203X\000\000\000";

char sels_str_default_title_master_license[20] = "\203}\203X\203^\201[\203\211\203C\203Z\203\223\203X\000";

char sels_str_default_title_pilot_candidate[20] = "\203p\203C\203\215\203b\203g\214\363\225\342\220\266\000\000\000";

char sels_str_default_title_32_license[20] = "\202R\202Q\213\211\203\211\203C\203Z\203\223\203X\000\000\000";

char sels_str_file_sel_static_disp[18] = "sel_static_disp.c";

char sels_str_error_disp_tatebou[27] = "Error!:sels_disp_tatebou \n";

char sels_str_error_disp_tatebou_kagi[32] = "Error!:sels_disp_tatebou_kagi \n";

static const u32 sels_tatebou_piece_y_offsets[8] = {
    0x0000002CU, 0x0000009EU, 0x000000F5U, 0x0000017AU, 0x00000010U, 0x0000009EU, 0x000000E4U, 0x0000017AU
};

void sels_disp_tatebou(s32 left, s32 top, u8 page) {
    Word32 table;
    FontDrawPacket packet;
    u32 image;
    s32 y;
    s32 j;
    s32 i;
    s32 *entry;

    table = *(Word32 *)&sels_tatebou_piece_y_offsets;
    if (page >= 2U) {
        OSPanic((const char *)(&sels_str_file_sel_static_disp), 0x3E9, (const char *)(&sels_str_error_disp_tatebou));
    }

    image = 0x10000 - 0x62FD;
    y = top;
    for (i = 0; i < 5; i++) {
        packet = sprite_default_packet;
        packet.image = image;
        sprite_set_image_rect(&packet, packet.image, 0, 0, 8, 0x60);
        packet.x = left;
        packet.y = y;
        packet.z = 2.0e2f;
        SprToBuf(&packet);
        y += 0x60;
    }

    entry = (s32 *)((u8 *)&table + page * 0x10);
    for (j = 0; j < 4; j++) {
        packet = sprite_default_packet;
        packet.image = image;
        sprite_set_image_rect(&packet, packet.image, 0, 0x60, 8, 0xC);
        packet.x = left;
        packet.y = (top + *entry);
        packet.z = 1.8e2f;
        SprToBuf(&packet);
        entry++;
    }
}

typedef struct {
    u32 v[16];
} KagiPieceRects;

static const u32 sels_tatebou_kagi_piece_rects[16] = {
    0x00000000U, 0x000C0058U, 0x00000058U, 0x000C0058U, 0x00000058U, 0x000C0058U, 0x000000B0U, 0x000C0058U, 0x000C0000U, 0x000C0058U, 0x000C0058U, 0x000C0058U, 0x000C0058U, 0x000C0058U, 0x000C00B0U, 0x000C0058U
};

void sels_disp_tatebou_kagi(s32 x, s32 y, u32 side) {
    KagiPieceRects rects;
    FontDrawPacket packet;
    s16 *entry;
    u32 raw;
    s32 i;
    u32 sel;
    s32 acc;
    u32 magic;

    raw = side;
    acc = 0;
    rects = *(KagiPieceRects *)sels_tatebou_kagi_piece_rects;

    if ((u8)side >= 2) {
        OSPanic((const char *)sels_str_file_sel_static_disp, 0x427, (const char *)sels_str_error_disp_tatebou_kagi);
    }

    sel = raw & 0xff;
    entry = (s16 *)((u8 *)&rects + ((raw & 0xff) << 5));
    magic = 0x10000 - 0x62f7;

    for (i = 0; i < 4; i++) {
        packet = sprite_default_packet;
        packet.image = 0x10000 - 0x62f7;
        sprite_set_image_rect(&packet, packet.image, entry[0], entry[1], entry[2], entry[3]);
        packet.x = x;
        packet.y = (y + acc);
        acc += entry[3];
        packet.z = 2.5e2f;
        if (sel == 1) {
            packet.flags = 7;
        } else {
            packet.flags = 5;
        }
        SprToBuf(&packet);
        entry += 4;
    }
}

typedef struct { s32 a[4]; } HorizontalBarOffsets;

static const u32 sels_horizontal_bar_x_offsets[4] = {
    0x0000001DU, 0x000000EEU, 0x0000014AU, 0x0000021BU
};

void sels_disp_horizontal_bar(s32 x, s32 y) {
    HorizontalBarOffsets offs;
    FontDrawPacket pkt;
    s32 i;

    offs = *(HorizontalBarOffsets *)sels_horizontal_bar_x_offsets;
    for (i = 0; i < 6; i++) {
        pkt = sprite_default_packet;
        pkt.image = 0x9D03;
        sprite_set_image_rect(&pkt, pkt.image, 0, 0, 8, 96);
        pkt.x = (x + i * 96);
        pkt.y = y;
        pkt.z = 200.0f;
        pkt.rotation_z = -0x4000;
        pkt.flags = 0x100000;
        SprToBuf(&pkt);
    }
    for (i = 0; i < 4; i++) {
        pkt = sprite_default_packet;
        pkt.image = 0x9D03;
        sprite_set_image_rect(&pkt, pkt.image, 0, 96, 8, 12);
        pkt.x = (x + offs.a[i] - 85);
        pkt.y = y;
        pkt.z = 180.0f;
        pkt.rotation_z = -0x4000;
        pkt.flags = 0x100000;
        SprToBuf(&pkt);
    }
}

typedef struct {
    s16 v[9];
} ClaspXPositions;


static const u16 sels_bottom_clasp_x_positions[10] = {
    0x000FU, 0x007DU, 0x00B2U, 0x0120U, 0x0156U, 0x01C4U, 0x01FCU, 0x0253U, 0x0268U, 0x0000U
};

void sels_disp_bottom_clasps(void) {
    ClaspXPositions x_positions;
    FontDrawPacket packet;
    u32 i;

    x_positions = *(ClaspXPositions *)sels_bottom_clasp_x_positions;

    for (i = 0; i < 9; i++) {
        packet = sprite_default_packet;
        packet.image = (0x10000 - 26096);
        packet.x = x_positions.v[i];
        packet.y = 454.0f;
        packet.z = 141.0f;
        SprToBuf(&packet);
    }
}

void sels_disp_bar_crosses_2p(void) {
    FontDrawPacket packet;
    s16 result;

    packet = sprite_default_packet;
    packet.image = (0x10000 - 0x6300);
    result = bitmap_get_image_height(packet.image);
    sprite_set_image_rect(&packet, packet.image, 0, 0, 0x14, result);
    packet.x = 25.0f;
    packet.y = 257.0f;
    packet.z = 1.8e2f;
    packet.flags = 10;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = (0x10000 - 0x6300);
    result = bitmap_get_image_height(packet.image);
    sprite_set_image_rect(&packet, packet.image, 0x32, 0, 0x12, result);
    packet.x = 615.0f;
    packet.y = 257.0f;
    packet.z = 1.8e2f;
    packet.flags = 10;
    SprToBuf(&packet);
}


void sels_disp_bar_crosses_4p(void) {
    FontDrawPacket local;
    s16 result;

    local = sprite_default_packet;
    local.image = 0x9d00;
    result = bitmap_get_image_height(0x9d00);
    sprite_set_image_rect(&local, local.image, 0, 0, 0x14, result);
    local.x = 25.0f;
    local.y = 257.0f;
    local.z = 1.8e2f;
    local.flags = 10;
    SprToBuf(&local);

    local = sprite_default_packet;
    local.image = 0x9d00;
    result = bitmap_get_image_height(0x9d00);
    sprite_set_image_rect(&local, local.image, 0x14, 0, 0x1c, result);
    local.x = 3.2e2f;
    local.y = 257.0f;
    local.z = 1.8e2f;
    local.flags = 10;
    SprToBuf(&local);

    local = sprite_default_packet;
    local.image = 0x9d00;
    result = bitmap_get_image_height(0x9d00);
    sprite_set_image_rect(&local, local.image, 0x32, 0, 0x12, result);
    local.x = 615.0f;
    local.y = 257.0f;
    local.z = 1.8e2f;
    local.flags = 10;
    SprToBuf(&local);
}

void SelS_DispPolygonBG(void *context) {
    sels_disp_polygon_bg_common((intptr_t)context, 0);
}

void sels_disp_polygon_bg_reduced(void *context) {
    sels_disp_polygon_bg_common((intptr_t)context, 1);
}


/* REVIEW NOTE: only pos and target are used here. The type is inferred from the game's 0x24-byte
 * camera record (free_camera, customize_view_camera, pilotpoint_camera): camera_setup_view_mtx passes the
 * vectors at 4 and 0x10 and the s16 at 0x20 to mathutil_mtxA_from_view_look_at_roll, and set_perspective takes the angle at
 * 0x1C as its field of view. */
typedef struct {
    u32 flags;
    SelVec3 pos;
    SelVec3 target;
    f32 fov;
    s16 roll;
} SelCamera;
static const SelVec3 sels_polygon_bg_camera_pos = {0.0f, -0.6f, -10.0f};

static const SelVec3 sels_polygon_bg_camera_target = {0.0f, -1.2f, 0.0f};

static const GXColor sels_polygon_bg_corner_color_0 = {0x16, 0x18, 0x46, 0xFF};

static const GXColor sels_polygon_bg_corner_color_1 = {0x16, 0x18, 0x46, 0xFF};

static const GXColor sels_polygon_bg_corner_color_2 = {0x16, 0x18, 0x46, 0xFF};

static const GXColor sels_polygon_bg_corner_color_3 = {0x16, 0x18, 0x46, 0xFF};

void sels_disp_polygon_bg_common(intptr_t draw_corners, s32 reduced) {
    struct ModelCenterView {
        u8 pad_0[0x8];
        SelVec3 center;
    };
    AvModelArchive **models;
    struct ModelCenterView *model_1;
    u32 tex_frame;
    struct ModelCenterView *model_2;
    f32 cam_pos_y;
    f32 cam_pos_z;
    struct ModelCenterView *model_0;
    f32 spacing;
    f32 period2;
    f32 step2;
    f32 limit3;
    f32 period3;
    f32 v14b;
    f32 period;
    f32 count;
    s32 period_frames;
    s32 i;
    f32 scratch_z;
    u32 frame;
    f32 base_z;
    struct ModelCenterView *model_3;
    s32 period2_frames;
    f32 phase;
    u32 frame2;
    f32 base_z2;
    struct ModelCenterView *model_4;
    s32 period3_frames;
    u32 image_a;
    u32 flags;
    u32 image_b;
    u32 image_c;
    u32 image_d;
    FontDrawPacket packet;
    SelCamera camera;
    f32 tex_mtx[3][4];
    f32 model_pos[3];
    f32 model_scale[3];
    u32 model_center[3];
    f32 old_fovy;
    f32 old_aspect;
    f32 old_near;
    f32 old_far;
#define camera_pos (&camera.pos)
#define camera_target (&camera.target)
    /* frame */
    f32 aspect;
    s32 is_wide;
    camera.pos = sels_polygon_bg_camera_pos;
    camera.target = sels_polygon_bg_camera_target;
    mathutil_mtxA_from_view_look_at_roll((SelVec3 *)camera_pos, (SelVec3 *)camera_target, 0);
    mathutil_mtxA_to_mtxB();
    av_material_set_light_mask(0);
    get_perspective(&old_fovy, &old_aspect, &old_near, &old_far);
    set_perspective(55.0f, 1.3333334f, 0.1f, 9.0e4f);
    objput_set_z_mode(0, 7, 0);
    models = scene_models;
    model_pos[0] = 0.0f;
    model_pos[1] = 0.3f;
    model_pos[2] = 8.0e1f;
    model_scale[0] = model_scale[1] = model_scale[2] = 0.2f;
    model_1 = (struct ModelCenterView *)models[SCENE_MODELS_SEL]->entries[1].model;
    *(SelVec3 *)model_center = model_1->center;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(model_pos);
    mathutil_mtxA_scale(model_scale);
    mathutil_mtxA_translate_neg(model_center);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(1.0f);
    tex_frame = game_frame_count;
    mathutil_mtxA_from_translate_xyz((tex_frame % -3000) / -3.0e3f, (tex_frame % 4000) / 4.0e3f, 0.0f);
    mathutil_mtxA_to_mtx(tex_mtx);
    av_material_set_tex_mtx(0, tex_mtx);
    objput_draw_model_immediate(models[SCENE_MODELS_SEL]->entries[1].model);
    model_pos[0] = 0.0f;
    model_pos[1] = 0.3f;
    model_pos[2] = 8.0e1f;
    model_scale[0] = model_scale[1] = model_scale[2] = 0.18f;
    model_2 = (struct ModelCenterView *)models[SCENE_MODELS_SEL]->entries[2].model;
    *(SelVec3 *)model_center = model_2->center;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(model_pos);
    mathutil_mtxA_scale(model_scale);
    mathutil_mtxA_translate_neg(model_center);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(1.0f);
    objput_draw_model_immediate(models[SCENE_MODELS_SEL]->entries[2].model);
    cam_pos_y = 0.2f;
    cam_pos_z = -25.0f;
    camera.pos.y = cam_pos_y;
    camera.pos.z = cam_pos_z;
    camera.target.y = -1.2f;
    mathutil_mtxA_from_view_look_at_roll((SelVec3 *)camera_pos, (SelVec3 *)camera_target, 0);
    mathutil_mtxA_to_mtxB();
    aspect = get_aspect_ratio();
    set_perspective(3.0e1f, aspect, 0.1f, 9.0e4f);
    model_pos[0] = 0.0f;
    model_pos[1] = 0.06f;
    model_scale[1] = model_scale[0] = 0.16f;
    model_scale[2] = 0.1f;
    model_0 = (struct ModelCenterView *)models[SCENE_MODELS_SEL]->entries[0].model;
    *(SelVec3 *)model_center = model_0->center;
    if (reduced != 0) {
    count = 6.0f;
    } else {
    count = 2.0e1f;
    }
    period = 53.333332f;
    period_frames = period;
    spacing = 4.0f;
    i = 0;
    while ((f32)i < count) {
    frame = game_frame_count;
    scratch_z = (i - 5);
    base_z = scratch_z * spacing;
    scratch_z = (frame % period_frames);
    scratch_z = scratch_z / period;
    scratch_z = spacing * scratch_z;
    scratch_z = base_z - scratch_z;
    model_pos[2] = scratch_z;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(model_pos);
    mathutil_mtxA_scale(model_scale);
    mathutil_mtxA_translate_neg(model_center);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(0.25f);
    objput_draw_model_immediate(models[SCENE_MODELS_SEL]->entries[0].model);
    i++;
    }
    {
    model_pos[0] = 4.2f;
    model_pos[1] = 1.8f;
    model_scale[2] = model_scale[1] = model_scale[0] = 0.2f;
    model_3 = (struct ModelCenterView *)models[SCENE_MODELS_SEL]->entries[3].model;
    *(SelVec3 *)model_center = model_3->center;
    count = reduced ? 8.0f : 25.0f;
    period2 = 64.0f;
    period2_frames = period2;
    step2 = 3.2f;
    for (i = 0; (f32)i < count; i++) {
    frame2 = game_frame_count;
    base_z2 = (i - 5) * step2;
    phase = (frame2 % period2_frames) / period2;
    model_pos[2] = base_z2 - (step2 * phase);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(model_pos);
    mathutil_mtxA_scale(model_scale);
    mathutil_mtxA_translate_neg(model_center);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(0.25f);
    objput_draw_model_immediate(models[SCENE_MODELS_SEL]->entries[3].model);
    model_pos[0] = -model_pos[0];
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(model_pos);
    mathutil_mtxA_scale(model_scale);
    mathutil_mtxA_translate_neg(model_center);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(0.25f);
    objput_draw_model_immediate(models[SCENE_MODELS_SEL]->entries[3].model);
    model_pos[1] = -model_pos[1];
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(model_pos);
    mathutil_mtxA_scale(model_scale);
    mathutil_mtxA_translate_neg(model_center);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(0.25f);
    objput_draw_model_immediate(models[SCENE_MODELS_SEL]->entries[3].model);
    model_pos[0] = -model_pos[0];
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(model_pos);
    mathutil_mtxA_scale(model_scale);
    mathutil_mtxA_translate_neg(model_center);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(0.25f);
    objput_draw_model_immediate(models[SCENE_MODELS_SEL]->entries[3].model);
    }
    model_pos[0] = 0.0f;
    model_pos[1] = -0.14f;
    model_scale[0] = 0.56f;
    model_scale[1] = 0.4f;
    model_scale[2] = 0.5f;
    model_4 = (struct ModelCenterView *)models[SCENE_MODELS_SEL]->entries[4].model;
    *(SelVec3 *)model_center = model_4->center;
    limit3 = reduced ? 0.0f : 2.0e1f;
    period3 = 160.0f;
    period3_frames = period3;
    v14b = 4.0f;
    i = 0;
    while (i < limit3) {
    model_pos[2] = (i - 5) * pow(v14b, 1.5) - ((game_frame_count % period3_frames) / period3) * pow(v14b, 1.5);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(model_pos);
    mathutil_mtxA_scale(model_scale);
    mathutil_mtxA_translate_neg(model_center);
    gxutil_load_pos_nrm_mtxA();
    objput_set_alpha(0.25f);
    objput_draw_model_immediate(models[SCENE_MODELS_SEL]->entries[4].model);
    i++;
    }
    }
    objput_set_z_mode(1, 3, 1);
    set_perspective(old_fovy, old_aspect, old_near, old_far);
    if (draw_corners != 0) {
    packet = sprite_default_packet;
    packet.x = 3.2e2f;
    image_a = (0x10000 - 26085);
    flags = (0x100000 + 7);
    packet.image = image_a;
    packet.y = 44.0f;
    packet.z = 4.0e2f;
    packet.flags = flags;
    packet.color = sels_polygon_bg_corner_color_0;
    packet.alpha = 0.5f;
    sprite_draw_now( (void *)((FontDrawPacket *)&packet));
    packet = sprite_default_packet;
    image_b = (0x10000 - 26085);
    packet.image = image_b;
    packet.x = 3.2e2f;
    packet.y = 44.0f;
    packet.z = 4.0e2f;
    packet.flags = 0x180000;
    packet.color = sels_polygon_bg_corner_color_1;
    packet.alpha = 0.5f;
    sprite_draw_now( (void *)((FontDrawPacket *)&packet));
    packet = sprite_default_packet;
    image_c = (0x10000 - 26085);
    packet.image = image_c;
    packet.x = 3.2e2f;
    packet.y = 388.0f;
    packet.z = 4.0e2f;
    packet.flags = 7;
    packet.color = sels_polygon_bg_corner_color_2;
    packet.alpha = 0.5f;
    sprite_draw_now( (void *)((FontDrawPacket *)&packet));
    packet = sprite_default_packet;
    image_d = (0x10000 - 26085);
    packet.image = image_d;
    packet.x = 3.2e2f;
    packet.y = 388.0f;
    packet.z = 4.0e2f;
    packet.flags = 0x80000;
    packet.color = sels_polygon_bg_corner_color_3;
    packet.alpha = 0.5f;
    sprite_draw_now( (void *)((FontDrawPacket *)&packet));
    }
    is_wide = ((s32)screen_is_wide());
    if ((s8)is_wide != 0) {
    sprite_clear_wide_anchor();
    /* full-screen image stretched to 640x480 */
    packet = sprite_default_packet;
    packet.image = 18;
    packet.scale_x *= 6.4e2f / bitmap_get_image_width(18);
    packet.scale_y *= 4.8e2f / bitmap_get_image_height(18);
    packet.alpha = 0.4f;
    packet.color.r = 34;
    packet.color.g = 34;
    packet.color.b = 98;
    packet.z = 9999.0f;
    sprite_draw_now( (void *)(FontDrawPacket *)(&packet));
    sprite_set_wide_anchor(320);
    }
}
#undef camera_pos
#undef camera_target

void sels_disp_machine_config_title(void) {
    FontDrawPacket params;

    params = sprite_default_packet;
    params.image = 0x9a14;
    params.x = 167.0f;
    params.y = 38.0f;
    params.z = 9.0e1f;
    params.flags = 10;
    SprToBuf(&params);
}


void SelS_DispSpriteBG(void) {
	FontDrawPacket p;

	p = sprite_default_packet;
	p.image = 0x10000 - 0x65FC;
	p.x = 0.0f;
	p.y = 0.0f;
	p.z = 1.0e2f;
	SprToBuf(&p);

	p = sprite_default_packet;
	p.image = 0x10000 - 0x65FB;
	p.x = 3.2e2f;
	p.y = 0.0f;
	p.z = 1.2e2f;
	SprToBuf(&p);

	p = sprite_default_packet;
	p.image = 0x10000 - 0x65FF;
	p.x = 0.0f;
	p.y = 436.0f;
	p.z = 3.0e2f;
	SprToBuf(&p);

	if ((s8)screen_is_wide() != 0) {
		p = sprite_default_packet;
		p.image = 0x10000 - 0x65FA;
		sprite_set_image_rect(&p, p.image, 0, 0,
			((((u32)bitmap_get_image_width(p.image)) >> 1) & 0x7FFF),
			bitmap_get_image_height(p.image));
		p.x = -107.0f;
		p.y = 0.0f;
		p.z = 121.0f;
		SprToBuf(&p);

		p = sprite_default_packet;
		p.image = 0x10000 - 0x65FA;
		sprite_set_image_rect(&p, p.image,
			((((u32)bitmap_get_image_width(p.image)) >> 1) & 0x7FFF), 0,
			((((u32)bitmap_get_image_width(p.image)) >> 1) & 0x7FFF),
			bitmap_get_image_height(p.image));
		p.x = 747.0f;
		p.y = 0.0f;
		p.z = 122.0f;
		p.flags = 7;
		SprToBuf(&p);

		p = sprite_default_packet;
		p.image = 0x10000 - 0x65FD;
		sprite_set_image_rect(&p, p.image, 0, 0,
			((((u32)bitmap_get_image_width(p.image)) >> 1) & 0x7FFF),
			bitmap_get_image_height(p.image));
		p.x = -107.0f;
		p.y = 421.0f;
		p.z = 302.0f;
		p.scale_y *= 0.98f;
		SprToBuf(&p);

		p = sprite_default_packet;
		p.image = 0x10000 - 0x65FD;
		sprite_set_image_rect(&p, p.image,
			((((u32)bitmap_get_image_width(p.image)) >> 1) & 0x7FFF), 0,
			((((u32)bitmap_get_image_width(p.image)) >> 1) & 0x7FFF),
			bitmap_get_image_height(p.image));
		p.x = 747.0f;
		p.y = 421.0f;
		p.z = 302.0f;
		p.scale_y *= 0.98f;
		p.flags = 7;
		SprToBuf(&p);
	}
}


void sels_disp_bottom_frame_1p(s32 draw_side_images, s32 alternate, s32 wide_sides, f32 farg0) {
    FontDrawPacket packet;
    s16 size;
    s16 height;

    packet = sprite_default_packet;
    packet.image = (alternate != 0) ? 0x9E03 : 0x9B00;
    packet.x = 0.0f;
    packet.y = 298.0f;
    packet.z = 94.0f;
    SprToBuf(&packet);
    if (draw_side_images != 0) {
        packet = sprite_default_packet;
        packet.image = 0x9C02;
        packet.x = ((s8)screen_is_wide() ? 0x48 : 0x58);
        packet.y = 366.0f;
        packet.z = 65.0f;
        packet.flags = 0xA;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x9C03;
        packet.x = 6.4e2f - ((s8)screen_is_wide() ? 0x48 : 0x58);
        packet.y = 366.0f;
        packet.z = 65.0f;
        packet.flags = 0xA;
        SprToBuf(&packet);
        if (farg0 < 0.5f) {
            packet = sprite_default_packet;
            packet.image = 0x9C00;
            packet.x = (((s8)screen_is_wide() ? 0x48 : 0x58) - 0x39);
            packet.y = 366.0f;
            packet.z = 75.0f;
            packet.flags = 9;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9C01;
            packet.x = (((s8)screen_is_wide() ? 0x48 : 0x58) + 0x3A);
            packet.y = 366.0f;
            packet.z = 76.0f;
            packet.flags = 0xB;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9C00;
            packet.x = 27.0f +
                       ((6.4e2f - ((s8)screen_is_wide() ? 0x48 : 0x58)) -
                        84.0f);
            packet.y = 366.0f;
            packet.z = 75.0f;
            packet.flags = 9;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9C01;
            packet.x = 142.0f +
                       ((6.4e2f - ((s8)screen_is_wide() ? 0x48 : 0x58)) -
                        84.0f);
            packet.y = 366.0f;
            packet.z = 76.0f;
            packet.flags = 0xB;
            SprToBuf(&packet);
        }
    }
    if ((s8)screen_is_wide() != 0) {
        if (wide_sides != 0) {
            packet = sprite_default_packet;
            packet.image = 0x9B02;
            size = bitmap_get_image_height(0x9B02);
            sprite_set_image_rect(&packet, packet.image, 0, 0, (bitmap_get_image_width(packet.image) >> 1) & 0x7FFF, size);
            packet.x = -107.0f;
            packet.y = 309.0f;
            packet.z = 78.0f;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9B02;
            sprite_set_image_rect(&packet, packet.image, 0, 0, 0xA, bitmap_get_image_height(0x9B02));
            packet.x = 0.0f;
            packet.y = 309.0f;
            packet.z = 78.0f;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9B02;
            height = bitmap_get_image_height(0x9B02);
            size = (bitmap_get_image_width(packet.image) >> 1) & 0x7FFF;
            sprite_set_image_rect(&packet, packet.image, (bitmap_get_image_width(packet.image) >> 1) & 0x7FFF, 0, size, height);
            packet.x = 747.0f;
            packet.y = 309.0f;
            packet.z = 78.0f;
            packet.flags = 7;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9B02;
            sprite_set_image_rect(&packet, packet.image, 0, 0, 0xA, bitmap_get_image_height(0x9B02));
            packet.x = 6.4e2f;
            packet.y = 309.0f;
            packet.z = 78.0f;
            packet.flags = 7;
            SprToBuf(&packet);
        }
{
    s32 i;
    s32 y;
        u32 src_y[6] = {0x0, 0x18, 0x18, 0x18, 0x18, 0x28};
        u32 src_heights[6] = {0x18, 0x10, 0x10, 0x10, 0x10, 0x20};
        y = 0x152;
        i = 0;
        for (; i < 6; i++) {
            packet = sprite_default_packet;
            packet.image = 0x9B01;
            sprite_set_image_rect(&packet, packet.image, 0, src_y[i], (bitmap_get_image_width(packet.image) >> 1) & 0x7FFF, src_heights[i]);
            packet.x = -107.0f;
            packet.y = y;
            packet.z = 2.2e2f;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9B01;
            sprite_set_image_rect(&packet, packet.image, (bitmap_get_image_width(packet.image) >> 1) & 0x7FFF, src_y[i], ((bitmap_get_image_width(packet.image) >> 1) & 0x7FFF), src_heights[i]);
            packet.x = 747.0f;
            packet.y = y;
            packet.z = 2.2e2f;
            packet.flags = 7;
            SprToBuf(&packet);
            y += src_heights[i];
        }
}
        sprite_set_wide_anchor(0x140);
    }
}

void sels_disp_car_name(s16 x, s16 y, u32 format, s16 index, s16 language, s16 slot, int unavailable, f32 scale_x, f32 scale_y) {
    sels_disp_car_name_z(x, y, format, index, scale_x, scale_y, language, slot, unavailable, 6.0f);
}

static const SelImageTable sels_car_name_by_parts_image_ids = {
    {0x00004A00U, 0x00005400U, 0x00003800U, 0x00003E00U, 0x00003700U, 0x00005500U, 0x00003000U, 0x00003500U, 0x00003A00U, 0x00004000U, 0x00004400U, 0x00005000U, 0x00003300U, 0x00002E00U, 0x00003100U, 0x00004F00U, 0x00003900U, 0x00003D00U, 0x00004C00U, 0x00003F00U, 0x00004800U, 0x00005200U, 0x00004500U, 0x00005300U, 0x00003C00U, 0x00005600U, 0x00004300U, 0x00004200U, 0x00003200U, 0x00002F00U, 0x00003400U, 0x00003600U, 0x00004D00U, 0x00004600U, 0x00004100U, 0x00005100U, 0x00004E00U, 0x00004700U, 0x00003B00U, 0x00004B00U, 0x00004900U}
};


/* The text alignment that goes with a sprite format (the packet flags), so that a label is anchored like the image
 * it stands beside. */
#define SET_TEXT_ALIGN(format)            \
    switch (format) {                     \
    case 5: font_set_align(0); break;         \
    case 9: font_set_align(8); break;         \
    case 13: font_set_align(0x10); break;     \
    case 6: font_set_align(1); break;         \
    case 10: font_set_align(9); break;        \
    case 14: font_set_align(0x11); break;     \
    case 7: font_set_align(2); break;         \
    case 11: font_set_align(0xA); break;      \
    case 15: font_set_align(0x12); break;     \
    }

void sels_disp_car_name_by_parts(s16 x, s16 y, int format, s16 index, f32 scale_x, f32 scale_y,
                 s16 unused, s16 body, s16 cockpit, s16 booster, f32 z) {
    char buf[32];
    FontDrawPacket packet;
    SelImageTable table;
    u32 image_index;

    table = sels_car_name_by_parts_image_ids;

    if (index >= 41 || index < 0) {
        font_reset();
        SET_TEXT_ALIGN(format);
        font_set_type(0x23);
        font_set_pos(x, y);
        font_set_z(z);
        font_set_scale(scale_x, scale_y);
        font_enable_uppercase();
        {
            font_printf_fit_width(168.0f * scale_x, "%s\n",
                       parts_get_car_name(body, cockpit, booster, buf, 0));
        }
    } else {
        packet = sprite_default_packet;
        if (index < 0) {
            image_index = 0;
        } else {
            image_index = ((u32)index > 40) ? 40 : index;
        }
        packet.image = table.image[image_index];
        packet.x = x;
        packet.y = y;
        packet.z = z;
        packet.scale_x = packet.scale_x * scale_x;
        packet.scale_y = packet.scale_y * scale_y;
        packet.flags = format;
        SprToBuf(&packet);
    }
}

void sels_disp_car_name_text(f32 scale, f32 scale_y, f32 z, s16 x, s16 y, u32 format, s16 index,
                 u32 unused, s16 body, s16 cockpit, s16 booster) {
    char parts_name[0x20];
    char car_name[0x40];
    char* str;

    font_reset();
    SET_TEXT_ALIGN(format);
    font_set_type(0x1c);
    font_set_pos(x, y);
    font_set_z(z);
    font_set_scale(scale, scale_y);
    font_enable_uppercase();

    if (index >= 0x29 || index < 0) {
        font_printf_fit_width((168.0f * scale), "%s\n", (str = parts_get_car_name(body, cockpit, booster, parts_name, 0)));
    } else {
        font_printf_fit_width((168.0f * scale), "%s\n", (str = car_get_name(index, 0, car_name)));
    }
}

static const SelImageTable sels_car_name_z_image_ids = {
    {0x00004A00U, 0x00005400U, 0x00003800U, 0x00003E00U, 0x00003700U, 0x00005500U, 0x00003000U, 0x00003500U, 0x00003A00U, 0x00004000U, 0x00004400U, 0x00005000U, 0x00003300U, 0x00002E00U, 0x00003100U, 0x00004F00U, 0x00003900U, 0x00003D00U, 0x00004C00U, 0x00003F00U, 0x00004800U, 0x00005200U, 0x00004500U, 0x00005300U, 0x00003C00U, 0x00005600U, 0x00004300U, 0x00004200U, 0x00003200U, 0x00002F00U, 0x00003400U, 0x00003600U, 0x00004D00U, 0x00004600U, 0x00004100U, 0x00005100U, 0x00004E00U, 0x00004700U, 0x00003B00U, 0x00004B00U, 0x00004900U}
};

void sels_disp_car_name_z(s16 x, s16 y, u32 format, s16 index, f32 scale_x, f32 scale_y,
                 s16 language, s16 slot, int unavailable, f32 z) {
    MachineRecord* entry;
    MachineRecord *base;
    char name[32];
    FontDrawPacket packet;
    SelImageTable images;
    s32 i;

    images = sels_car_name_z_image_ids;

    if (index < 0) return;
    if (unavailable != 0) return;

    if (index >= 0x29) {
        base = sels_get_machine_records();
        if (base == game_get_machine_records_ptr()) {
            entry = base + slot;
        } else {
            entry = base + (index - 0x29);
        }
        if (!(entry->flags & 0x40000000)) {
            index = entry->car;
            packet = sprite_default_packet;
            i = index < 0 ? 0 : ((u32)index > 40 ? 40 : index);
            packet.image = images.image[i];
            packet.x = x;
            packet.y = y;
            packet.z = z;
            packet.scale_x *= scale_x;
            packet.scale_y *= scale_y;
            packet.flags = format;
            SprToBuf(&packet);
        } else {
            font_reset();
            SET_TEXT_ALIGN(format);
            font_set_type(0x23);
            font_set_pos(x, y);
            font_set_z(z);
            font_set_scale(scale_x, scale_y);
            font_enable_uppercase();
            {
                font_printf_fit_width(168.0f * scale_x, "%s\n",
                           parts_get_car_name(entry->parts[0].id, entry->parts[1].id, entry->parts[2].id, name, language));
            }
        }
    } else {
        packet = sprite_default_packet;
        i = index < 0 ? 0 : ((u32)index > 40 ? 40 : index);
        packet.image = images.image[i];
        packet.x = x;
        packet.y = y;
        packet.z = z;
        packet.scale_x *= scale_x;
        packet.scale_y *= scale_y;
        packet.flags = format;
        SprToBuf(&packet);
    }
}

static const GXColor sels_car_name_color = {0xB7, 0xCE, 0xEA, 0xFF};

void sels_disp_car_name_translated(s16 x, s16 y, f32 scale_x, f32 scale_y, s32 align, s16 car, s16 language, s16 player, s32 unavailable) {
    char buf[32];
    MachineRecord *base;
    MachineRecord *entry;

#if VERSION == VERSION_PAL
    /* PAL shows the name in Japanese alone */
    if (language != 5) {
        return;
    }
#else
    if (language == 0) {
        return;
    }
#endif
    if (car < 0) {
        return;
    }
    font_reset();
    font_set_pos(x, y);
    font_set_scale(scale_x, scale_y);
    {

        font_set_color(sels_car_name_color);
    }
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(1.0f);
    font_set_z(50.0f);
    font_set_align(align);
    if (unavailable) {
        font_printf_fit_width(122.0f, "\077\077\077\077\077\n");
        return;
    }
    if (car >= 0x29) {
        base = sels_get_machine_records();
        if (base == game_get_machine_records_ptr()) {
            entry = &base[player];
        } else {
            entry = &base[car - 0x29];
        }
        if (!(entry->flags & 0x40000000)) {
            font_printf_fit_width(122.0f, "%s\n", car_get_name(entry->car, language, buf));
            return;
        }
        font_set_pos(x, y);
        font_enable_uppercase();
        font_printf_fit_width(122.0f, "%s\n", parts_get_car_name(entry->parts[0].id, entry->parts[1].id, entry->parts[2].id, buf, language));
        return;
    }
    font_printf_fit_width(122.0f, "%s\n", car_get_name(car, language, buf));
}

static const GXColor sels_car_weight_color = {0xF0, 0xF2, 0x00, 0xFF};

void sels_disp_car_weight(s16 player, s32 unavailable, s32 with_class) {
    FontDrawPacket packet;
    f32 metrics[4];
    GXColor color;
    s16 value;
    s16 index;
    MachineRecord *base;
    MachineRecord *record;
    s16 i;
    packet = sprite_default_packet;
    packet.image = 0x9A24;
    packet.x = 209.0f;
    packet.y = 399.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9A25;
    packet.x = 313.0f;
    packet.y = 399.0f;
    SprToBuf(&packet);
    font_reset();
    font_set_type(0x22);
    font_set_pos(265.0f, 399.0f);
    index = race_select.players[(s16)race_select.port].car;
    if (index >= 41) {
        base = sels_get_machine_records();
        if (base == game_get_machine_records_ptr()) {
            s32 slot = player;
            record = base + slot;
        } else {
            record = base + (index - 41);
        }
        if (record->flags & 0x40000000) {
            value = 0;
            for (i = 0; (u32)i < 3; i++) {
                parts_get_info(record->parts[i].id, metrics);
                value = value + metrics[1];
            }
        } else {
            value = machine_parameters.entries[record->car].weight;
        }
    } else {
        value = machine_parameters.entries[index].weight;
    }
    color = sels_car_weight_color;
    font_set_spacing(-5.0f, 0.0f);
    font_set_color(color);
    if (unavailable) {
        font_reset();
        font_set_scale(0.55f, 0.7f);
        font_set_spacing(-2.0f, 0.0f);
        font_set_z(5.0e1f);
        font_printf("\077\077\077\077");
    } else {
        font_printf("%4d", value);
    }
    if (with_class) {
        sels_disp_weight_class(0.1f, 11.0f, 1.0f, value, 0x8F, 0x197, 9, 0);
    }
}

void sels_disp_weight_class(f32 z, f32 size, f32 alpha, s32 weight, s32 x, s32 y,
                 s32 align, FontVertexCallback callback) {
    f32 value;
    char buffer[64];

    font_reset();
    font_enable_shadow();
    font_enable_flags(-2147483647 - 1);
    font_set_style(2);
    font_set_align((s8)align);
    font_set_pos(x, y);
    font_set_z(z);
    value = size / 24.0f;
    font_set_scale(value, value);
    if (callback != 0) {
        font_set_vertex_callback(callback);
    }
    font_set_alpha(alpha);
    switch (main_language) {
    case 5:
        break;
    case 0:
    default:
        font_set_space_scale(0.5f);
        font_set_scale(0.9f * size / 24.0f, value);
        break;
    }
    font_printf(sels_get_weight_class_text(weight, main_language, buffer));
}

#if VERSION == VERSION_PAL
/* sels_disp_weight_class with the text kept to a width (PAL only) */
void sels_disp_weight_class_fit(f32 z, f32 size, f32 width, f32 alpha, s32 weight, s32 x, s32 y,
                 s32 align, FontVertexCallback callback) {
    f32 value;
    char buffer[64];

    font_reset();
    font_enable_shadow();
    font_enable_flags(-2147483647 - 1);
    font_set_style(2);
    font_set_align((s8)align);
    font_set_pos(x, y);
    font_set_z(z);
    value = size / 24.0f;
    font_set_scale(value, value);
    if (callback != 0) {
        font_set_vertex_callback(callback);
    }
    font_set_alpha(alpha);
    switch (main_language) {
    case 5:
        break;
    case 0:
    default:
        font_set_space_scale(0.5f);
        font_set_scale(0.9f * size / 24.0f, value);
        break;
    }
    font_printf_fit_width(width, sels_get_weight_class_text(weight, main_language, buffer));
}
#endif


void sels_disp_car_ratings(s32 car, s16 player, s32 unavailable, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    FontDrawPacket packet;
    GXColor ratings_color;
    u8 body;
    u8 boost;
    u8 grip;
    f32 text_x;
    f32 cell_x;

    ratings_color = (GXColor){0xF0, 0xF2, 0x00, 0xFF};
    sels_get_car_ratings(car, &body, &boost, &grip, player);
    packet = sprite_default_packet;
    packet.x = farg0;
    packet.image = 0x9A20;
    packet.y = farg1;
    packet.z = 6.0f;
    packet.scale_x *= farg3;
    packet.scale_y *= farg4;
    SprToBuf((FontDrawPacket *)(&packet));
    if (unavailable != 0) {
        font_reset();
        font_set_scale(((0.7f) * farg3), ((0.7f) * farg4));
        font_set_z(5.0e1f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        font_set_color(ratings_color);
        text_x = farg0 + farg2 * farg3;
        font_set_pos(text_x, farg1 + farg4);
        font_printf("\077");
        font_set_pos(text_x, farg1 + 21.0f * farg4);
        font_printf("\077");
        font_set_pos(text_x, farg1 + 41.0f * farg4);
        font_printf("\077");
        return;
    }
    sprite_set_cell_grid((0U), (0U), (0x10U), (0x10U), (3U), (2U));
    packet = sprite_default_packet;
    cell_x = farg0 + farg2 * farg3;
    packet.x = cell_x;
    packet.image = 0x9A21;
    packet.y = farg1 + 2.0f * farg4;
    packet.z = 6.0f;
    packet.scale_x *= farg3;
    packet.scale_y *= farg4;
    packet.color = ratings_color;
    sprite_set_cell(&packet, 0x9A21, body % 3, body / 3);
    SprToBuf((FontDrawPacket *)(&packet));
    packet = sprite_default_packet;
    packet.x = cell_x;
    packet.image = 0x9A21;
    packet.y = farg1 + 22.0f * farg4;
    packet.z = 6.0f;
    packet.scale_x *= farg3;
    packet.scale_y *= farg4;
    packet.color = ratings_color;
    sprite_set_cell(&packet, 0x9A21, boost % 3, boost / 3);
    SprToBuf((FontDrawPacket *)(&packet));
    packet = sprite_default_packet;
    packet.x = cell_x;
    packet.image = 0x9A21;
    packet.y = farg1 + 42.0f * farg4;
    packet.z = 6.0f;
    packet.scale_x *= farg3;
    packet.scale_y *= farg4;
    packet.color = ratings_color;
    sprite_set_cell(&packet, 0x9A21, grip % 3, grip / 3);
    SprToBuf((FontDrawPacket *)(&packet));
}


void sels_disp_car_ratings_row(u32 x, u32 y, s16 car, s16 player) {
    FontDrawPacket packet;
    GXColor color = {0xF0, 0xF2, 0x00, 0xFF};
    u8 body;
    u8 boost;
    u8 grip;
    sels_get_car_ratings(car, &body, &boost, &grip, player);
    sprite_set_cell_grid(0, 0, 64, 20, 1, 3);
    packet = sprite_default_packet;
    packet.image = 0x9A20;
    packet.x = (s32)(x + 2);
    packet.y = (s32)y;
    packet.z = 6.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    packet.flags = 9;
    sprite_set_cell(&packet, 0x9A20, 0, 0);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9A20;
    packet.x = (s32)(x + 91);
    packet.y = (s32)y;
    packet.z = 6.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    packet.flags = 9;
    sprite_set_cell(&packet, 0x9A20, 0, 1);
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9A20;
    packet.x = (s32)(x + 179);
    packet.y = (s32)y;
    packet.z = 6.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    packet.flags = 9;
    sprite_set_cell(&packet, 0x9A20, 0, 2);
    SprToBuf(&packet);
    sprite_set_cell_grid(0, 0, 16, 16, 3, 2);
    packet = sprite_default_packet;
    packet.image = 0x9A21;
    packet.x = (s32)(x + 74);
    packet.y = (s32)y;
    packet.z = 6.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    packet.flags = 10;
    packet.color = color;
    sprite_set_cell(&packet, 0x9A21, (body % 3), (body / 3));
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9A21;
    packet.x = (s32)(x + 162);
    packet.y = (s32)y;
    packet.z = 6.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    packet.flags = 10;
    packet.color = color;
    sprite_set_cell(&packet, 0x9A21, (boost % 3), (boost / 3));
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9A21;
    packet.x = (s32)(x + 250);
    packet.y = (s32)y;
    packet.z = 6.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    packet.flags = 10;
    packet.color = color;
    sprite_set_cell(&packet, 0x9A21, (grip % 3), (grip / 3));
    SprToBuf(&packet);
}

/* LOST CODE (docs/LOST_CODE.md): the code that first used these three literals is gone; only their position
 * between sels_disp_car_ratings_row and sels_get_car_ratings shows that it existed.
 * STRIPPED-FUNCTION STAND-IN, not original code. Retail
 * creates these three literals here, between sels_disp_car_ratings_row and sels_get_car_ratings, but no code in .text loads
 * them from this position. The link strips this function (strip_allow.txt). */
static void sel_static_disp_stripped_scales(f32 *out) {
    out[0] = 0.87f;
    out[1] = 9.0f;
    out[2] = 0.65f;
}

void sels_get_car_ratings(int index, void* body, void* boost, void* grip, s16 player) {
    MachineRecord *entry;

    if ((s16)index >= 0x29) {
        entry = sels_get_machine_records();
        if (entry == game_get_machine_records_ptr()) {
            entry = entry + player;
        } else {
            entry = entry + ((s16)index - 0x29);
        }

        if (entry->flags & 0x40000000) {
            sels_get_custom_car_ratings(index, (u8*)body, (u8*)boost, (u8*)grip, player);
        } else {
            sels_get_stock_car_ratings(entry->car, (u8*)body, (u8*)boost, (u8*)grip, player);
        }
    } else {
        sels_get_stock_car_ratings(index, (u8*)body, (u8*)boost, (u8*)grip, player);
    }
}

// The table path takes the same selector as the custom path, but does not use it.
// Writes the indexed three-byte value, or the fallback value when the index is out of range.
void sels_get_stock_car_ratings(int index, u8* body, u8* boost, u8* grip, s16 player) {
    s16 car = index;

    if (car < 0x29) {
        u32* values = (u32*)sels_stock_car_ratings;

        *body = values[car * 3];
        *boost = values[car * 3 + 1];
        *grip = values[car * 3 + 2];
    } else {
        *boost = 2;
        *body = 2;
        *grip = 2;
    }
}

void sels_get_custom_car_ratings(s32 car, u8* body, u8* boost, u8* grip, s16 player) {
    MachineRecord *base;
    s16 i;
    int level;
    struct {
        u8 id_to_weight[8];
        s16 value;
    } info;

    base = sels_get_machine_records();
    if (base == game_get_machine_records_ptr()) {
        base += player;
    } else {
        base += ((s16)car - 0x29);
    }

    for (i = 0; i < 3u; i++) {
        parts_get_info(base->parts[i].id, &info);
        switch (info.value) {
        case 0: level = 1; break;
        case 1: level = 1; break;
        case 2: level = 2; break;
        case 3: level = 2; break;
        case 4: level = 3; break;
        case 5: level = 3; break;
        case 6: level = 4; break;
        case 7: level = 4; break;
        case 8: level = 5; break;
        case 9: level = 5; break;
        }
        switch (i) {
        case 0: *body = level; break;
        case 1: *grip = level; break;
        case 2: *boost = level; break;
        }
    }
}

void sels_disp_balance_bar_1p(s32 x, s32 y, s32 car, s32 slot) {
    sels_disp_balance_bar(0, x, y, car, slot);
}

void sels_disp_balance_bar_2p(s32 x, s32 y, s32 car, s32 slot) {
    sels_disp_balance_bar(1, x, y, car, slot);
}

void sels_disp_balance_bar_4p(s32 x, s32 y, s32 car, s32 slot) {
    sels_disp_balance_bar(2, x, y, car, slot);
}

typedef struct {
    u32 id;
    f32 y, bgX, bgY, w, h, x, barY, barH, leftX, rightX, textX, textY;
} PanelConfig;
typedef struct { PanelConfig a[3]; } PanelConfigs;
typedef struct { s32 a[6]; } PanelWidths;

static const PanelConfigs sels_balance_bar_layouts = {{
    {0x9B03, 0.0f, 16.0f, 12.0f, 246.0f, 143.0f, 0.0f, 159.0f, 147.0f, 15.0f, 245.0f, 0.0f, 0.0f},
    {0x9D01, 3.0f, 0.0f, -4.0f, 169.0f, 98.0f, -16.0f, 108.0f, 104.0f, 0.0f, 152.0f, -6.0f, -3.0f},
    {0x9D02, 0.0f, 0.0f, -7.0f, 139.0f, 88.0f, -16.0f, 95.0f, 95.0f, 0.0f, 122.0f, -1.0f, -16.0f},
}};

static const u32 sels_balance_bar_left_label_widths[6] = {
    0x00000043U, 0x00000043U, 0x00000043U, 0x00000043U, 0x00000043U, 0x0000001EU
};

static const u32 sels_balance_bar_right_label_widths[6] = {
    0x00000034U, 0x00000034U, 0x00000034U, 0x00000034U, 0x00000034U, 0x0000002BU
};

void sels_disp_balance_bar(u32 layout, s32 x, s32 y, u32 car, s32 player) {
    PanelConfigs table = sels_balance_bar_layouts;
    FontDrawPacket back;
    FontDrawPacket draw;
    PanelWidths left;
    PanelWidths right;
    PanelConfig *p = &table.a[layout];
    f32 pulse;
    f32 fade;
    s32 position;
    u8 value;
    back = sprite_default_packet;
    back.image = p->id;
    back.x = x;
    back.y = y + p->y;
    back.z = 8.0f;
    SprToBuf(&back);

    back = sprite_default_packet;
    back.image = 18;
    back.x = x + p->bgX;
    back.y = y + p->bgY;
    back.z = 6.0f;
    back.scale_x *= (p->w - 16.0f) / bitmap_get_image_width(18);
    back.scale_y *= p->h / bitmap_get_image_height(back.image);
    back.alpha = 0.0f;
    back.flags = 0x4000000;
    back.vertex_callback_param = player;
    back.vertex_callback = sels_accel_graph_vertex_callback;
    SprToBuf(&back);
    if (race_select.flags & 0x40000000) player = 0;
    if (sels_is_player_decided((s16)player)) {
        pulse = 0.0f;
    } else {
        pulse = 0.4f + ((0.6f * (1.0f + mathutil_sin((s32)((65536.0f * (game_frame_count % 60)) / 6.0e1f)))) / 2.0f);
    }
    value = race_select.balance[player];
    position = (x + p->x) + 16.0f * (100 - value) / 100.0f + (p->w - 2.0f) * value / 100.0f;
    draw = sprite_default_packet;
    draw.image = 0x9A0B;
    draw.x = position;
    draw.y = y + p->barY;
    draw.z = 5.0f;
    fade = 1.0f - (0.5f * pulse);
    draw.flags = 6;
    draw.alpha = fade;
    SprToBuf(&draw);
    if (position > 16.0f + (x + p->x)) {
        draw = sprite_default_packet;
        draw.image = 0x9A0C;
        draw.x = (position - 12);
        draw.y = y + p->barY;
        draw.z = 5.0f;
        draw.flags = 7;
        draw.alpha = pulse;
        SprToBuf(&draw);
    }
    if (position < p->w + (x + p->x) - 2.0f) {
        draw = sprite_default_packet;
        draw.image = 0x9A0C;
        draw.x = (position + 12);
        draw.y = y + p->barY;
        draw.z = 5.0f;
        draw.flags = 0x80005;
        draw.alpha = pulse;
        SprToBuf(&draw);
    }
    draw = sprite_default_packet;
    draw.image = 0x9A0D;
    draw.x = position;
    draw.y = y + p->barY;
    draw.z = 5.5f;
    draw.scale_y = p->barH / bitmap_get_image_height(draw.image);
    draw.flags = 14;
    draw.alpha = fade;
    SprToBuf(&draw);
    left = *(PanelWidths *)sels_balance_bar_left_label_widths;
    right = *(PanelWidths *)sels_balance_bar_right_label_widths;
    draw = sprite_default_packet;
    draw.image = 0x9A23;
    sprite_set_image_rect(&draw, 0x9A23, 0, 0, left.a[main_language], 20);
    draw.x = x + p->leftX;
    draw.y = y + p->barY;
    draw.z = 7.0f;
    draw.flags = 5;
    if (position < 16.0f + (x + p->x) + left.a[main_language]) draw.alpha = 0.4f;
    SprToBuf(&draw);
    draw = sprite_default_packet;
    draw.image = 0x9A23;
    sprite_set_image_rect(&draw, 0x9A23, (72 - right.a[main_language]), 20, right.a[main_language], 20);
    draw.x = x + p->rightX;
    draw.y = y + p->barY;
    draw.z = 7.0f;
    draw.flags = 7;
    if (position > p->w + (x + p->x) - 16.0f - right.a[main_language]) draw.alpha = 0.4f;
    SprToBuf(&draw);
    if ((s32)layout != 0) {
        font_reset();
        font_set_type(4);
        font_set_spacing(-4.0f, 0.0f);
        font_set_pos(x + p->textX, y + p->textY);
        font_print((char *)sels_str_balance_color_ok);
    }
}

void sels_disp_message_bar(void* message) {
    sels_disp_message_bar_sized((const char *)message, race_select.flags & 0x40000000);
}

void sels_disp_message_bar_full(void* message) {
    sels_disp_message_bar_sized((const char *)message, 0);
}

/* the sizes of the bar: PAL has its own */
#if VERSION == VERSION_PAL
#define BAR_LEFT 308.0f
#define BAR_HEIGHT 18.0f
#define BAR_END_WIDTH 2.0e1f
#else
#define BAR_LEFT 312.0f
#define BAR_HEIGHT 16.0f
#define BAR_END_WIDTH 16.0f
#endif


static const GXColor sels_message_bar_wide_ends_color = {0x00, 0x00, 0x00, 0xFF};

static const GXColor sels_message_bar_wide_right_color = {0x00, 0x00, 0x00, 0xFF};

static const GXColor sels_message_bar_wide_left_color = {0x00, 0x00, 0x00, 0xFF};

static const GXColor sels_message_bar_ends_color = {0x00, 0x00, 0x00, 0xFF};

static const GXColor sels_message_bar_right_color = {0x00, 0x00, 0x00, 0xFF};

void sels_disp_message_bar_sized(const char *message, s32 ac_mode) {
    FontDrawPacket p;
    s32 right;
    f32 scroll_period;
    f32 scroll_offset;
    f32 left = BAR_LEFT;
    f32 top = 27.0f;
    f32 height = BAR_HEIGHT;

    right = (screen_is_wide() != 0 ? 747.0f : 6.4e2f);
    font_reset();
    font_set_z(1.1e2f);
#if VERSION == VERSION_PAL
    font_set_scale(0.8333333f, 0.75f);
#else
    font_set_scale(0.6666667f, 0.6666667f);
#endif
    font_set_clip_enabled(1);
    font_set_clip_rect(left, top, (s16)right - left, height);
    if ((s32)main_language != 5) {
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
    }
    scroll_period = font_get_max_width(message);
#if VERSION == VERSION_PAL
    scroll_period += 1.0e2f;
#else
    if ((s32)main_language != 5 && scroll_period > 2.0e2f) {
        font_set_scale(0.53333336f, 0.6666667f);
        scroll_period = font_get_max_width(message);
    }
    scroll_period += 8.0e1f;
#endif
    scroll_offset = (game_frame_count % (s32)scroll_period);
    if (screen_is_wide() != 0) {
        font_set_pos((328.0f + (4.0f * scroll_period)) - scroll_offset, 27.0f);
        font_print((const char *)message);
        font_set_pos((328.0f + (3.0f * scroll_period)) - scroll_offset, 27.0f);
        font_print((const char *)message);
    }
    font_set_pos((328.0f + (2.0f * scroll_period)) - scroll_offset, 27.0f);
    font_print((const char *)message);
    font_set_pos((328.0f + scroll_period) - scroll_offset, 27.0f);
    font_print((const char *)message);
    font_set_pos(328.0f - scroll_offset, 27.0f);
    font_print((const char *)message);
    font_set_pos((328.0f - scroll_period) - scroll_offset, 27.0f);
    font_print((const char *)message);
    font_set_clip_enabled(0);
    if (screen_is_wide() != 0) {
        p = sprite_default_packet;
        p.image = 5;
        p.x = 3.2e2f;
        p.y = 27.0f;
        p.color = sels_message_bar_wide_ends_color;
        p.scale_x = p.scale_x * (BAR_END_WIDTH / bitmap_get_image_width(5));
        p.scale_y = p.scale_y * (BAR_HEIGHT / bitmap_get_image_height(p.image));
        p.z = 9.0e1f;
        p.flags = 0x80000;
        SprToBuf(&p);
        p.x = 715.0f;
        p.flags = 0;
        SprToBuf(&p);

        p = sprite_default_packet;
        p.image = 18;
        p.x = (s16)right;
        p.y = 27.0f;
        p.z = 9.0e1f;
        p.color = sels_message_bar_wide_right_color;
        p.scale_x = p.scale_x * (16.0f / bitmap_get_image_height(18));
        p.scale_y = p.scale_y * (BAR_HEIGHT / bitmap_get_image_height(p.image));
        p.flags = 7;
        SprToBuf(&p);

        p = sprite_default_packet;
        p.image = 18;
        p.x = -106.0f;
        p.y = 27.0f;
        p.z = 9.0e1f;
        p.color = sels_message_bar_wide_left_color;
        p.scale_x = p.scale_x * (1.2e2f / bitmap_get_image_height(18));
        p.scale_y = p.scale_y * (BAR_HEIGHT / bitmap_get_image_height(p.image));
        SprToBuf(&p);
    } else {
        p = sprite_default_packet;
        p.image = 5;
        p.x = 3.2e2f;
        p.y = 27.0f;
        p.color = sels_message_bar_ends_color;
        p.scale_x = p.scale_x * (BAR_END_WIDTH / bitmap_get_image_width(5));
        p.scale_y = p.scale_y * (BAR_HEIGHT / bitmap_get_image_height(p.image));
        p.z = 9.0e1f;
        p.flags = 0x80000;
        SprToBuf(&p);
        p.x = (ac_mode != 0 ? 520 : 616);
        p.flags = 0;
        SprToBuf(&p);

        p = sprite_default_packet;
        p.image = 18;
        p.x = 6.4e2f;
        p.y = 27.0f;
        p.z = 9.0e1f;
        p.color = sels_message_bar_right_color;
        if (race_select.flags & 0x40000000) {
            p.scale_x = p.scale_x * (16.0f / bitmap_get_image_height(18));
        }
        p.scale_y = p.scale_y * (BAR_HEIGHT / bitmap_get_image_height(p.image));
        p.flags = 7;
        SprToBuf(&p);
    }
}

/* An image id for this version: Japan lacks one image of these groups, so the later ids are one lower. */
#define SEL_IMAGE(id) VERSION_SELECT(id, id, (id) - 1)
/* An offset into this file's .data from its button names on: the text before them differs in size. */
#define SEL_TEXT(offset) ((offset) + VERSION_SELECT(0, 0x578, -0x90))


void sels_disp_player_window_2p(s32 x, s32 y, s32 idx) {
    const char *data;
    s32 py;
    s16 car;
    u8 order;
    s16 w;
    FontDrawPacket pkt;

    data = (const char *)&sels_str_non;
    car = race_select.players[idx].car;
    order = sels_get_player_order(idx);

    pkt = sprite_default_packet;
    pkt.image = SEL_IMAGE(0x9D0C);
    w = bitmap_get_image_height(SEL_IMAGE(0x9D0C));
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 285, w);
    pkt.x = x;
    pkt.y = y;
    pkt.z = 1.0e2f;
    SprToBuf(&pkt);

    sprite_set_cell_grid(0, 0, 24, 20, 2, 2);
    pkt = sprite_default_packet;
    pkt.image = SEL_IMAGE(0x9D0B);
    pkt.x = x + 18;
    pkt.y = y + 18;
    pkt.z = 80.0f;
    pkt.flags = 10;
    sprite_set_cell(&pkt, pkt.image, (order % 2), (order / 2));
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x9D08;
    pkt.x = x + 7;
    pkt.y = y + 33;
    pkt.z = 8.0e1f;
    SprToBuf(&pkt);

    {
        f32 scale = 0.87f;
        sels_disp_car_name_z(x + 36, y + 18, 9, car, scale, scale, 0, idx, 0, 6.0f);
    }
    sels_disp_car_ratings_row(x + 16, y + 42, car, idx);
    sels_disp_pilot_name(x + 467, y + 129, 1, car, 0, 0.6f, 0.64f);
    sels_disp_pilot_name_japanese(x + 467, y + 148, 0.6f, 0.6f, 1, car, main_language, 0);

    font_reset();
    font_set_align(10);
    font_set_type(4);
    font_set_spacing(-4.0f, 0.0f);
    font_set_z(1.0f);
    font_set_pos(613.0f, py = order * 201 + 242);
    font_print(data + SEL_TEXT(0xBA8));
    font_reset();
    font_set_align(10);
    font_set_z(1.0f);
    font_set_scale(0.75f, 0.75f);
    font_set_pos(519.0f, py);
    font_print(data + SEL_TEXT(0xBB8));
    font_set_z(1.0f);
    font_set_pos(591.0f, py);
    font_print(data + SEL_TEXT(0xBC0));
}


void sels_disp_player_window_4p(s32 x, s32 y, s32 idx) {
    const char *data = (const char *)&sels_str_non;
    u8 t;
    s32 tx;
    s32 col;
    s32 tc;
    s32 row;
    s32 ty;
    s16 v;
    FontDrawPacket p;

    v = race_select.players[idx].car;
    t = sels_get_player_order(idx);

    p = sprite_default_packet;
    tc = t;
    p.image = SEL_IMAGE(0x9D0C);
    p.x = x;
    p.y = y;
    p.z = 100 - tc;
    SprToBuf(&p);
    sprite_set_cell_grid(0, 0, 24, 20, 2, 2);

    p = sprite_default_packet;
    p.image = SEL_IMAGE(0x9D0B);
    p.x = x + 18;
    p.y = y + 18;
    p.z = 8.0e1f;
    p.flags = 10;
    col = tc % 2;
    row = t / 2;
    sprite_set_cell(&p, SEL_IMAGE(0x9D0B), col, row);
    SprToBuf(&p);

    p = sprite_default_packet;
    p.image = 0x9D08;
    p.x = x + 7;
    p.y = y + 33;
    p.z = 8.0e1f;
    SprToBuf(&p);

    sels_disp_car_name_z(x + 36, y + 18, 9, v, 0.87f, 0.87f, 0, idx, 0, 6.0f);
    sels_disp_car_ratings_row(x + 16, y + 42, v, idx);

    font_reset();
    font_set_align(10);
    font_set_type(4);
    font_set_spacing(-4.0f, 0.0f);
    font_set_z(1.0e1f);
    tx = col * 301;
    font_set_pos(tx + 312, ty = row * 201 + 242);
    font_print(data + SEL_TEXT(0xBA8));

    font_reset();
    font_set_align(10);
    font_set_z(1.0f);
    font_set_scale(0.75f, 0.75f);
    font_set_pos(tx + 218, ty);
    font_print(data + SEL_TEXT(0xBB8));
    font_set_z(1.0f);
    font_set_pos(tx + 290, ty);
    font_print(data + SEL_TEXT(0xBC0));
}

void sels_disp_empty_window(u32 x, u32 y) {
    f32 pos_x;
    u32 image;
    f32 pos_y;
    FontDrawPacket packet;
    /* frame */
    packet = sprite_default_packet;
    pos_x = (s32)x;
    image = VERSION_SELECT(0x9D0A, 0x9D0A, 0x9D11);
    packet.image = image;
    pos_y = (s32)y;
    packet.x = pos_x;
    packet.y = pos_y;
    packet.z = 3.0e2f;
    SprToBuf((FontDrawPacket *)&packet);
}

void sels_accel_graph_vertex_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    RaceSelect *base;
    u8 *ptr;
    s32 index;
    s32 car;
    f32 value;

    index = packet->vertex_callback_param;
    base = &race_select;
    ptr = (u8 *)base + 0x9F;
    value = ptr[index] / 1.0e2f;
    car = base->players[index].car;

    if (base->flags & 0x40000000) {
        if ((u8)link_is_off() == 0) {
            s8 a;
            s8 b;

            link_get_player_car(0, (u8 *)(&a), &b);
            car = a;
            value = ptr[0] / 1.0e2f;
        }
    }

    sels_disp_accel_graph(value, vertices[0].x, vertices[0].y,
                (vertices[3].x - vertices[0].x),
                (vertices[3].y - vertices[0].y), car, index);
}

#if VERSION == VERSION_JPN
#endif

void sels_disp_accel_graph(f32 value, s32 x, s32 y, s32 w, s32 h, s16 car, s16 index) {
#if VERSION == VERSION_JPN
    s16 *xs;
    s16 *ys;
    GXColor *colors;
#else
    s16 xs[302];
    s16 ys[302];
    GXColor colors[602];
#endif
    MachineParameterRecord params;
    f32 engine_speed;
    f32 car_speed;
    GXColor color;
    s32 i;
    s16 *px;
    s16 *py;
    GXColor *pc;
    s32 frame;
    s32 slot;
    s32 decided;
    f32 phase;
    f32 speed;

    engine_speed = 0.0f;
    car_speed = 0.0f;
    slot = index;
#if VERSION == VERSION_JPN
    /* Japan's buffers come from the heap, their sizes the counts of their elements */
    px = xs = (s16 *)alloc_zeroed_from_heap(__OSCurrHeap, 302, sels_str_file_sel_static_disp, 3071);
    py = ys = (s16 *)alloc_zeroed_from_heap(__OSCurrHeap, 302, sels_str_file_sel_static_disp, 3072);
    pc = colors = (GXColor *)alloc_zeroed_from_heap(__OSCurrHeap, 602, sels_str_file_sel_static_disp, 3073);
#else
    px = xs;
    py = ys;
    pc = colors;
#endif
    if (race_select.flags & 0x40000000) {
        slot = 0;
    }
    decided = sels_is_player_decided(slot);
    if (car < 41) {
        mem_util_copy(&params, &machine_parameters.entries[car], sizeof(params));
    } else if (!(game_get_machine_records_ptr()[index].flags & 0x40000000)) {
        mem_util_copy(&params, &machine_parameters.entries[game_get_machine_records_ptr()[index].car], sizeof(params));
    } else {
        parts_calc_record_parameters(index, &params);
    }
    car_phys_apply_balance(&params, value);
    for (i = 0; i < 750; i++) {
        GXColor yellow_color = {0xEB, 0xEB, 0x14, 0xFF};
        GXColor cyan_color = {0x13, 0xEB, 0xEB, 0xFF};
        GXColor red_color = {0xEB, 0x14, 0x14, 0xFF};
        GXColor blue_color = {0x14, 0x14, 0xEB, 0xFF};
        frame = game_frame_count;
        car_phys_sim_accel(&params, &engine_speed, &car_speed);
        speed = engine_speed;
        if (i % 10 == 0 || i == 749) {
            phase = 1.0f + 0.5f * (i / 7.5e2f) - (frame % 220) / 2.2e2f;
            phase = phase - fpscr_trunc(phase);
            if (decided != 0 && (frame - race_select.decision_time[slot] > i / 50 || race_select.decision_step[slot] == 9)) {
                if (phase < 0.5f) {
                    GXColor first, second;
                    second = blue_color;
                    first = red_color;
                    color = color_blend(&first, &second, 1.0f - 2.0f * phase);
                } else {
                    GXColor first, second;
                    second = red_color;
                    first = blue_color;
                    color = color_blend(&first, &second, 1.0f - (2.0f * phase - 1.0f));
                }
            } else {
                if (phase < 0.5f) {
                    GXColor first, second;
                    second = cyan_color;
                    first = yellow_color;
                    color = color_blend(&first, &second, 1.0f - 2.0f * phase);
                } else {
                    GXColor first, second;
                    second = yellow_color;
                    first = cyan_color;
                    color = color_blend(&first, &second, 1.0f - (2.0f * phase - 1.0f));
                }
            }
            color.a = 0xA0;
            *px++ = x + i * w / 750;
            *py++ = y + h;
            *pc++ = color;
            *px++ = x + i * w / 750;
            *py++ = (y + h) - (f32)h * speed / 6.0f;
            *pc++ = color;
        }
    }
    gx_cache_set_blend_mode(1, 4, 5, 0);
    draw2d_begin();
    draw2d_points(xs, ys, colors, 0x98);
    draw2d_end();
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 0x3C, 0, 0x7D);
    gx_cache_set_tev_order(0, 0, 0, 0xFF);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_color_in(0, 0xF, 2, 8, 4);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 1, 4, 2);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
    gx_cache_set_z_mode(1, 7, 0);
    gx_cache_set_blend_mode(1, 4, 5, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(2);
#if VERSION == VERSION_JPN
    alloc_free_to_heap(__OSCurrHeap, xs, (const char *)sels_str_file_sel_static_disp, 3201);
    alloc_free_to_heap(__OSCurrHeap, ys, (const char *)sels_str_file_sel_static_disp, 3202);
    alloc_free_to_heap(__OSCurrHeap, colors, (const char *)sels_str_file_sel_static_disp, 3203);
#endif
}

int sels_is_player_decided(s16 player) {
    s32 index = player;

    if (race_select.decision_time[index] == 0) {
        sels_player_decided[index] = 0;
    }

    if (race_select.decision_step[index] == 7 &&
        race_select.decision_ok[index] != 0) {
        sels_player_decided[index] = 1;
    } else if (race_select.decision_step[index] == 8 ||
               race_select.decision_step[index] == 9) {
        if (race_select.decision_ok[index] == 0) {
            sels_player_decided[index] = 0;
        }
    }

    return sels_player_decided[index];
}


void sels_disp_other_car_views(OtherCarViewsContext *ctx) {
    FontDrawPacket packet = sprite_default_packet;
    s32 var_r31;
    s16 i;
    s16 var_r29;

    ctx->cam_pos_x = 0.5f;
    ctx->cam_pos_y = -4.5f;
    ctx->cam_pos_z = -17.5f;
    ctx->cam_intr_x = 0.5f;
    ctx->cam_intr_y = 0.0f;
    ctx->cam_intr_z = 0.0f;

    packet = sprite_default_packet;

    packet.x = 4.2e2f;
    packet.y = 2.4e2f;
    packet.z = 1.8e2f;
    packet.flags = 10;

    if (sel_half_size_views[0] != 0) {
        packet.scale_x *= 2.0f;
        packet.scale_y *= 2.0f;
    }

    if (!(race_select.flags & 0x40000000)) {
        return;
    }

    packet.scale_x *= 0.6f;
    packet.scale_y *= 0.72f;
    packet.scale_x *= 1.2f;
    packet.scale_y *= 1.2f;
    packet.y = 294.0f;

    i = 0;
    var_r29 = 1;
    for (; i < 4; i++) {
        if (!(u8)link_is_player_present((u8)i)) {
            continue;
        }
        if (i == (u8)link_get_own_index()) {
            continue;
        }

        packet.x = (var_r29 - 1) * 87 + 66;
        render_view_init(&ctx->car_views[var_r29], 140, 100);
        ctx->car_views[var_r29].fov_y = 3.0e1f;
        ctx->link_index = i;
        render_view_draw_as_sprite(&ctx->car_views[var_r29], &packet, (RenderViewCallback)sels_car_view_callback, ctx);
        var_r29++;
    }
}


void sels_disp_car_view_1p(CarView1pContext *self) {
    RaceSelect *select = &race_select;
    s16 index;
    int offset;
    FontDrawPacket packet;

    index = *(s16 *)self;
    offset = select->players[index].car;
    self->cam_pos_x = 0.5f;
    self->cam_pos_y = -4.5f;
    self->cam_pos_z = -17.5f;
    self->cam_intr_x = 0.5f;
    self->cam_intr_y = 0.0f;
    self->cam_intr_z = 0.0f;

    packet = sprite_default_packet;

    packet.x = 4.2e2f;
    if (offset < 0x29) {
        offset = sels_car_view_y_offsets[offset] + 0xf0;
    } else {
        offset = 0xf0;
    }
    packet.y = offset;
    packet.z = 1.8e2f;
    packet.flags = 10;
    if (sel_half_size_views[0] != 0) {
        packet.scale_x *= 2.0f;
        packet.scale_y *= 2.0f;
    }

    self->link_index = (u8)link_get_own_index();
    render_view_init(self->car_views, 0x230, 0x190);
    self->car_views->fov_y = 3.0e1f;
    if ((race_select.flags & 0x40000000) != 0) {
        self->link_index = (u8)link_get_own_index();
    }
    render_view_draw_as_sprite(self->car_views, &packet, (RenderViewCallback)sels_car_view_callback, self);
}


void sels_disp_rob_view_1p(RobView1pContext* self) {
    FontDrawPacket local;

    self->cam_pos_x = 0.0f;
    self->cam_pos_y = 0.5f;
    self->cam_pos_z = -2.9f;
    self->cam_intr_x = 0.0f;
    self->cam_intr_y = 0.5f;
    self->cam_intr_z = 0.0f;

    local = sprite_default_packet;
    local.x = 442.0f;
    local.y = 2.0e2f;
    local.z = 1.0e1f;
    local.flags = 10;

    if (sel_half_size_views[0] != 0) {
        local.scale_x *= 2.0f;
        local.scale_y *= 2.0f;
    }

    render_view_init(self->rob_views, 0x280, 0x18c);
    self->rob_views->fov_y = 3.0e1f;
    render_view_draw_as_sprite(self->rob_views, &local, (RenderViewCallback)sels_rob_view_callback, self);
}





void sels_disp_car_views_2p(CarViews2pContext *ctx)
{
    FontDrawPacket v;
    s32 row; /* views used so far */
    s32 i;

    ctx->cam_pos_x = 0.0f;
    ctx->cam_pos_y = -4.2f;
    ctx->cam_pos_z = -17.0f;
    ctx->cam_intr_x = 0.0f;
    ctx->cam_intr_z = 0.0f;

    i = 0;
    row = 0;

    for (; i < 4; i++) {
        s16 car_id = race_select.players[i].car;

        if (car_id == -1)
            continue;

        ctx->player = i;

        if (car_id == 0x20)
            ctx->cam_intr_y = 3.48f;
        else if (car_id == 0x27)
            ctx->cam_intr_y = 3.12f;
        else
            ctx->cam_intr_y = 2.2f;

        v = sprite_default_packet;
        v.x = 312.0f;
        v.y = 140 + row * 201;
        v.z = 161.0f;
        v.flags = 10;

        if (sel_half_size_views[0] != 0) {
            v.scale_x *= 2.0f;
            v.scale_y *= 2.0f;
        }

        v.scale_x *= 1.1822916f;
        v.scale_y *= 1.1822916f;

        render_view_init(&ctx->car_views[row], 0x1A0, 0xC0);
        ctx->car_views[row].fov_y = 3.0e1f;
        render_view_draw_as_sprite(&ctx->car_views[row], &v, (RenderViewCallback)sels_car_view_callback, ctx);

        row++;
    }
}


void sels_disp_car_views_4p(CarViews4pContext *obj) {
    FontDrawPacket packet;
    s32 view;
    s32 i;
    s16 car;
    u8 slot;

    obj->cam_pos_x = 0.6f;
    obj->cam_pos_y = -1.3f;
    obj->cam_pos_z = -16.0f;
    obj->cam_intr_x = 0.2f;
    obj->cam_intr_z = 0.0f;
    for (i = 0, view = 0; i < 4; i++) {
        car = race_select.players[i].car;
        slot = sels_get_player_order((u8)i);
        if (car == -1) {
            continue;
        }
        obj->player = i;
        if (car == 0x20) {
            obj->cam_intr_y = 1.12f;
        } else if (car == 0x27) {
            obj->cam_intr_y = 0.6f;
        } else if (car == 0x1D) {
            obj->cam_intr_y = 0.12f;
        } else {
            obj->cam_intr_y = 0.0f;
        }
        packet = sprite_default_packet;
        packet.x = (slot % 2) * 0x12D + 0xE3;
        packet.y = (slot >> 1) * 0xCA + 0xB0;
        packet.z = 161.0f;
        packet.flags = 10;
        if (sel_half_size_views[0]) {
            packet.scale_x *= 2.0f;
            packet.scale_y *= 2.0f;
        }
        packet.scale_x *= 1.1f;
        packet.scale_y *= 1.1f;
        render_view_init(&obj->car_views[view], 0xA0, 0x78);
        obj->car_views[view].fov_y = 30.0f;
        render_view_draw_as_sprite(&obj->car_views[view], &packet, (RenderViewCallback)sels_car_view_callback, obj);
        view++;
    }
}


void sels_disp_rob_views_2p(struct RobViews2pContext *ctx) {
    FontDrawPacket loc;
    s32 i;
    s32 row;

    ctx->cam_pos_x = 0.2f;
    ctx->cam_pos_y = 0.5f;
    ctx->cam_pos_z = -2.5f;
    ctx->cam_intr_x = 0.45f;
    ctx->cam_intr_y = 0.6f;
    ctx->cam_intr_z = 0.0f;
    row = 0;
    for (i = 0; i < 4; i++) {
        s32 v = race_select.players[i].car;
        if (v != -1) {
            ctx->player = i;
            loc = sprite_default_packet;
            loc.x = 406.0f;
            loc.y = 156 + row * 201;
            loc.z = 160.0f;
            loc.flags = 10;
            if (sel_half_size_views[0] != 0) {
                loc.scale_x *= 2.0f;
                loc.scale_y *= 2.0f;
            }
            loc.scale_x *= 1.0192307f;
            loc.scale_y *= 1.0192307f;
            if (v == 0x21) {
                loc.y -= 16.0f;
            }
            render_view_init(&ctx->rob_views[row], 0x1A0, 0xC0);
            ctx->rob_views[row].fov_y = 30.0f;
            render_view_draw_as_sprite(&ctx->rob_views[row], &loc, (RenderViewCallback)sels_rob_view_callback, ctx);
            row++;
        }
    }
}

typedef signed short s16;


typedef unsigned char u8;
typedef unsigned short u16;


typedef float f32;







void sels_disp_rob_views_4p(struct RobViews4pContext *ctx) {
s32 view;
s32 i;
FontDrawPacket loc;
i = 0;
ctx->f[0] = 0.0f;
ctx->f[1] = 0.62f;
ctx->f[2] = -2.64f;
ctx->f[3] = 0.03f;
ctx->f[4] = 0.64f;
ctx->f[5] = 0.0f;
view = 0;
for (; i < 4; i++) {
s16 v = race_select.players[i].car;
u8 k = sels_get_player_order((u8)i);
if (v != -1) {
ctx->index = i;
loc = sprite_default_packet;
loc.x = ((k % 2) * 300 + 224);
loc.y = (((k >> 1) & 0x7f) * 200 + 176);
loc.z = 1.6e2f;
loc.flags = 10;
if ((sel_half_size_views[0]) != 0) {
loc.scale_x *= 2.0f;
loc.scale_y *= 2.0f;
}
loc.scale_x *= 1.0857143f;
loc.scale_y *= 1.0857143f;
render_view_init(&ctx->rob_views[view], 0xa0, 0x8c);
ctx->rob_views[view].fov_y = 3.0e1f;
render_view_draw_as_sprite(&ctx->rob_views[view], &loc, (RenderViewCallback)sels_rob_view_callback, ctx);
view++;
}
}
}

void sels_disp_pilot_name(s16 x, s16 y, s32 align, s16 car, s32 unavailable, f32 scale_x, f32 scale_y) {
    font_reset();
    font_set_type(8);
    font_enable_flags(0x8001u << 16);
    font_set_vertex_callback(&sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_set_z(6.0f);
    font_set_align(align);
    font_set_spacing(1.0f, 0.0f);
    font_set_scale(scale_x, scale_y);
    font_set_space_scale(0.5f);
    font_set_pos(x, y);
    if (unavailable == 1) {
        font_print( (const char*)(&sels_str_question_marks_5));
    } else {
        font_print(rob_chara_names[sels_get_car_chara_id(car)]);
    }
}

void sels_disp_pilot_name_japanese(s16 x, s16 y, f32 scaleX, f32 scaleY, s32 align, s16 car, s16 language, s32 unavailable) {
    sels_disp_pilot_name_japanese_fit(x, y, align, car, language, unavailable, -1, scaleX, scaleY);
}

static const GXColor sels_pilot_name_japanese_color = {0xB7, 0xCE, 0xEA, 0xFF};

void sels_disp_pilot_name_japanese_fit(s16 x, s16 y, s32 align, s16 car, s16 language, int unavailable, int max_width, f32 scale_x, f32 scale_y) {

#if VERSION == VERSION_PAL
    /* PAL shows the name in Japanese alone */
    if (language != 5) return;
#else
    if (language == 0) return;
#endif
    font_reset();
    font_set_color(sels_pilot_name_japanese_color);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_set_z(6.0f);
    font_set_align(align);
    font_set_scale(scale_x, scale_y);
    font_set_space_scale(0.5f);
    font_set_pos(x, y);

    if (max_width != -1) {
        if (unavailable != 0) {
            font_printf_fit_width((f32)max_width, (const char *)sels_str_question_marks_7);
        } else {
            font_printf_fit_width((f32)max_width, "%s\n", rob_chara_names_japanese[sels_get_car_chara_id(car)]);
        }
    } else if (unavailable != 0) {
        font_printf((const char *)sels_str_question_marks_7);
    } else {
        s16 index = sels_get_car_chara_id(car);
        font_printf("%s\n", rob_chara_names_japanese[index]);
    }
}


/* PAL has one more button in front of these, and gives the text a width and a height */
#if VERSION == VERSION_PAL
#define HELP_BIT(bit) ((bit) >= 4 ? (bit) + 1 : (bit))
#define HELP_TEXT(x, width, height, text) sels_disp_button_guide_text(pass, x, 439, width, height, text)
#else
#define HELP_BIT(bit) (bit)
#define HELP_TEXT(x, width, height, text) sels_disp_button_guide_text(pass, x, 439, height, text)
#endif
#define DRAW_CASE(bit,offset,id) \
    case bit: \
        width += HELP_TEXT(width + start, 21, 21, (const char*)(strings + SEL_TEXT(offset))); \
        width += HELP_TEXT(width + start, textWidth, textHeight, sels_get_message_text(id, (s32)main_language)); \
        break;


char sels_str_balance_color_ok[0x24] = "BALANCE\000    COLOR    OK\000\203\241\203\257\000\000\000\000\203\237";
char sels_str_question_marks_5[0x6] = "\077\077\077\077\077";
char sels_str_question_marks_7[0x18] = "\077\077\077\077\077\077\077\012\000\000\000\000\203\240\000\000\203\262\000\000\203\264";
char sels_str_music_toggle_symbols[0x18] = "\203\244\000\000\203\255\203\265\203\320\000\000\203\255\203\265\000\000\000\000\203\260";

#if VERSION != VERSION_JPN
static const struct ButtonGuideGaps sels_button_guide_gaps = {
    0x00000006U, 0x0000000AU, 0x0000000AU, 0x0000000AU, 0x0000000AU, 0x0000000AU
};
#endif

#if VERSION != VERSION_JPN
#if VERSION == VERSION_PAL
static const struct ButtonGuideTextSizes sels_button_guide_text_widths = {13, 13, 13, 13, 13, 15};
#endif
static const struct ButtonGuideTextSizes sels_button_guide_text_heights = {
    0x0000000EU, 0x0000000FU, 0x0000000FU, 0x0000000FU, 0x0000000FU, 0x0000000FU
};
#endif

void sels_disp_button_guide(u32 buttons) {
    FontDrawPacket packet;
#if VERSION != VERSION_JPN
    struct ButtonGuideGaps gaps;
#if VERSION == VERSION_PAL
    struct ButtonGuideTextSizes loc_widths;
#endif
    struct ButtonGuideTextSizes text_heights;
#endif
    s32 start;
    s32 pass;
    s32 width;
#if VERSION == VERSION_PAL
    s32 textWidth;
#endif
    s32 textHeight;
    u8 *strings;
    u32 remaining;
    u32 bit;
    s32 totalWidth;
    u8 nextBit;
    u32 bitMask;
    strings = (u8*)&sels_str_non;
    totalWidth = 0;
#if VERSION != VERSION_JPN
    gaps = sels_button_guide_gaps;
#if VERSION == VERSION_PAL
    loc_widths = sels_button_guide_text_widths;
#endif
    text_heights = sels_button_guide_text_heights;
#endif
    packet = sprite_default_packet;
    packet.image = 0x9A02;
    packet.x = 0.0f;
    packet.y = 415.0f;
    packet.z = 1.4e2f;
    SprToBuf(&packet);
    if (memcard_get_busy_slots() != 0) return;
    font_reset();
    font_set_align(8);
    font_set_space_scale(0.5f);
    font_enable_flags(0x80000000);
    for (pass = 0; pass <= 1; pass++) {
#if VERSION == VERSION_JPN
        textHeight = 15;
#else
#if VERSION == VERSION_PAL
        textWidth = ((s32*)&loc_widths)[(s32)main_language];
#endif
        textHeight = ((s32*)&text_heights)[(s32)main_language];
#endif
        start = 320 - totalWidth / 2;
        remaining = buttons;
        width = 0;
        nextBit = PPC_CNTLZW(buttons);
        for (; remaining != 0;
             nextBit = PPC_CNTLZW(remaining)) {
            bit = nextBit;
            switch (bit) {
                DRAW_CASE(HELP_BIT(4), 0xBC0, 3)
                DRAW_CASE(HELP_BIT(1), 0xBD8, 4)
                DRAW_CASE(HELP_BIT(0), 0xBB8, 5)
                DRAW_CASE(HELP_BIT(8), 0xBDC, 8)
                DRAW_CASE(HELP_BIT(9), 0xBE0, 9)
                DRAW_CASE(HELP_BIT(2), 0xBD8, 6)
                DRAW_CASE(HELP_BIT(5), 0xBE4, 10)
                DRAW_CASE(HELP_BIT(6), 0xBE8, 11)
                DRAW_CASE(HELP_BIT(7), 0xBF0, 12)
                DRAW_CASE(HELP_BIT(10), 0xBF8, 13)
                DRAW_CASE(HELP_BIT(3), 0xBD8, 7)
                DRAW_CASE(HELP_BIT(11), 0xBDC, 14)
                DRAW_CASE(HELP_BIT(12), 0xBDC, 15)
                DRAW_CASE(HELP_BIT(13), 0xBB8, 16)
                DRAW_CASE(HELP_BIT(14), 0xBE0, 17)
#if VERSION == VERSION_PAL
                DRAW_CASE(4, 0xBD8, 20)
#endif
            }
#if VERSION == VERSION_JPN
            width += 10;
#else
            width += ((s32 *)&gaps)[(s32)main_language];
#endif
            bitMask = 0x80000000U >> bit;
            remaining &= ~bitMask;
        }
#if VERSION == VERSION_JPN
        width -= 10;
#else
        width -= ((s32 *)&gaps)[(s32)main_language];
#endif
        if (pass == 0) totalWidth = width;
    }
}

char sels_caption_letter_select_jpn[12] = " \225\266\216\232\221I\221\360\000\000";
char sels_caption_select_jpn[8] = " \221I\221\360\000\000";
char sels_caption_setting_jpn[16] = " \203Z\203b\203e\203B\203\223\203O\000\000";
char sels_caption_skip_jpn[12] = " \203X\203L\203b\203v\000\000";
/* the next course's hint */
#if VERSION == VERSION_USA
char sels_hint_pick_up_all_capsules[53] = "Relax and pick up all of the capsules on the course!";
char sels_hint_dodge_falling_boulders[66] = "Dodge the boulders falling in your path! Use your booster wisely!";
char sels_hint_use_the_jumps[45] = "Make the most of the jumps along your route!";
char sels_hint_crash_rivals_for_energy[56] = "Restore your energy by making the rival machines crash!";
char sels_hint_get_energy_tanks[66] = "Get the energy tanks along the course to slightly restore energy!";
char sels_hint_use_drift_turns[62] = "If you use the Drift Turn effectively, your speed won't drop!";
char sels_hint_use_pit_areas[66] = "Make sure you get the most out of the Pit Areas along the course!";
char sels_hint_avoid_deathborn_and_mines[56] = "Avoid Deathborn's attacks while dodging the land mines!";
char sels_hint_no_guardrail[61] = "There's no guardrail! Use your Slide and Drift Turns wisely!";
#elif VERSION == VERSION_PAL
char sels_hint_pick_up_all_capsules[] = "Relax and pick up all of the capsules on the course!";
char sels_hint_pick_up_all_capsules_ger[] = "Atme tief durch und sammle alle Kapseln auf der Strecke ein.";
char sels_hint_pick_up_all_capsules_fra[] = "Relaxez-vous et ramassez toutes les capsules sur la piste.";
char sels_hint_pick_up_all_capsules_spa[] = "Rel\341jate y recoge todas las c\341psulas de la pista.";
char sels_hint_pick_up_all_capsules_ita[] = "Rilassati e raccogli tutte le capsule sul tracciato.";
char sels_hint_dodge_falling_boulders[] = "Dodge the boulders falling in your path! Use your booster wisely!";
char sels_hint_dodge_falling_boulders_ger[] = "Weiche den Felsen, die auf die Fahrbahn rollen, aus! Setze deinen Turbo wohl\374berlegt ein!";
char sels_hint_dodge_falling_boulders_fra[] = "Evitez les rochers qui tombent devant vous! Utilisez judicieusement vos boosters!";
char sels_hint_dodge_falling_boulders_spa[] = "\241Esquiva las rocas que caer\341n en tu camino! \241Aprovecha bien el turbo!";
char sels_hint_dodge_falling_boulders_ita[] = "Evita i massi che cadono! Usa il turbo con saggezza!";
char sels_hint_use_the_jumps[] = "Make the most of the jumps along your route!";
char sels_hint_use_the_jumps_ger[] = "Versuche auf dieser Strecke so oft wie m\366glich zu springen!";
char sels_hint_use_the_jumps_fra[] = "Faites le plus de sauts possible pour gagner du temps. ";
char sels_hint_use_the_jumps_spa[] = "\241S\341cale el m\341ximo partido a las plataformas de salto que ir\341s encontrado!";
char sels_hint_use_the_jumps_ita[] = "Usa le pedane di salto lungo il percorso!";
char sels_hint_crash_rivals_for_energy[] = "Restore your energy by making the rival machines crash!";
char sels_hint_crash_rivals_for_energy_ger[] = "Regeneriere Energie, indem du die gegnerischen Gleiter von der Strecke bef\366rderst!";
char sels_hint_crash_rivals_for_energy_fra[] = "R\351cup\351rez votre \351nergie en d\351truisant les v\351hicules adverses!";
char sels_hint_crash_rivals_for_energy_spa[] = "\241Destruye las naves rivales para recuperar energ\355a!";
char sels_hint_crash_rivals_for_energy_ita[] = "Recupera energia distruggendo le vetture rivali.";
char sels_hint_get_energy_tanks[] = "Get the energy tanks along the course to slightly restore energy!";
char sels_hint_get_energy_tanks_ger[] = "Sammle die Energietanks auf der Strecke ein, um Energie zu regenerieren!";
char sels_hint_get_energy_tanks_fra[] = "Ramassez les capsules pour r\351cup\351rer de l'\351nergie!";
char sels_hint_get_energy_tanks_spa[] = "\241Recoge los tanques del circuito para recuperar energ\355a!";
char sels_hint_get_energy_tanks_ita[] = "Recupera i Serbatoi d'energia sul tracciato per ottenere energia!";
char sels_hint_use_drift_turns[] = "If you use the Drift Turn effectively, your speed won't drop!";
char sels_hint_use_drift_turns_ger[] = "Wenn du geschickt durch die Kurven driftest, verlierst du keine Geschwindigkeit!";
char sels_hint_use_drift_turns_fra[] = "Utilisez correctement votre d\351rive pour ne pas perdre de vitesse!";
char sels_hint_use_drift_turns_spa[] = "\241Aprende a hacer giros con derrape para no perder velocidad en las curvas!";
char sels_hint_use_drift_turns_ita[] = "Utilizzando con efficacia la Scivolata decisa, la tua velocit\340 non caler\340!";
char sels_hint_use_pit_areas[] = "Make sure you get the most out of the Pit Areas along the course!";
char sels_hint_use_pit_areas_ger[] = "Hole aus den Energiestreifen auf der Strecke das Maximum heraus!";
char sels_hint_use_pit_areas_fra[] = "Assurez-vous de recharger votre \351nergie durant la course!";
char sels_hint_use_pit_areas_spa[] = "\241Esquiva las zonas con trampas!";
char sels_hint_use_pit_areas_ita[] = "Usa al meglio le Aree di Rifornimento lungo il tracciato!";
char sels_hint_avoid_deathborn_and_mines[] = "Avoid Deathborn's attacks while dodging the land mines!";
char sels_hint_avoid_deathborn_and_mines_ger[] = "Weiche Deathborns Attacken und den Bodenminen aus!";
char sels_hint_avoid_deathborn_and_mines_fra[] = "Evitez les attaques de Deathborn tout en slalomant entre les mines!";
char sels_hint_avoid_deathborn_and_mines_spa[] = "\241Evita los ataques de Deathborn y esquiva las minas!";
char sels_hint_avoid_deathborn_and_mines_ita[] = "Evita gli attacchi di Deathborn mentre schivi le mine!";
char sels_hint_no_guardrail[] = "There's no guardrail! Use your Slide and Drift Turns wisely!";
char sels_hint_no_guardrail_ger[] = "Es gibt keine Leitplanken! Setze deine Slides und Drifts \374berlegt ein!";
char sels_hint_no_guardrail_fra[] = "Il n'y a pas de rail de s\351curit\351! Utilisez au mieux votre d\351rive et vos glissades!";
char sels_hint_no_guardrail_spa[] = "\241No hay quitamiedos! \241Usa bien los giros con derrape y los giros deslizantes!";
char sels_hint_no_guardrail_ita[] = "Non c'\350 guardrail! Usa la Scivolata e la Scivolata decisa!";
#else
char sels_hint_pick_up_all_capsules[] = "\202\240\202\271\202\347\202\270\202\311\201A\202\320\202\306\202\302\202\270\202\302\201A\212m\216\300\202\311\203J\203v\203Z\203\213\202\360\203Q\203b\203g\202\265\202\304\202\242\202\261\202\244\201I";
char sels_hint_dodge_falling_boulders[] = "\223]\202\252\202\301\202\304\202\255\202\351\212\342\202\360\202\244\202\334\202\255\202\251\202\355\202\273\202\244\201I\202\275\202\276\202\265\201A\203u\201[\203X\203^\201[\202\314\216g\202\242\202\267\202\254\202\311\202\315\222\215\210\323\202\265\202\346\202\244\201I";
char sels_hint_use_the_jumps[] = "\203R\201[\203X\217\343\202\311\220\335\222u\202\263\202\352\202\275\203W\203\203\203\223\203v\221\344\202\360\202\244\202\334\202\255\216g\202\250\202\244\201I";
char sels_hint_crash_rivals_for_energy[] = "\223G\202\314\203}\203V\203\223\202\360\203N\203\211\203b\203V\203\205\202\263\202\271\202\351\202\306\201A\203G\203l\203\213\203M\201[\202\252\217\255\202\265\211\361\225\234\202\267\202\351\202\274\201I";
char sels_hint_get_energy_tanks[] = "\203R\201[\203X\217\343\202\314\203G\203l\203\213\203M\201[\203^\203\223\203N\202\360\216\346\202\351\202\306\201A\203G\203l\203\213\203M\201[\202\252\217\255\202\265\211\361\225\234\202\267\202\351\202\274\201I";
char sels_hint_use_drift_turns[] = "\203h\203\212\203t\203g\203^\201[\203\223\202\360\202\244\202\334\202\255\216g\202\246\202\316\201A\203X\203s\201[\203h\202\252\227\216\202\277\202\310\202\242\202\274\201I";
char sels_hint_use_pit_areas[] = "\203s\203b\203g\203G\203\212\203A\202\305\203G\203l\203\213\203M\201[\202\360\217\134\225\252\202\311\211\361\225\234\202\263\202\271\202\346\202\244\201I";
char sels_hint_avoid_deathborn_and_mines[] = "\222n\227\213\202\311\213C\202\360\202\302\202\257\202\310\202\252\202\347\201A\203f\203X\203{\201[\203\223\202\314\215U\214\202\202\360\202\244\202\334\202\255\202\251\202\355\202\273\202\244\201I";
char sels_hint_no_guardrail[] = "\203K\201[\203h\203r\201[\203\200\202\252\221S\202\255\226\263\202\242\202\274\201I\203X\203\211\203C\203h\203^\201[\203\223\202\306\203h\203\212\203t\203g\203^\201[\203\223\202\360\202\244\202\334\202\255\216g\202\250\202\244\201I";
#endif
char sels_str_format_s[3] = "%s";
#if VERSION == VERSION_JPN
/* "The next course is %s." */
char sels_str_next_course_jpn[] = "\216\237\202\314\203R\201[\203X\202\315%s\202\305\202\267\201B";
#endif
f32 sels_next_course_scale = 1.0f;
char sels_str_format_1d[4] = "%1d";

typedef struct {
    const char *p[9];
} ButtonLabels;


#if VERSION == VERSION_PAL
s32 sels_disp_button_guide_text(s32 draw, s32 x, s32 y, s32 width, s32 height, const char* text)
#else
s32 sels_disp_button_guide_text(s32 draw, s32 x, s32 y, s32 height, const char* text)
#endif
{
#if VERSION == VERSION_PAL
    font_set_scale(width / 24.0f, height / 24.0f);
#else
    f32 text_scale;

    text_scale = height / 24.0f;
    font_set_scale(text_scale, text_scale);
#endif
    if (draw != 0) {
        font_set_pos(x, y);
        font_print(text);
    }
    return font_get_max_width(text);
}


void sels_disp_ac_button_guide(u32 buttons, s32 alternate) {
    FontDrawPacket packet;
    const char *label;
    s32 start;
    s32 pass;
    s32 totalWidth;
    s32 width;
    u32 remaining;
    u8 button;

    totalWidth = 0;
    packet = sprite_default_packet;
    packet.image = (alternate != 0) ? 0x9E02 : 0x9A02;
    packet.x = 0.0f;
    packet.y = 415.0f;
    packet.z = 1.4e2f;
    SprToBuf(&packet);

    if (race_select.show_button_guide != 0) {
        font_reset();
        font_set_space_scale(0.5f);
        pass = 0;
        do {
            remaining = buttons;
            button = PPC_CNTLZW(buttons);
            width = 0;
            start = 320 - totalWidth / 2;
            while (remaining != 0) {
                ButtonLabels tab = {sels_caption_letter_select_jpn, sels_caption_select_jpn, sels_caption_setting_jpn, help_change_color_japanese, help_select_ghost_japanese, help_delete_japanese, sels_str_empty, sels_caption_skip_jpn, help_enter_japanese};
                width += sels_disp_ac_control_icon(pass, width + start, 0x1AC, button);
                if (button != 6) {
                    label = tab.p[button];
                    font_set_scale(0.5833333f, 0.5833333f);
                    if (pass != 0) {
                        font_set_pos((width + start), 432.0f);
                        font_print(label);
                    }
                    width += (s32)font_get_max_width(label);
                    width += 0x18;
                }
                remaining &= ~(0x80000000U >> button);
                button = PPC_CNTLZW(remaining);
            }
            if (pass == 0) {
                totalWidth = width - 0x18;
            }
            pass++;
        } while (pass <= 1);
    }
}

static const GXColor sels_ac_control_icon_first_half_dark_color = {0x00, 0x00, 0x00, 0x00};

static const GXColor sels_ac_control_icon_second_half_dark_color = {0x00, 0x00, 0x00, 0x00};

static const GXColor sels_ac_control_icon_first_half_lit_color = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor sels_ac_control_icon_second_half_lit_color = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor sels_ac_control_icon_four_way_middle_color = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor sels_ac_control_icon_four_way_left_color = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor sels_ac_control_icon_four_way_right_color = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor sels_ac_control_icon_two_way_left_color = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor sels_ac_control_icon_two_way_right_color = {0xFF, 0xFF, 0xFF, 0x00};

s32 sels_disp_ac_control_icon(s32 draw, s32 x, s32 y, u8 button) {
    u32 frame;
    u32 blink_frame;
    s32 first_half;
    s32 icon;
    s32 left_fill;
    s32 right_fill;
    s32 width = 0;
    s32 middle_y;
    u32 left_step;
    s32 left_clamped;
    u32 right_step;
    s32 right_clamped;
    u32 up_step;
    s32 up_clamped;
    u32 down_step;
    s32 down_clamped;
    u32 pair_left_step;
    u32 pair_right_step;
    FontDrawPacket packet;
    GXColor first_color;
    GXColor second_color;
    s16 image_width;
    if ((s32)draw != 0) {
        first_color = sels_ac_control_icon_first_half_dark_color;
        second_color = sels_ac_control_icon_second_half_dark_color;
        packet = sprite_default_packet;
        icon = (u8)button;
        packet.x = x;
        packet.y = y;
        packet.z = 13.0f;
        switch (icon) {
        case 0: case 1: case 2: case 3: case 4: case 6:
            packet.image = 0x9E09;
            SprToBuf(&packet);
            break;
        case 5: case 7: case 8:
            packet.image = 0x9E11;
            SprToBuf(&packet);
            break;
        }
        frame = game_frame_count;
        blink_frame = frame % 60;
        first_half = blink_frame < 30;
        if (first_half) {
            first_color = sels_ac_control_icon_first_half_lit_color;
        }
        if (!first_half) {
            second_color = sels_ac_control_icon_second_half_lit_color;
        }
        switch (icon) {
        case 0:
            left_fill = 0;
            right_fill = 0;
            middle_y = 9;
            switch ((s32)(frame % 240) / 60) {
            case 0:
                left_step = blink_frame / 3;
                left_clamped = 11;
                if (left_step < 11) left_clamped = left_step;
                left_fill = left_clamped;
                break;
            case 1:
                right_step = blink_frame / 3;
                right_clamped = 11;
                if (right_step < 11) right_clamped = right_step;
                right_fill = right_clamped;
                break;
            case 2:
                up_step = blink_frame / 3;
                up_clamped = 9;
                if (up_step < 9) up_clamped = up_step;
                middle_y = 9 - up_clamped;
                break;
            case 3:
                down_step = blink_frame / 3;
                down_clamped = 9;
                if (down_step < 9) down_clamped = down_step;
                middle_y = down_clamped + 10;
                break;
            }
            packet = sprite_default_packet;
            packet.image = 0x9E12;
            packet.x = 15.5 + x;
            packet.y = (y - 2);
            packet.z = 9.0f;
            SprToBuf(&packet);
            image_width = bitmap_get_image_width(packet.image);
            sprite_set_image_rect(&packet, packet.image, 0, middle_y, image_width, 10);
            packet.y += middle_y;
            packet.z = 7.0f;
            packet.color_add = sels_ac_control_icon_four_way_middle_color;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9E0B;
            packet.x = (x - 8);
            packet.y = y;
            packet.z = 9.0f;
            SprToBuf(&packet);
            sprite_set_image_rect(&packet, packet.image, 0, 0, 8, left_fill);
            packet.z = 7.0f;
            packet.color_add = sels_ac_control_icon_four_way_left_color;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9E0B;
            packet.x = (x + 37);
            packet.y = y;
            packet.z = 9.0f;
            packet.flags = 0x80000;
            SprToBuf(&packet);
            sprite_set_image_rect(&packet, packet.image, 0, 0, 8, right_fill);
            packet.z = 7.0f;
            packet.color_add = sels_ac_control_icon_four_way_right_color;
            SprToBuf(&packet);
            break;
        case 1: case 2:
            left_fill = 0;
            right_fill = left_fill;
            switch ((s32)(frame % 120) / 60) {
            case 0:
                left_fill = 11;
                pair_left_step = blink_frame / 3;
                if (pair_left_step < 11) left_fill = pair_left_step;
                break;
            case 1:
                right_fill = 11;
                pair_right_step = blink_frame / 3;
                if (pair_right_step < 11) right_fill = pair_right_step;
                break;
            }
            packet = sprite_default_packet;
            packet.image = 0x9E0B;
            packet.x = (x - 8);
            packet.y = y;
            packet.z = 9.0f;
            SprToBuf(&packet);
            sprite_set_image_rect(&packet, packet.image, 0, 0, 8, left_fill);
            packet.z = 7.0f;
            packet.color_add = sels_ac_control_icon_two_way_left_color;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9E0B;
            packet.x = (x + 37);
            packet.y = y;
            packet.z = 9.0f;
            packet.flags = 0x80000;
            SprToBuf(&packet);
            sprite_set_image_rect(&packet, packet.image, 0, 0, 8, right_fill);
            packet.z = 7.0f;
            packet.color_add = sels_ac_control_icon_two_way_right_color;
            SprToBuf(&packet);
            break;
        case 3: case 4:
            packet = sprite_default_packet;
            packet.image = 0x9E10;
            packet.x = (x + 6);
            packet.y = (y + 6);
            packet.z = 9.0f;
            packet.color_add = first_color;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9E10;
            packet.x = (x + 24);
            packet.y = (y + 6);
            packet.z = 9.0f;
            packet.flags = 0x80000;
            packet.color_add = second_color;
            SprToBuf(&packet);
            break;
        case 6:
            packet = sprite_default_packet;
            packet.x = 16.5 + x;
            packet.y = (y + 9);
            packet.image = 0x9E07;
            packet.z = 9.0f;
            packet.color_add = first_color;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9E07;
            packet.x = (x + 27);
            packet.y = (y + 9);
            packet.z = 9.0f;
            packet.scale_x *= 0.5f;
            packet.scale_y *= 0.5f;
            packet.color_add = first_color;
            SprToBuf(&packet);
            break;
        case 5:
            packet = sprite_default_packet;
            packet.image = 0x9E08;
            packet.x = (x + 3);
            packet.y = (y + 5);
            packet.z = 9.0f;
            packet.color_add = first_color;
            SprToBuf(&packet);
            break;
        case 7: case 8:
            packet = sprite_default_packet;
            packet.image = 0x9E06;
            packet.x = (x + 14);
            packet.y = (y + 1);
            packet.z = 9.0f;
            packet.color_add = first_color;
            SprToBuf(&packet);
            break;
        }
    }
    switch ((button & 0xFF)) {
    case 0: case 1: case 2: width = 43; break;
    case 3: case 4: width = 35; break;
    case 6: width = 39; break;
    case 5: case 7: case 8: width = 24; break;
    }
    return width;
}

void sels_set_unavailable_mul_color(void) {
    objput_set_mul_color(0.0f, 0.0f,
               0.0f, 0.75f);
}

void sels_reset_mul_color(void) {
    objput_set_mul_color(1.0f, 1.0f,
               1.0f, 1.0f);
}

#if VERSION == VERSION_JPN
struct Copy200 { u32 words[10]; };  /* one language */
#else
struct Copy200 { u32 words[10][5]; };
#endif

static char *const sels_story_chapter_hints[][VERSION_SELECT(5, 5, 1)] = {
#if VERSION != VERSION_JPN
    {sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty},
#endif
#if VERSION == VERSION_USA
    {sels_hint_pick_up_all_capsules, sels_hint_pick_up_all_capsules, sels_hint_pick_up_all_capsules, sels_hint_pick_up_all_capsules, sels_hint_pick_up_all_capsules},
    {sels_hint_dodge_falling_boulders, sels_hint_dodge_falling_boulders, sels_hint_dodge_falling_boulders, sels_hint_dodge_falling_boulders, sels_hint_dodge_falling_boulders},
    {sels_hint_use_the_jumps, sels_hint_use_the_jumps, sels_hint_use_the_jumps, sels_hint_use_the_jumps, sels_hint_use_the_jumps},
    {sels_hint_crash_rivals_for_energy, sels_hint_crash_rivals_for_energy, sels_hint_crash_rivals_for_energy, sels_hint_crash_rivals_for_energy, sels_hint_crash_rivals_for_energy},
    {sels_hint_get_energy_tanks, sels_hint_get_energy_tanks, sels_hint_get_energy_tanks, sels_hint_get_energy_tanks, sels_hint_get_energy_tanks},
    {sels_hint_use_drift_turns, sels_hint_use_drift_turns, sels_hint_use_drift_turns, sels_hint_use_drift_turns, sels_hint_use_drift_turns},
    {sels_hint_use_pit_areas, sels_hint_use_pit_areas, sels_hint_use_pit_areas, sels_hint_use_pit_areas, sels_hint_use_pit_areas},
    {sels_hint_avoid_deathborn_and_mines, sels_hint_avoid_deathborn_and_mines, sels_hint_avoid_deathborn_and_mines, sels_hint_avoid_deathborn_and_mines, sels_hint_avoid_deathborn_and_mines},
    {sels_hint_no_guardrail, sels_hint_no_guardrail, sels_hint_no_guardrail, sels_hint_no_guardrail, sels_hint_no_guardrail},
#endif
#if VERSION == VERSION_JPN
    {sels_str_empty},
    {sels_hint_pick_up_all_capsules},
    {sels_hint_dodge_falling_boulders},
    {sels_hint_use_the_jumps},
    {sels_hint_crash_rivals_for_energy},
    {sels_hint_get_energy_tanks},
    {sels_hint_use_drift_turns},
    {sels_hint_use_pit_areas},
    {sels_hint_avoid_deathborn_and_mines},
    {sels_hint_no_guardrail},
#endif
#if VERSION == VERSION_PAL
    {sels_hint_pick_up_all_capsules, sels_hint_pick_up_all_capsules_ger, sels_hint_pick_up_all_capsules_fra, sels_hint_pick_up_all_capsules_spa, sels_hint_pick_up_all_capsules_ita},
    {sels_hint_dodge_falling_boulders, sels_hint_dodge_falling_boulders_ger, sels_hint_dodge_falling_boulders_fra, sels_hint_dodge_falling_boulders_spa, sels_hint_dodge_falling_boulders_ita},
    {sels_hint_use_the_jumps, sels_hint_use_the_jumps_ger, sels_hint_use_the_jumps_fra, sels_hint_use_the_jumps_spa, sels_hint_use_the_jumps_ita},
    {sels_hint_crash_rivals_for_energy, sels_hint_crash_rivals_for_energy_ger, sels_hint_crash_rivals_for_energy_fra, sels_hint_crash_rivals_for_energy_spa, sels_hint_crash_rivals_for_energy_ita},
    {sels_hint_get_energy_tanks, sels_hint_get_energy_tanks_ger, sels_hint_get_energy_tanks_fra, sels_hint_get_energy_tanks_spa, sels_hint_get_energy_tanks_ita},
    {sels_hint_use_drift_turns, sels_hint_use_drift_turns_ger, sels_hint_use_drift_turns_fra, sels_hint_use_drift_turns_spa, sels_hint_use_drift_turns_ita},
    {sels_hint_use_pit_areas, sels_hint_use_pit_areas_ger, sels_hint_use_pit_areas_fra, sels_hint_use_pit_areas_spa, sels_hint_use_pit_areas_ita},
    {sels_hint_avoid_deathborn_and_mines, sels_hint_avoid_deathborn_and_mines_ger, sels_hint_avoid_deathborn_and_mines_fra, sels_hint_avoid_deathborn_and_mines_spa, sels_hint_avoid_deathborn_and_mines_ita},
    {sels_hint_no_guardrail, sels_hint_no_guardrail_ger, sels_hint_no_guardrail_fra, sels_hint_no_guardrail_spa, sels_hint_no_guardrail_ita},
#endif
};

void SelS_MiniStageDisp(u8 *course_ptr) {
    char buf[256];
    FontDrawPacket story_title;
    FontDrawPacket course_title;
    struct Copy200 hints;
    s8 tempbyte;
    u32 idx;
    f32 stage_scale;
    f32 left = 0.0f;
    f32 top = 1.1e2f;
    f32 width = 1.0f;

    sels_disp_polygon_bg_common(1, 0);
    SelS_DispSpriteBG();
    if (mode_current == 9) {
        hints = *(struct Copy200 *)sels_story_chapter_hints;
        tempbyte = story_progress.chapter;
        story_title = sprite_default_packet;
        story_title.image = 0xBA16;
        story_title.x = 167.0f;
        story_title.y = 38.0f;
        story_title.z = 9.0e1f;
        story_title.flags = 0xA;
        SprToBuf(&story_title);
        sels_disp_button_guide(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
        sels_disp_course_background(course_ptr[0], 0, 1);
        if (tempbyte == 2 || tempbyte == 4 || tempbyte == 5 || tempbyte == 6) {
            stage_scale = 1.1f;
        } else {
            stage_scale = 1.5f;
        }
        stage_draw_select(1, 1, left * screen_get_fb_width(), top, width * screen_get_fb_width(),
                   (screen_get_xfb_height() - top) - 1.0e1f, stage_scale);
#if VERSION == VERSION_JPN
        sprintf(buf, sels_str_format_s, hints.words[(s8)tempbyte]);
#else
        sprintf(buf, sels_str_format_s, hints.words[tempbyte][main_language]);
#endif
        sels_disp_message_bar_sized(buf, race_select.flags & 0x40000000);
        return;
    }
    course_title = sprite_default_packet;
    course_title.image = 0x9A12;
    course_title.x = 167.0f;
    course_title.y = 38.0f;
    course_title.z = 9.0e1f;
    course_title.flags = 0xA;
    SprToBuf(&course_title);
    sels_disp_button_guide(VERSION_SELECT(0x08000000, 0x04000000, 0x08000000));
    sels_disp_next_course(course_ptr[0]);
    stage_draw_select(1, 1, (0.1f * screen_get_fb_width()), 0, (0.8f * screen_get_fb_width()),
               (0.8f * screen_get_xfb_height()), 1.3f);
#if VERSION == VERSION_JPN
    sprintf(buf, sels_str_next_course_jpn, background_course_names_by_language[course_ptr[0]][main_language]);
#else
    idx = main_language;
    sprintf(buf, sels_get_message_text(0x13, idx),
            background_course_names_by_language[course_ptr[0]][idx]);
#endif
    sels_disp_message_bar_sized(buf, race_select.flags & 0x40000000);
}

void sels_disp_next_course(u8 course) {
    FontDrawPacket packet;
    s16 group;
    s16 sel;
    s32 x;
    s32 i;
    s16 id;
    s32 selected;
    s32 tick;
    s32 glow;
    f32 t;
    s32 icon;
    s16 idx;
    f32 alpha;
    f32 pulse;

    sel = 0;
    if (mode_current != 9) {
        sels_disp_course_music_toggle(course);
    }
    id = course;
    sels_find_cup_course(id, &group, &sel);
    sels_disp_course_background(course, 0, 0);
    if (memcard_get_busy_slots() != 0) {
        return;
    }
    sels_disp_cup_icons(group, 0x44, 0x78);
    sels_disp_course_name(id);
    sels_disp_window_deco_5_courses(0x4D, 0x15C);
    for (i = 0, x = 154; i < 5; i++, x += 82) {
        GXColor add_color = {0x00, 0x00, 0x00, 0x00};
        GXColor mul_color = {0xFF, 0xFF, 0xFF, 0x00};
        selected = (i == sel);
        if (selected) {
            pulse = 40.0f * (1.0f + mathutil_sin((s32)(65536.0f * (game_frame_count % 60) / 60.0f)));
            add_color.r = add_color.g = add_color.b = pulse / 2.0f;
        }
        if (!selected) {
            mul_color.r = mul_color.g = mul_color.b = 0xA0;
        }
        if (i == sel) {
            if (((s32)game_get_submode_frames()) >= 40) {
                sels_next_course_scroll = sels_next_course_scroll + 0.3f * (sels_next_course_scroll - 41.0f);
                sels_next_course_scroll = ((sels_next_course_scroll < (0.0f)) ? (0.0f) : ((sels_next_course_scroll > (40.0f)) ? (40.0f) : sels_next_course_scroll));
            } else {
                sels_next_course_scroll = 40.0f;
            }
            if ((((s32)game_get_submode_frames()) > 75) ? 0 : (((s32)game_get_submode_frames()) >= 60)) {
                tick = ((s32)game_get_submode_frames()) - 60;
                /* the frame number becomes the angle in place, as `t` does in sels_disp_param_graph */
                t = tick % 30;
                t = 65536.0f * t / 30.0f;
                glow = 255.0f * mathutil_sin((s32)t);
            } else {
                glow = 0;
            }
            if (((s32)game_get_submode_frames()) >= 190) {
                sels_next_course_scale = sels_next_course_scale + 0.5f * (0.05f - sels_next_course_scale);
                sels_next_course_scale = ((sels_next_course_scale < (0.05f)) ? (0.05f) : ((sels_next_course_scale > (1.0f)) ? (1.0f) : sels_next_course_scale));
            } else {
                sels_next_course_scale = 1.0f;
            }
            alpha = (40.0f - sels_next_course_scroll) / 40.0f;
            packet = sprite_default_packet;
            packet.image = 0xA10D;
            packet.x = x - (40.0f + sels_next_course_scroll);
            packet.y = 366.0f - (40.0f + sels_next_course_scroll);
            packet.z = 35.0f;
            packet.alpha = alpha;
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = 0xA10D;
            packet.x = x + (40.0f + sels_next_course_scroll);
            packet.y = 366.0f - (40.0f + sels_next_course_scroll);
            packet.z = 35.0f;
            packet.flags = 0x80007;
            packet.alpha = alpha;
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = 0xA10D;
            packet.x = x - (40.0f + sels_next_course_scroll);
            packet.y = 366.0f + (40.0f + sels_next_course_scroll);
            packet.z = 35.0f;
            packet.flags = 0x10000D;
            packet.alpha = alpha;
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = 0xA10D;
            packet.x = x + (40.0f + sels_next_course_scroll);
            packet.y = 366.0f + (40.0f + sels_next_course_scroll);
            packet.z = 35.0f;
            packet.flags = 0x18000F;
            packet.alpha = alpha;
            SprToBuf(&packet);

            if (sels_next_course_scale > 0.060000002f) {
                packet = sprite_default_packet;
                packet.image = 0xA10C;
                packet.x = x;
                packet.y = 366.0f;
                packet.z = 35.0f;
                packet.scale_x *= (2.0f - alpha) / sels_next_course_scale;
                packet.scale_y *= (2.0f - alpha) * sels_next_course_scale;
                packet.flags = 10;
                packet.alpha = alpha;
                packet.color_add.r = packet.color_add.g = packet.color_add.b = (((128.0f * (1.0f - sels_next_course_scale) + glow) < (0.0f)) ? (0.0f) : (((128.0f * (1.0f - sels_next_course_scale) + glow) > (255.0f)) ? (255.0f) : (128.0f * (1.0f - sels_next_course_scale) + glow)));
                SprToBuf(&packet);
            }
        }
        idx = sels_get_cup_course(group, i);
        if (race_select.cup == 0) {
            idx = race_select.course;
        }
        icon = background_venue_ids[background_index_by_course[idx]];

        packet = sprite_default_packet;
        packet.x = x;
        packet.y = 366.0f;
        packet.z = 60.0f;
        packet.flags = 10;
        packet.image = 0xA100;
        sprite_set_cell_grid(0, 0, 0x48, 0x48, 7, 2);
        sprite_set_cell(&packet, packet.image, (icon - 1) % 7, (icon - 1) / 7);
        packet.color_add = add_color;
        packet.color = mul_color;
        SprToBuf(&packet);

        packet = sprite_default_packet;
        packet.image = 0xA10E;
        packet.x = x;
        packet.y = 366.0f;
        packet.z = 50.0f;
        packet.color_add = add_color;
        packet.flags = 10;
        SprToBuf(&packet);

        packet = sprite_default_packet;
        packet.image = SEL_IMAGE(0xA12F);
        packet.x = x;
        packet.y = 366.0f;
        packet.z = 40.0f;
        packet.flags = 10;
        SprToBuf(&packet);
    }
    if (sel != -1) {
        sels_disp_course_difficulty(id);
    }
}

static inline void sels_set_time_left_color(GXColor color) {
    font_set_color(color);
}

static const GXColor sels_time_left_color_yellow = {0xFF, 0xE6, 0x00, 0x00};

static const GXColor sels_time_left_color_white = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor sels_time_left_color_red = {0xFF, 0x00, 0x00, 0x00};

void sels_disp_time_left(void) {
    s32 seconds;
    f32 scratch_float;
    u32 tens;
    u32 ones;
    s32 is_warning;
    u32 tens_digit;
    f32 glow_alpha;
    u32 ones_digit;
    FontDrawPacket packet;
    GXColor color, normal, accent, warning;
    GXColor warningStart, warningEnd, normalStart, normalEnd;
    s32 time_left;
    s32 time_left_again;
    f32 pulse_sin;
    time_left = sels_get_time_left();
    if ((u32)(time_left + 0x10000) != 65535) {
        time_left_again = sels_get_time_left();
        seconds = (u32)time_left_again / 60 + 1;
    } else {
        seconds = 0;
    }
    normal = sels_time_left_color_yellow;
    accent = sels_time_left_color_white;
    warning = sels_time_left_color_red;
    pulse_sin = mathutil_sin((s32)(65536.0f * (sels_get_time_left() % 60 % 120) / 120.0f));
    is_warning = 0;
    if ((race_select.flags & 0x40000000) != 0) {
        if (seconds > 99) {
            tens = 9;
            ones = 9;
        } else {
            tens = (seconds / 10) & 0xFF;
            ones = (seconds % 10) & 0xFF;
        }
        switch (mode_current_submode) {
        case 16: case 24:
            if (seconds < 10) is_warning = 1;
            break;
        case 15: case 18: case 19: case 23:
            if (seconds < 6) is_warning = 1;
            break;
        case 14:
            if (seconds < 4) is_warning = 1;
            break;
        }
        if (is_warning != 0) {
            scratch_float = (1.0f - pulse_sin);
            warningEnd = accent;
            warningStart = warning;
            color = color_blend(&warningStart, &warningEnd, scratch_float);
        } else {
            scratch_float = (1.0f - pulse_sin);
            normalEnd = accent;
            normalStart = normal;
            color = color_blend(&normalStart, &normalEnd, scratch_float);
        }
        packet = sprite_default_packet;
        packet.image = (0x10000 - 25064);
        packet.x = 536.0f;
        packet.y = 10.0f;
        packet.z = 15.0f;
        SprToBuf((FontDrawPacket *)&packet);
        font_reset();
        scratch_float = 561.0f;
        font_set_pos(scratch_float, 35.0f);
        font_set_align(9);
        font_set_type(37);
        sels_set_time_left_color(color);
        scratch_float = 13.0f;
        font_set_z(scratch_float);
        tens_digit = (tens & 0xFF);
        font_printf(sels_str_format_1d, tens_digit);
        font_set_type(38);
        scratch_float = 561.0f;
        font_set_pos(scratch_float, 35.0f);
        sels_set_time_left_color(normal);
        scratch_float = 11.0f;
        font_set_z(scratch_float);
        scratch_float = 0.3f;
        glow_alpha = (scratch_float + (0.4f * pulse_sin));
        scratch_float = glow_alpha;
        font_set_alpha(scratch_float);
        font_printf(sels_str_format_1d, tens_digit);
        font_reset();
        scratch_float = 599.0f;
        font_set_pos(scratch_float, 35.0f);
        font_set_align(9);
        font_set_type(37);
        sels_set_time_left_color(color);
        scratch_float = 13.0f;
        font_set_z(scratch_float);
        ones_digit = (ones & 0xFF);
        font_printf(sels_str_format_1d, ones_digit);
        font_set_type(38);
        scratch_float = 599.0f;
        font_set_pos(scratch_float, 35.0f);
        sels_set_time_left_color(normal);
        scratch_float = 11.0f;
        font_set_z(scratch_float);
        scratch_float = glow_alpha;
        font_set_alpha(scratch_float);
        font_printf(sels_str_format_1d, ones_digit);
    }
}

char sels_str_no_data[0x8] = "NO DATA";
char sels_str_time_format[0xF] = "%02d;%02d<%03d";
#if VERSION == VERSION_USA
char sels_caption_very_heavy_load[16] = "Very Heavy Load";
char sels_caption_very_heavy_load_jpn[0x9] = "\222\264\217d\227\312\213\211";
#endif

void sels_disp_separator_bar(s32 x, s32 y, s32 width, s32 alternate) {
    FontDrawPacket setup;
    FontDrawPacket packet;
    s32 total;
    s32 i;
    s32 count;

    setup = sprite_default_packet;
    setup.image = alternate ? (0x10000 - 0x61FF) : (0x10000 - 0x68F8);
    setup.y = y;
    setup.z = 6.0e1f;

    count = width - 0x18;
    packet = setup;
    packet.x = x;
    sprite_set_image_rect(&packet, setup.image, 0, 0, 0xC, 4);
    SprToBuf(&packet);

    packet = setup;
    total = x + width;
    packet.x = total;
    sprite_set_image_rect(&packet, setup.image, 0, 0, 0xC, 4);
    packet.flags = 0x80007;
    SprToBuf(&packet);

    i = 0;

    while (i < count / bitmap_get_image_width(setup.image)) {
        packet = setup;
        packet.x = x + 0xC + i * bitmap_get_image_width(setup.image);
        sprite_set_image_rect(&packet, setup.image, 0, 4, 0x10, 4);
        SprToBuf(&packet);
        i++;
    }

    packet = setup;
    packet.x = x + 0xC + i * bitmap_get_image_width(setup.image);
    sprite_set_image_rect(&packet, setup.image, 0, 4, ((total - 0xC) - packet.x), 4);
    SprToBuf(&packet);

    packet = setup;
    packet.x = (x + 0xC);
    packet.z -= 0.1f;
    sprite_set_image_rect(&packet, setup.image, 0xC, 0, 4, 4);
    SprToBuf(&packet);
    packet.x += 9.0f;
    SprToBuf(&packet);
    packet.x += 19.0f;
    SprToBuf(&packet);
    packet.x += 9.0f;
    SprToBuf(&packet);

    packet = setup;
    packet.x = (total - 0x34);
    packet.z -= 0.1f;
    sprite_set_image_rect(&packet, setup.image, 0xC, 0, 4, 4);
    SprToBuf(&packet);
    packet.x += 9.0f;
    SprToBuf(&packet);
    packet.x += 19.0f;
    SprToBuf(&packet);
    packet.x += 9.0f;
    SprToBuf(&packet);

    if (width > 0x15E) {
        packet = setup;
        packet.x = (x + 0x100);
        packet.z -= 0.1f;
        sprite_set_image_rect(&packet, setup.image, 0xC, 0, 4, 4);
        SprToBuf(&packet);
        packet.x += 9.0f;
        SprToBuf(&packet);
        packet.x += 19.0f;
        SprToBuf(&packet);
        packet.x += 9.0f;
        SprToBuf(&packet);
    }
}


// Draws the background pictures bg_obj, bg_obj_deco and bg_obj_deco2.
static const GXColor sels_ac_bg_obj_color = {0x00, 0xFF, 0xFF, 0x00};

static const GXColor sels_ac_bg_obj_deco_color = {0x00, 0xFF, 0xFF, 0x00};

static const GXColor sels_ac_bg_obj_deco2_color = {0x00, 0xFF, 0xFF, 0x00};

void sels_disp_ac_bg_objects(void) {
    FontDrawPacket config;

    config = sprite_default_packet;
    config.image = 0x9E1C;
    config.x = 3.2e2f;
    config.y = 172.0f;
    config.z = 3.0e2f;
    config.alpha = 0.3f;
    config.color = sels_ac_bg_obj_color;
    config.flags = 0xF;
    SprToBuf(&config);

    config.flags = 0x8000D;
    SprToBuf(&config);

    config.flags = 0x100007;
    SprToBuf(&config);

    config.flags = 0x180005;
    SprToBuf(&config);

    config = sprite_default_packet;
    config.image = 0x9E1D;
    config.x = 44.0f;
    config.y = 172.0f;
    config.z = 2.0e2f;
    config.color = sels_ac_bg_obj_deco_color;
    config.alpha = 0.3f;
    config.flags = 0xD;
    SprToBuf(&config);

    config.flags = 0x100005;
    SprToBuf(&config);

    config = sprite_default_packet;
    config.image = 0x9E1E;
    config.x = 596.0f;
    config.y = 172.0f;
    config.z = 2.0e2f;
    config.color = sels_ac_bg_obj_deco2_color;
    config.alpha = 0.3f;
    config.flags = 0xF;
    SprToBuf(&config);

    config.flags = 0x100007;
    SprToBuf(&config);
}


static const GXColor sels_ac_card_absent_color = {0x40, 0x40, 0x40, 0x00};

static const GXColor sels_ac_card_present_color = {0xA0, 0xFF, 0xFF, 0x00};

void sels_disp_ac_card_icons(void) {
    FontDrawPacket data;
    GXColor value;

    data = sprite_default_packet;
    data.image = 0x9E0A;
    data.x = 53.0f;
    data.y = 389.0f;
    data.z = 6.0e1f;
    data.flags = 10;
    SprToBuf(&data);

    data = sprite_default_packet;
    data.x = 587.0f;
    data.y = 389.0f;
    data.z = 6.0e1f;
    if (memcard_is_card_inserted(1) == 0) {
        value = sels_ac_card_absent_color;
        data.color = value;
    }

    data.image = 0x9E0C;
    data.flags = 10;
    SprToBuf(&data);
    if (memcard_is_card_inserted(1) != 0) {
        data.image = 0x9E26;
        data.color = sels_ac_card_present_color;
        data.alpha = 0.65f;
        data.z += 5.0f;
        SprToBuf(&data);
    }
}


static const GXColor sels_ac_card_light_left_color = {0xFF, 0x94, 0x15, 0x00};

static const GXColor sels_ac_card_light_right_color = {0x00, 0xFF, 0x00, 0x00};

void sels_disp_ac_card_lights(void) {
	FontDrawPacket p;

	p = sprite_default_packet;
	p.image = 0x10000 - 25055;
	p.x = 62.0f;
	p.y = 396.0f;
	p.z = 80.0f;
	p.alpha = 0.3f;
	p.flags = 10;
	p.color = sels_ac_card_light_left_color;
	p.color_add.r = p.color_add.g = p.color_add.b = 160.0f * (1.0f + mathutil_sin((s32)(65536.0f * (game_frame_count % 120) / 120.0f))) / 2.0f;
	p.alpha = 0.3f;
	SprToBuf(&p);

	if (memcard_is_card_inserted(1)) {
		p = sprite_default_packet;
		p.image = 0x10000 - 25055;
		p.x = 578.0f;
		p.y = 396.0f;
		p.z = 80.0f;
		p.flags = 0x8000A;
		p.color = sels_ac_card_light_right_color;
		p.color_add.r = p.color_add.g = p.color_add.b = 80.0f * (1.0f + mathutil_sin((s32)(65536.0f * (game_frame_count % 120) / 120.0f))) / 2.0f;
		p.alpha = 0.3f;
		SprToBuf(&p);
	}
}

void sels_disp_ax_course_record(s32 x, s32 y) {
    sels_disp_ax_course_record_window(x, y, 0xA204, 31);
}

#if VERSION == VERSION_USA
char sels_caption_heavy_load[11] = "Heavy Load";
char sels_caption_heavy_load_jpn[8] = "\217d\227\312\213\211\000";
char sels_caption_medium_load[12] = "Medium Load";
char sels_caption_medium_load_jpn[8] = "\222\206\227\312\213\211\000";
char sels_caption_light_load[11] = "Light Load";
char sels_caption_light_load_jpn[8] = "\214y\227\312\213\211\000";
char sels_caption_very_light_load[16] = "Very Light Load";
char sels_caption_very_light_load_jpn[12] = "\222\264\214y\227\312\213\211\000\000\000";
#elif VERSION == VERSION_PAL
char sels_caption_very_heavy_load[] = "Very Heavy Load";
char sels_caption_very_heavy_load_ger[] = "Sehr schwer";
char sels_caption_very_heavy_load_fra[] = "Tr\350s lourd";
char sels_caption_very_heavy_load_spa[] = "Muy pesada";
char sels_caption_very_heavy_load_ita[] = "Carico molto pesante";
char sels_caption_very_heavy_load_jpn[] = "\222\264\217d\227\312\213\211";
char sels_caption_heavy_load[] = "Heavy Load";
char sels_caption_heavy_load_ger[] = "Schwer";
char sels_caption_heavy_load_fra[] = "Lourd";
char sels_caption_heavy_load_spa[] = "Pesada";
char sels_caption_heavy_load_ita[] = "Carico pesante";
char sels_caption_heavy_load_jpn[] = "\217d\227\312\213\211";
char sels_caption_medium_load[] = "Medium Load";
char sels_caption_medium_load_ger[] = "Mittelschwer";
char sels_caption_medium_load_fra[] = "Poids moyen";
char sels_caption_medium_load_spa[] = "Normal";
char sels_caption_medium_load_ita[] = "Carico medio";
char sels_caption_medium_load_jpn[] = "\222\206\227\312\213\211";
char sels_caption_light_load[] = "Light Load";
char sels_caption_light_load_ger[] = "Leicht";
char sels_caption_light_load_fra[] = "L\351ger";
char sels_caption_light_load_spa[] = "Ligera";
char sels_caption_light_load_ita[] = "Carico leggero";
char sels_caption_light_load_jpn[] = "\214y\227\312\213\211";
char sels_caption_very_light_load[] = "Very Light Load";
char sels_caption_very_light_load_ger[] = "Sehr leicht";
char sels_caption_very_light_load_fra[] = "Tr\350s l\351ger";
char sels_caption_very_light_load_spa[] = "Muy ligera";
char sels_caption_very_light_load_ita[] = "Carico molto leggero";
char sels_caption_very_light_load_jpn[] = "\222\264\214y\227\312\213\211";
#else
char sels_caption_very_heavy_load[] = "Ultra Heavy Class";
char sels_caption_very_heavy_load_jpn[] = "\222\264\217d\227\312\213\211";
char sels_caption_heavy_load[] = "Heavy Class";
char sels_caption_heavy_load_jpn[] = "\217d\227\312\213\211";
char sels_caption_medium_load[] = "Middle Class";
char sels_caption_medium_load_jpn[] = "\222\206\227\312\213\211";
char sels_caption_light_load[] = "Light Class";
char sels_caption_light_load_jpn[] = "\214y\227\312\213\211";
char sels_caption_very_light_load[] = "Ultra Light Class";
char sels_caption_very_light_load_jpn[] = "\222\264\214y\227\312\213\211";
#endif


/* ax_get_dummy_course_record's output: the course record (time, machine and its parts) */
typedef struct {
    u8 minutes;
    u8 seconds;
    u16 ms;
    u8 car[4];  /* [0] machine id (41+ = custom, then three part ids) */
    u8 balance;       /* 0-100, the bar position */
    u8 stock_car;       /* cell of the 6x7 sheet at 0xA000 */
    u16 max_speed;
    u8 pad_C[0xC];
    u16 valid;
} RecordTime;


extern void ax_get_dummy_course_record(u8, RecordTime *);
extern void sprite_skew_callback(const FontDrawPacket *, FontVertex *);
/* retail evaluates the scales before the language argument, so they precede it (same registers);
 * sel_static_disp.c's definitions list them later. Both callees still match with this order. */
/* Parameter order from the call sites: retail evaluates the two scale floats before the
 * language argument, so they precede it (the GPR and FPR argument numbering is unchanged;
 * the definitions still match in this order). */

/* the course record panel at (x, y): with no record (or the default 8'44"287), a box the size of `image`
 * with a centred message; otherwise `image`, the time, the bar, the machine (with its parts when custom)
 * and the cell from stock_car */
static const GXColor sels_ax_record_empty_window_color = {0x80, 0x80, 0x80, 0xFF};

static const GXColor sels_ax_record_bar_color = {0x00, 0xFF, 0x00, 0xFF};

void sels_disp_ax_course_record_window(s32 x, s32 y, u32 image, s32 y_offset) {
    FontDrawPacket packet;
    RecordTime rec;
    s16 a;
    s16 b;
    s32 row;
    s32 col;
    u8 machine;
    s32 top;
    f32 offset;

    sels_find_cup_course(race_select.course, &a, &b);
    ax_get_dummy_course_record((a - 6) * 6 + b, &rec);
    if (rec.valid == 0 || (rec.minutes == 8 && rec.seconds == 44 && rec.ms == 287)) {
        packet = sprite_default_packet;
        packet.image = 12;
        packet.x = x;
        top = y + y_offset;
        packet.y = top;
        packet.z = 50.0f;
        packet.color = sels_ax_record_empty_window_color;
        sprite_draw_nine_slice(&packet, bitmap_get_image_width(image), bitmap_get_image_height(image), 8.0f, 8.0f);
        font_reset();
        font_set_type(5);
        font_enable_flags(0x80000000);
        font_set_vertex_callback(sprite_skew_callback);
        font_set_vertex_callback_param(5.0f);
        font_set_align(9);
        font_set_pos(x + bitmap_get_image_width(image) / 2, top + bitmap_get_image_height(image) / 2);
        font_printf((const char *)&sels_str_no_data);
        return;
    }

    packet = sprite_default_packet;
    packet.image = image;
    packet.x = x;
    packet.y = y + y_offset;
    packet.z = 50.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x9E05;
    packet.flags = 5;
    packet.x = x + 169;
    packet.y = y + 37;
    packet.z = 0.11f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x9E04;
    packet.flags = 6;
    offset = 24.0f * (rec.balance / 100.0f);
    packet.x = (x + 173) + offset;
    packet.y = y + 36;
    packet.z = 0.09f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x9E28;
    packet.flags = 5;
    packet.u0 = 0.0f;
    packet.u1 = 1.0f;
    packet.v0 = 0.5f;
    packet.v1 = 0.625f;
    packet.x = x + 62;
    packet.y = y + 59;
    packet.scale_x = 1.0f;
    packet.scale_y = 0.125f;
    packet.z = 0.09f;
    packet.color = sels_ax_record_bar_color;
    SprToBuf(&packet);

    font_reset();
    font_enable_flags(0x80000000);
    font_set_align(0);
    font_set_type(0x24);
    font_set_z(0.09f);
    font_set_scale(0.86f, 0.86f);
    font_set_pos(x + 74, y + 70);
    font_printf((const char *)sels_str_time_format, rec.minutes, rec.seconds, rec.ms);

    machine = rec.car[0];
    if (machine < 41) {
        packet = sprite_default_packet;
        row = machine / 6;
        col = machine % 6;
        packet.image = 0x9E2D;
        packet.flags = 10;
        packet.u0 = 0.16666667f * col;
        packet.u1 = 0.16666667f * (col + 1);
        packet.v0 = 0.14285715f * row;
        packet.v1 = 0.14285715f * (row + 1);
        packet.x = x + 29;
        packet.y = y + 60;
        packet.scale_x = 0.13333334f;
        packet.scale_y = 0.11428572f;
        packet.z = 0.09f;
        SprToBuf(&packet);
        sels_disp_car_name_z(x + 132, y + 45, 10, rec.car[0], 0.6f, 0.6f,
                    main_language, 0, 0, 6.0f);
    } else {
        packet = sprite_default_packet;
        packet.image = 0x9E2D;
        packet.flags = 10;
        packet.u0 = 0.8333334f;
        packet.u1 = 1.0f;
        packet.v0 = 0.8571429f;
        packet.v1 = 1.0f;
        packet.x = x + 29;
        packet.y = y + 60;
        packet.scale_x = 0.13333334f;
        packet.scale_y = 0.11428572f;
        packet.z = 0.09f;
        SprToBuf(&packet);
        sels_disp_car_name_by_parts(x + 132, y + 46, 10, rec.car[0], 0.49f, 0.49f,
                    main_language, rec.car[1], rec.car[2], rec.car[3], 6.0f);
    }

    packet = sprite_default_packet;
    row = rec.stock_car / 6;
    col = rec.stock_car % 6;
    packet.image = 0xA000;
    packet.flags = 10;
    packet.u0 = 0.16666667f * col;
    packet.u1 = 0.16666667f * (col + 1);
    packet.v0 = 0.14285715f * row;
    packet.v1 = 0.14285715f * (row + 1);
    packet.x = x + 226;
    packet.y = y + 60;
    packet.scale_x = 0.062222224f;
    packet.scale_y = 0.053333335f;
    packet.z = 0.09f;
    SprToBuf(&packet);
}

/* Labels aligned like the player icon beside them. */
static const SelPlayerNameText sels_str_default_name_gomiokatamaki = {"\202\262\202\335\202\250\202\251\202\275\202\334\202\253\201\232"};

static const SelPlayerTitleText sels_str_default_title_kohitsuji_license = {"\202\261\202\320\202\302\202\266\202\314\202Q\202P\213\211\203\211\203C\203Z\203\223\203X\201\232"};

void sels_disp_own_player_name(void *ctx) {
    SelPlayerNameText name = sels_str_default_name_gomiokatamaki;
    SelPlayerTitleText text = sels_str_default_title_kohitsuji_license;
    FontDrawPacket packet;
    int n;
    u32 format = 9;
    char *namep = name.s;
    char *textp = text.s;

    n = car_get_own_player_index();

    packet = sprite_default_packet;
    packet.image = 12;
    packet.flags = 5;
    packet.x = 360.0f;
    packet.y = 68.0f;
    packet.z = 0.09f;
    sprite_draw_nine_slice(&packet, 260.0f, 30.0f, 8.0f, 8.0f);

    packet = sprite_default_packet;
    packet.image = 0x9E14;
    sprite_set_cell_grid(0, 0, 24, 20, 2, 2);
    sprite_set_cell(&packet, packet.image, n % 2, n / 2);
    packet.x = 365.0f;
    packet.y = 83.0f;
    packet.z = 0.08f;
    packet.scale_x *= 0.75f;
    packet.scale_y *= 0.75f;
    packet.flags = format;
    SprToBuf(&packet);

    font_reset();
    font_set_pos(388.0f, 83.0f);
    SET_TEXT_ALIGN(format);
    font_set_scale(0.5833333f, 0.5833333f);
    font_set_style(2);
    font_enable_flags(0x40000000);
    font_set_space_scale(0.5f);
    font_print_fit_width(72.0f, namep);

    packet = sprite_default_packet;
    packet.x = 476.0f;
    packet.y = 83.0f;
    packet.z = 0.08f;
    packet.flags = 10;
    packet.image = 0x9500;
    sprite_draw_rank_icon(&packet, 0);

    font_reset();
    font_set_pos(488.0f, 83.0f);
    SET_TEXT_ALIGN(format);
    font_set_scale(0.5833333f, 0.5833333f);
    font_set_style(2);
    font_enable_flags(0x40000000);
    font_set_space_scale(0.5f);
    font_print_fit_width(124.0f, textp);
}

extern void sels_get_car_params(s16, s16, void *);
extern void sels_disp_param_graph(s16, s16, s16, MachineParameterRecord *, s32, GXColor, FontVertexCallback, f32);

// Draws nothing when arg4 is 1 (car unavailable).
static const GXColor sels_car_param_graph_color = {0xFF, 0xFF, 0x00, 0x00};

void sels_disp_car_param_graph(s16 x, s16 y, s16 car, s16 player, s32 unavailable) {
    MachineParameterRecord display_data;
    GXColor color;

    if (unavailable != 1) {
        sels_get_car_params(car, player, &display_data);
        color = sels_car_param_graph_color;
        sels_disp_param_graph(x, y, 2, &display_data, 0x9e20, color, 0, 0.5f);
    }
}


extern MachineParameterRecord *parts_calc_car_parameters(s16 body, s16 cockpit, s16 booster, MachineParameterRecord *out);

void sels_get_car_params(s16 car, s16 player, void *params) {
    MachineRecord *base;
    MachineRecord *entry;

    if (car >= 0x29) {
        base = sels_get_machine_records();
        if (base == game_get_machine_records_ptr()) {
            entry = &base[player];
        } else {
            entry = &base[car - 0x29];
        }
        if ((entry->flags & 0x40000000) != 0) {
            parts_calc_car_parameters(entry->parts[0].id, entry->parts[1].id,
                        entry->parts[2].id, params);
        } else {
            mem_util_copy(params,
                        &machine_parameters.entries[entry->car],
                        sizeof(MachineParameterRecord));
        }
    } else {
        mem_util_copy(params, &machine_parameters.entries[car],
                    sizeof(MachineParameterRecord));
    }
}


extern f32 mathutil_sqrt(f32);  /* square root */

static inline f32 sels_clamp(f32 x, f32 lo, f32 hi) {
    f32 r;
    if (x < lo) {
        r = lo;
    } else if (x > hi) {
        r = hi;
    } else {
        r = x;
    }
    return r;
}

void sels_disp_param_graph(s16 x, s16 y, s16 z, MachineParameterRecord *rec, s32 image, GXColor tint, FontVertexCallback callback, f32 alpha) {
    GXColor color;
    FontDrawPacket packet;
    f32 dx;
    f32 dz;
    f32 t;
    f32 a;
    f32 b;
    f32 d;
    f32 len;
    f32 weight;
    f32 h;      /* level from unk_44 */
    f32 left;
    f32 right;
    f32 g;
    f32 w;      /* weight term, then the bottom level */

    color = tint;

    t = sels_clamp(rec->damage_scale, 0.4f, 1.3f);
    t = (t - 0.4f) / 0.9f;
    t = sels_clamp(t, 0.0f, 1.0f);
    t = 1.0f + 5.0f * (1.0f - t);
    h = sels_clamp(t, 0.0f, 5.0f);

    d = 0.45f - rec->accel_power;
    b = rec->top_speed_factor - 0.1f;
    a = d;
    if (d < 0.0f) {
        a *= 0.25f;
        b *= 0.75f;
    }
    a += 1.0f;
    b += 1.0f;
    a = b * a - 1.0f;
    t = 0.5f + 2.5f * a;
    t = sels_clamp(t, 0.1f, 1.0f);
    left = t;
    if (t < 0.5f) {
        left *= 0.7f;
    }

    left *= 5.0f;
    dx = 0.5f * (rec->corner_pos[0].x + rec->corner_pos[2].x);
    dz = 0.5f * (rec->corner_pos[2].z - rec->corner_pos[0].z);
    w = (rec->weight - 700.0f) / 1700.0f;
    g = 1.0f + (rec->steer_torque - 70.0f) / 130.0f;
    len = mathutil_sqrt(dx * dx + dz * dz);
    weight = rec->weight;
    len = weight * len / 9000.0f;
    w = sels_clamp(0.8f * (g - w - len), 0.0f, 1.0f);
    w *= 5.0f;

    t = (weight - 200.0f) / 2800.0f;
    t = sels_clamp(t, 0.0f, 0.75f);
    t = rec->accel_power * (1.35f - t);
    t = sels_clamp(t, 0.3f, 0.7f);
    t = (t - 0.3f) / 0.39999998f;
    t = sels_clamp(t, 0.0f, 1.0f);
    t = 1.0f + 5.0f * t;
    right = sels_clamp(t, 0.0f, 5.0f);

    if (image == 18) {
        h *= 3.0f;
        left *= 3.0f;
        right *= 3.0f;
    }

    packet = sprite_default_packet;
    packet.image = image;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.flags = 0x8000D;
    packet.scale_x = left / 5.0f;
    packet.scale_y = h / 5.0f;
    packet.color = color;
    packet.alpha = alpha;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x4000000;
    }
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = image;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.flags = 15;
    packet.scale_x = right / 5.0f;
    packet.scale_y = h / 5.0f;
    packet.color = color;
    packet.alpha = alpha;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x4000000;
    }
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = image;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.flags = 0x180005;
    packet.scale_x = left / 5.0f;
    packet.scale_y = w / 5.0f;
    packet.color = color;
    packet.alpha = alpha;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x4000000;
    }
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = image;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.flags = 0x100007;
    packet.scale_x = right / 5.0f;
    packet.scale_y = w / 5.0f;
    packet.color = color;
    packet.alpha = alpha;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x4000000;
    }
    SprToBuf(&packet);
}

extern void emb_projection_init(void *projectors, int count);
extern void car_free_emblem_models(void* object);

typedef struct {
    s16 first;
    u16 pad;
    const char *vals[6];
} WeightClassRow;

typedef struct {
    WeightClassRow e[5];
} EntryTable;

/* A threshold and its label in English, German, French, Spanish, Italian, Japanese. */
typedef struct {
    u32 value;
    char *text[6];
} TextRow;

static const TextRow sels_weight_class_text_rows[] = {
#if VERSION != VERSION_PAL
    {0x0AF00000U, {sels_caption_very_heavy_load, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_very_heavy_load_jpn}},
    {0x07080000U, {sels_caption_heavy_load, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_heavy_load_jpn}},
    {0x04B00000U, {sels_caption_medium_load, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_medium_load_jpn}},
    {0x03200000U, {sels_caption_light_load, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_light_load_jpn}},
    {0x00000000U, {sels_caption_very_light_load, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_very_light_load_jpn}},
#else
    {0x0AF00000U, {sels_caption_very_heavy_load, sels_caption_very_heavy_load_ger, sels_caption_very_heavy_load_fra, sels_caption_very_heavy_load_spa, sels_caption_very_heavy_load_ita, sels_caption_very_heavy_load_jpn}},
    {0x07080000U, {sels_caption_heavy_load, sels_caption_heavy_load_ger, sels_caption_heavy_load_fra, sels_caption_heavy_load_spa, sels_caption_heavy_load_ita, sels_caption_heavy_load_jpn}},
    {0x04B00000U, {sels_caption_medium_load, sels_caption_medium_load_ger, sels_caption_medium_load_fra, sels_caption_medium_load_spa, sels_caption_medium_load_ita, sels_caption_medium_load_jpn}},
    {0x03200000U, {sels_caption_light_load, sels_caption_light_load_ger, sels_caption_light_load_fra, sels_caption_light_load_spa, sels_caption_light_load_ita, sels_caption_light_load_jpn}},
    {0x00000000U, {sels_caption_very_light_load, sels_caption_very_light_load_ger, sels_caption_very_light_load_fra, sels_caption_very_light_load_spa, sels_caption_very_light_load_ita, sels_caption_very_light_load_jpn}},
#endif
};

char *sels_get_weight_class_text(f32 farg0, s16 language, char *buffer) {
    EntryTable tbl;
    WeightClassRow* p;
    s16 i;

    tbl = *(const EntryTable*)sels_weight_class_text_rows;
    p = tbl.e;
    i = 0;
    while (1) {
        if (farg0 >= p->first) {
            strcpy(buffer, tbl.e[i].vals[language]);
            return buffer;
        }
        p++;
        i++;
    }
}

const char *sels_get_message_text(s16 id, s16 language) {
    return (const char *)sels_message_texts.text[id][language];
}

// Clear the emblem projection pointers.
void sels_clear_emb_projections(void) {
    sels_emb_projections[0] = NULL;
    sels_emb_projections[1] = NULL;
    sels_emb_projections[2] = NULL;
    sels_emb_projections[3] = NULL;
    sels_emb_projections[4] = NULL;
    sels_emb_projections[5] = NULL;
    sels_emb_projections[6] = NULL;
    sels_emb_projections[7] = NULL;
}

// Load the selected display resource, store its handle, and activate it.
void sels_alloc_emb_projection(u8 slot_arg) {
    u32 selected_slot = slot_arg & 0xFF;

    sels_emb_projections[selected_slot] =
        (SelEmbProjection *)alloc_from_heap(__OSCurrHeap, 0x10440, sels_str_file_sel_static_disp, VERSION_SELECT(5369, 5412, 5343));
    emb_projection_init(sels_emb_projections[selected_slot], (1));
}

// The emblem projection of a slot.
SelEmbProjection *sels_get_emb_projection(u8 slot) {
    return sels_emb_projections[slot];
}

void sels_free_emb_projections(void) {
    s32 offset;
    u8 i;
    void *proj;

    i = 0;
    while (i < 8U) {
        offset = (i * 4) & 0x3FC;
        proj = *(void **)((u8 *)sels_emb_projections + offset);
        if (proj != NULL) {
            alloc_free_to_heap(__OSCurrHeap, (proj), (const char *)(&sels_str_file_sel_static_disp), VERSION_SELECT(5387, 5430, 5361));
        }
        *(void **)((u8 *)sels_emb_projections + offset) = NULL;
        i += 1;
            }
}

// Clear the pointers to the car models that emblems are placed on.
void sels_clear_emblem_car_models(void) {
    sels_emblem_car_models[0] = 0;
    sels_emblem_car_models[1] = 0;
    sels_emblem_car_models[2] = 0;
    sels_emblem_car_models[3] = 0;
    sels_emblem_car_models[4] = 0;
    sels_emblem_car_models[5] = 0;
    sels_emblem_car_models[6] = 0;
    sels_emblem_car_models[7] = 0;
}

// Allocate and initialize the static-display resource for a byte-sized slot.
void sels_alloc_emblem_car_model(u8 slot_arg) {
    u32 slot = slot_arg & 0xFF;
    void **car_models = sels_emblem_car_models;

    car_models[slot] =
        alloc_from_heap(__OSCurrHeap, 0x440, sels_str_file_sel_static_disp, VERSION_SELECT(5416, 5459, 5390));
    mem_util_set(car_models[slot], 0, 0x440);
}

// Look up the static-display object stored in the caller-selected byte slot.
void *sels_get_emblem_car_model(u8 slot) {
    return sels_emblem_car_models[slot & 0xFF];
}

typedef struct {
    char pad[0x3A4];
    u32 emblem_models;
} FnObject;

// Free the car models that emblems are placed on.
void sels_free_emblem_car_models(void) {
    u8 slot;

    for (slot = 0; slot < 8; slot++) {
        if (sels_emblem_car_models[slot] != 0) {
            if (((FnObject *)sels_emblem_car_models[slot])->emblem_models != 0) {
                car_free_emblem_models((void *)sels_emblem_car_models[slot]);
            }
            alloc_free_to_heap(__OSCurrHeap, (void *)((sels_emblem_car_models[slot])), (const char *)(sels_str_file_sel_static_disp), VERSION_SELECT(5438, 5481, 5412));
        }
        sels_emblem_car_models[slot] = 0;
    }
}

u32 sels_is_vs_setting_disabled(s16 row) {
    switch (row) {
    case 4:
        return 1;
    case 6:
        if (race_select.player_num == 3) {
            break;
        }
        return 1;
    case 3:
        if (race_select.player_num == 4) {
            return 1;
        }
        break;
    case 7:
        if (race_select.player_num == 2) {
            break;
        }
        return 1;
    case 5:
        return 1;
    }
    return 0;
}

int sels_is_practice_setting_disabled(u32 row) {
    switch ((s16)row) {
    case 6:
        return 1;
    case 3:
        return 1;
    case 7:
        return 1;
    case 1:
        return 1;
    case 5:
        if (race_select.cpu_num != 0) {
            break;
        }
        return 1;
    }
    return 0;
}


extern u32 font_set_anchor(u32);
typedef struct {
    char *text[VERSION_SELECT(9, 9, 7)][6];
} SettingValueTextTable;
/* the words of the settings; Japan's table has no With and Without */
typedef SettingValueTextTable PanelWords;
typedef struct {
    char *text[9][6];
} SettingLabelTextTable;
typedef struct {
    char *text[4][6];
} ClassNameTextTable;

#if VERSION == VERSION_USA
char sels_caption_live_camera[12] = "Live Camera";
char sels_caption_live_camera_jpn[16] = "\203\211\203C\203u\203J\203\201\203\211\000\000\000";
char sels_caption_course_map[11] = "Course Map";
char sels_caption_course_map_jpn[16] = "\203R\201[\203X\203}\203b\203v\000\000\000";
char sels_caption_on[3] = "On";
char sels_caption_on_jpn[8] = "\202\240\202\350\000\000\000";
char sels_caption_off[4] = "Off";
char sels_caption_off_jpn[8] = "\202\310\202\265\000\000\000";
char sels_caption_with[5] = "With";
char sels_caption_without[8] = "Without";
char sels_caption_vertical[9] = "Vertical";
char sels_caption_vertical_jpn[8] = "\202\275\202\304\000\000\000";
char sels_caption_horizontal[11] = "Horizontal";
char sels_caption_horizontal_jpn[8] = "\202\346\202\261\000\000\000";
char sels_caption_free_run[9] = "Free Run";
char sels_caption_free_run_jpn[12] = "\203t\203\212\201[\203\211\203\223\000";
char sels_caption_lap_s[7] = "LAP(S)";
char sels_caption_lap_count_jpn[8] = "\216\374\211\361\220\224\000";
char sels_caption_handicap[9] = "Handicap";
char sels_caption_handicap_jpn[20] = "\203n\203\223\203f\203B\203L\203\203\203b\203v\000\000\000";
char sels_caption_restore[8] = "Restore";
char sels_caption_restore_jpn[8] = "\225\234\212\210\000\000\000";
char sels_caption_cpu[4] = "CPU";
char sels_caption_class[6] = "Class";
char sels_caption_class_jpn[8] = "\203N\203\211\203X\000";
char sels_caption_fourth_monitor[15] = "Fourth Monitor";
char sels_caption_fourth_monitor_jpn[12] = "4th\203\202\203j\203^\201[";
char sels_caption_split_screen[13] = "Split Screen";
char sels_caption_split_screen_jpn[12] = "\211\346\226\312\225\252\212\204\000\000\000";
char sels_caption_ok[3] = "OK";
char sels_caption_novice[7] = "Novice";
char sels_caption_novice_ger[11] = "Novice GER";
char sels_caption_novice_fra[11] = "Novice FRA";
char sels_caption_novice_spa[11] = "Novice SPA";
char sels_caption_novice_ita[11] = "Novice ITA";
char sels_caption_novice_jpn[12] = "\203m\201[\203r\203X\000\000\000";
char sels_caption_standard[9] = "Standard";
char sels_caption_standard_ger[13] = "Standard GER";
char sels_caption_standard_fra[13] = "Standard FRA";
char sels_caption_standard_spa[13] = "Standard SPA";
char sels_caption_standard_ita[13] = "Standard ITA";
char sels_caption_standard_jpn[16] = "\203X\203^\203\223\203_\201[\203h\000\000\000";
char sels_caption_expert[7] = "Expert";
char sels_caption_expert_ger[11] = "Expert GER";
char sels_caption_expert_fra[11] = "Expert FRA";
char sels_caption_expert_spa[11] = "Expert SPA";
char sels_caption_expert_ita[11] = "Expert ITA";
char sels_caption_expert_jpn[16] = "\203G\203L\203X\203p\201[\203g\000\000\000";
char sels_caption_master[7] = "Master";
char sels_caption_master_ger[11] = "Master GER";
char sels_caption_master_fra[11] = "Master FRA";
char sels_caption_master_spa[11] = "Master SPA";
char sels_caption_master_ita[11] = "Master ITA";
#elif VERSION == VERSION_PAL
char sels_caption_live_camera[] = "Live Camera";
char sels_caption_live_camera_ger[] = "Live-Kamera";
char sels_caption_live_camera_fra[] = "En direct";
char sels_caption_live_camera_spa[] = "retransmisi\363n";
char sels_caption_live_camera_ita[] = "Visuale dal vivo";
char sels_caption_live_camera_jpn[] = "\203\211\203C\203u\203J\203\201\203\211";
char sels_caption_course_map[] = "Course Map";
char sels_caption_course_map_ger[] = "Streckenkarte";
char sels_caption_course_map_fra[] = "Plan de la course";
char sels_caption_course_map_spa[] = "mapa circuito";
char sels_caption_course_map_ita[] = "Mappa pista";
char sels_caption_course_map_jpn[] = "\203R\201[\203X\203}\203b\203v";
char sels_caption_on[] = "On";
char sels_caption_on_ger[] = "EIN";
char sels_caption_on_fra[] = "Marche";
char sels_caption_on_spa[] = "s\355";
char sels_caption_on_ita[] = "S\354";
char sels_caption_on_jpn[] = "\202\240\202\350";
char sels_caption_off[] = "Off";
char sels_caption_off_ger[] = "AUS";
char sels_caption_off_fra[] = "Arr\352t";
char sels_caption_off_spa[] = "no";
char sels_caption_off_ita[] = "No";
char sels_caption_off_jpn[] = "\202\310\202\265";
char sels_caption_with[] = "With";
char sels_caption_with_ger[] = "mit";
char sels_caption_with_fra[] = "Avec";
char sels_caption_without[] = "Without";
char sels_caption_without_ger[] = "ohne";
char sels_caption_without_fra[] = "Sans";
char sels_caption_vertical[] = "Vertical";
char sels_caption_vertical_ger[] = "Vertikal";
char sels_caption_vertical_fra[] = "Verticale";
char sels_caption_vertical_spa[] = "vertical";
char sels_caption_vertical_jpn[] = "\202\275\202\304";
char sels_caption_horizontal[] = "Horizontal";
char sels_caption_horizontal_fra[] = "Horizontale";
char sels_caption_horizontal_spa[] = "horizontal";
char sels_caption_horizontal_ita[] = "Orizzontale";
char sels_caption_horizontal_jpn[] = "\202\346\202\261";
char sels_caption_free_run[] = "Free Run";
char sels_caption_free_run_ger[] = "Freies Rennen";
char sels_caption_free_run_fra[] = "Course libre";
char sels_caption_free_run_spa[] = "carrera libre";
char sels_caption_free_run_ita[] = "Corsa libera";
char sels_caption_free_run_jpn[] = "\203t\203\212\201[\203\211\203\223";
char sels_caption_lap_s[] = "LAP(S)";
char sels_caption_lap_s_ger[] = "RUNDE(N)";
char sels_caption_lap_s_fra[] = "Tour(s)";
char sels_caption_lap_s_spa[] = "Vueltas";
char sels_caption_lap_s_ita[] = "Giri:";
char sels_caption_lap_count_jpn[] = "\216\374\211\361\220\224";
char sels_caption_handicap[] = "Handicap";
char sels_caption_handicap_ita[] = "Vantaggio";
char sels_caption_handicap_jpn[] = "\203n\203\223\203f\203B\203L\203\203\203b\203v";
char sels_caption_restore[] = "Restore";
char sels_caption_restore_ger[] = "Wiederherstellen";
char sels_caption_restore_fra[] = "R\351cup\351ration";
char sels_caption_restore_spa[] = "Rescate";
char sels_caption_restore_ita[] = "Recupero";
char sels_caption_restore_jpn[] = "\225\234\212\210";
char sels_caption_cpu[] = "CPU";
char sels_caption_class[] = "Class";
char sels_caption_class_ger[] = "Klasse";
char sels_caption_class_fra[] = "CATEGORIE";
char sels_caption_class_spa[] = "Categor\355a";
char sels_caption_class_ita[] = "Categoria";
char sels_caption_class_jpn[] = "\203N\203\211\203X";
char sels_caption_fourth_monitor[] = "Fourth Monitor";
char sels_caption_fourth_monitor_ger[] = "Vierter Monitor";
char sels_caption_fourth_monitor_fra[] = "4\350me \351cran";
char sels_caption_fourth_monitor_spa[] = "Cuarto monitor";
char sels_caption_fourth_monitor_ita[] = "Quarto monitor";
char sels_caption_fourth_monitor_jpn[] = "4th\203\202\203j\203^\201[";
char sels_caption_split_screen[] = "Split Screen";
char sels_caption_split_screen_ger[] = "Bildschirmteilung";
char sels_caption_split_screen_fra[] = "Division de l'\351cran";
char sels_caption_split_screen_spa[] = "Dividir pantalla";
char sels_caption_split_screen_ita[] = "Divis. schermo";
char sels_caption_split_screen_jpn[] = "\211\346\226\312\225\252\212\204";
char sels_caption_ok[] = "OK";
char sels_caption_ok_ger[] = "O.K.";
char sels_caption_ok_spa[] = "VALE";
char sels_caption_ok_ita[] = "Conferma";
char sels_caption_novice[] = "Novice";
char sels_caption_novice_ger[] = "Einsteiger";
char sels_caption_novice_fra[] = "DEBUTANT";
char sels_caption_novice_spa[] = "principiante";
char sels_caption_novice_ita[] = "Principiante";
char sels_caption_novice_jpn[] = "\203m\201[\203r\203X";
char sels_caption_standard[] = "Standard";
char sels_caption_standard_ger[] = "Fortgeschrittener";
char sels_caption_standard_fra[] = "STANDART";
char sels_caption_standard_spa[] = "normal";
char sels_caption_standard_jpn[] = "\203X\203^\203\223\203_\201[\203h";
char sels_caption_expert[] = "Expert";
char sels_caption_expert_ger[] = "Profi";
char sels_caption_expert_fra[] = "EXPERT";
char sels_caption_expert_spa[] = "experto";
char sels_caption_expert_ita[] = "Esperto";
char sels_caption_expert_jpn[] = "\203G\203L\203X\203p\201[\203g";
char sels_caption_master[] = "Master";
char sels_caption_master_ger[] = "Experte(n)";
char sels_caption_master_fra[] = "MAITRE";
char sels_caption_master_spa[] = "campe\363n";
char sels_caption_master_ita[] = "Campione";
#else
char sels_caption_live_camera[] = "Live Camera";
char sels_caption_live_camera_jpn[] = "\203\211\203C\203u\203J\203\201\203\211";
char sels_caption_course_map[] = "Map";
char sels_caption_course_map_jpn[] = "\203R\201[\203X\203}\203b\203v";
char sels_caption_on[] = "On";
char sels_caption_on_jpn[] = "\202\240\202\350";
char sels_caption_off[] = "Off";
char sels_caption_off_jpn[] = "\202\310\202\265";
char sels_caption_vertical[] = "Virtical";
char sels_caption_vertical_jpn[] = "\202\275\202\304";
char sels_caption_horizontal[] = "Hrizontal";
char sels_caption_horizontal_jpn[] = "\202\346\202\261";
char sels_caption_free_run[] = "FreeRun";
char sels_caption_free_run_jpn[] = "\203t\203\212\201[\203\211\203\223";
char sels_caption_lap_s[] = "Laps";
char sels_caption_lap_count_jpn[] = "\216\374\211\361\220\224";
char sels_caption_handicap[] = "Handicap";
char sels_caption_handicap_jpn[] = "\203n\203\223\203f\203B\203L\203\203\203b\203v";
char sels_caption_restore[] = "Rivive";
char sels_caption_restore_jpn[] = "\225\234\212\210";
char sels_caption_cpu[] = "CPU";
char sels_caption_enemy_num[] = "Enemy Num";
char sels_caption_class[] = "CPU Level";
char sels_caption_class_jpn[] = "\203N\203\211\203X";
char sels_caption_fourth_monitor[] = "Blank Screen";
char sels_caption_fourth_monitor_jpn[] = "4th\203\202\203j\203^\201[";
char sels_caption_split_screen[] = "Split Type";
char sels_caption_split_screen_jpn[] = "\211\346\226\312\225\252\212\204";
char sels_caption_ok[] = "OK";
char sels_caption_novice[] = "Novice";
char sels_caption_novice_ger[] = "Novice GER";
char sels_caption_novice_fra[] = "Novice FRA";
char sels_caption_novice_spa[] = "Novice SPA";
char sels_caption_novice_ita[] = "Novice ITA";
char sels_caption_novice_jpn[] = "\203m\201[\203r\203X";
char sels_caption_standard[] = "Standard";
char sels_caption_standard_ger[] = "Standard GER";
char sels_caption_standard_fra[] = "Standard FRA";
char sels_caption_standard_spa[] = "Standard SPA";
char sels_caption_standard_ita[] = "Standard ITA";
char sels_caption_standard_jpn[] = "\203X\203^\203\223\203_\201[\203h";
char sels_caption_expert[] = "Expert";
char sels_caption_expert_ger[] = "Expert GER";
char sels_caption_expert_fra[] = "Expert FRA";
char sels_caption_expert_spa[] = "Expert SPA";
char sels_caption_expert_ita[] = "Expert ITA";
char sels_caption_expert_jpn[] = "\203G\203L\203X\203p\201[\203g";
char sels_caption_master[] = "Master";
char sels_caption_master_ger[] = "Master GER";
char sels_caption_master_fra[] = "Master FRA";
char sels_caption_master_spa[] = "Master SPA";
char sels_caption_master_ita[] = "Master ITA";
#endif

static inline s16 sels_is_practice_setting_disabled_inline(s16 row, RaceSelect *state) {
    switch (row) {
    case 6: return 1;
    case 3: return 1;
    case 7: return 1;
    case 1: return 1;
    case 5: if (state->cpu_num == 0) return 1;
    default: return 0;
    }
}
static inline s16 sels_is_vs_setting_disabled_inline(s16 row, RaceSelect *state) {
    switch (row) {
    case 4: return 1;
    case 6: if (state->player_num != 3) return 1; break;
    case 3: if (state->player_num == 4) return 1; break;
    case 7: if (state->player_num != 2) return 1; break;
    case 5: return 1;
    }
    return 0;
}
/* REVIEW NOTE: PANEL_MAX is inferred. Retail evaluates the clamped quotient again at each use, which a
   macro argument does and an inline function does not; sels_disp_menu_window has the same pair. */
#define PANEL_MAX(a, b) ((a) > (b) ? (a) : (b))
#define PANEL_CLAMP(v,lo,hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
/* An offset into this file's .data, whose text before here differs in size */
#define PANEL_TEXT(offset) ((offset) + VERSION_SELECT(0, (offset) >= 0x11CC ? 0x11EC : 0xE98, (offset) >= 0x11CC ? -0x70 : -0x84))
#define PRINT_VALUE(n) font_printf((char *)&strings[PANEL_TEXT(0xe8c)], values.text[n][main_language])
/* PAL keeps the longer words of its languages to a width */
#if VERSION == VERSION_PAL
#define PRINT_FIT(width, text) font_printf_fit_width(width, (char *)&strings[PANEL_TEXT(0xe8c)], text)
#else
#define PRINT_FIT(width, text) font_printf((char *)&strings[PANEL_TEXT(0xe8c)], text)
#endif
#define PRINT_WORD(n) PRINT_FIT(124.0f, values.text[n][main_language])

char sels_caption_master_jpn[28] = "\203}\203X\203^\201[\000\000\000\000%s \000\201\243\000\000%02d";

static const SettingValueTextTable sels_race_settings_value_texts = {{
#if VERSION != VERSION_PAL
    {sels_caption_live_camera, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_live_camera_jpn},
    {sels_caption_course_map, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_course_map_jpn},
    {sels_caption_on, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_on_jpn},
    {sels_caption_off, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_off_jpn},
#endif
#if VERSION == VERSION_USA
    {sels_caption_with, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_on_jpn},
    {sels_caption_without, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_off_jpn},
#endif
#if VERSION != VERSION_PAL
    {sels_caption_vertical, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_vertical_jpn},
    {sels_caption_horizontal, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_horizontal_jpn},
    {sels_caption_free_run, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_free_run_jpn},
#else
    {sels_caption_live_camera, sels_caption_live_camera_ger, sels_caption_live_camera_fra, sels_caption_live_camera_spa, sels_caption_live_camera_ita, sels_caption_live_camera_jpn},
    {sels_caption_course_map, sels_caption_course_map_ger, sels_caption_course_map_fra, sels_caption_course_map_spa, sels_caption_course_map_ita, sels_caption_course_map_jpn},
    {sels_caption_on, sels_caption_on_ger, sels_caption_on_fra, sels_caption_on_spa, sels_caption_on_ita, sels_caption_on_jpn},
    {sels_caption_off, sels_caption_off_ger, sels_caption_off_fra, sels_caption_off_spa, sels_caption_off_ita, sels_caption_off_jpn},
    {sels_caption_with, sels_caption_with_ger, sels_caption_with_fra, sels_caption_on_spa, sels_caption_on_ita, sels_caption_on_jpn},
    {sels_caption_without, sels_caption_without_ger, sels_caption_without_fra, sels_caption_off_spa, sels_caption_off_ita, sels_caption_off_jpn},
    {sels_caption_vertical, sels_caption_vertical_ger, sels_caption_vertical_fra, sels_caption_vertical_spa, sels_caption_vertical_fra, sels_caption_vertical_jpn},
    {sels_caption_horizontal, sels_caption_horizontal, sels_caption_horizontal_fra, sels_caption_horizontal_spa, sels_caption_horizontal_ita, sels_caption_horizontal_jpn},
    {sels_caption_free_run, sels_caption_free_run_ger, sels_caption_free_run_fra, sels_caption_free_run_spa, sels_caption_free_run_ita, sels_caption_free_run_jpn},
#endif
}};

static const SettingLabelTextTable sels_race_settings_labels = {{
#if VERSION != VERSION_PAL
    {sels_caption_lap_s, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_lap_count_jpn},
    {sels_caption_handicap, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_handicap_jpn},
    {sels_caption_restore, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_restore_jpn},
    {sels_caption_cpu, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_cpu},
#endif
#if VERSION == VERSION_USA
    {sels_caption_cpu, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_cpu},
#endif
#if VERSION == VERSION_JPN
    {sels_caption_enemy_num, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_cpu},
#endif
#if VERSION != VERSION_PAL
    {sels_caption_class, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_class_jpn},
    {sels_caption_fourth_monitor, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_fourth_monitor_jpn},
    {sels_caption_split_screen, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_split_screen_jpn},
    {sels_caption_ok, sels_str_empty, sels_str_empty, sels_str_empty, sels_str_empty, sels_caption_ok},
#else
    {sels_caption_lap_s, sels_caption_lap_s_ger, sels_caption_lap_s_fra, sels_caption_lap_s_spa, sels_caption_lap_s_ita, sels_caption_lap_count_jpn},
    {sels_caption_handicap, sels_caption_handicap, sels_caption_handicap, sels_caption_handicap, sels_caption_handicap_ita, sels_caption_handicap_jpn},
    {sels_caption_restore, sels_caption_restore_ger, sels_caption_restore_fra, sels_caption_restore_spa, sels_caption_restore_ita, sels_caption_restore_jpn},
    {sels_caption_cpu, sels_caption_cpu, sels_caption_cpu, sels_caption_cpu, sels_caption_cpu, sels_caption_cpu},
    {sels_caption_cpu, sels_caption_cpu, sels_caption_cpu, sels_caption_cpu, sels_caption_cpu, sels_caption_cpu},
    {sels_caption_class, sels_caption_class_ger, sels_caption_class_fra, sels_caption_class_spa, sels_caption_class_ita, sels_caption_class_jpn},
    {sels_caption_fourth_monitor, sels_caption_fourth_monitor_ger, sels_caption_fourth_monitor_fra, sels_caption_fourth_monitor_spa, sels_caption_fourth_monitor_ita, sels_caption_fourth_monitor_jpn},
    {sels_caption_split_screen, sels_caption_split_screen_ger, sels_caption_split_screen_fra, sels_caption_split_screen_spa, sels_caption_split_screen_ita, sels_caption_split_screen_jpn},
    {sels_caption_ok, sels_caption_ok_ger, sels_caption_ok, sels_caption_ok_spa, sels_caption_ok_ita, sels_caption_ok},
#endif
}};

static const ClassNameTextTable sels_race_settings_class_names = {{
    {sels_caption_novice, sels_caption_novice_ger, sels_caption_novice_fra, sels_caption_novice_spa, sels_caption_novice_ita, sels_caption_novice_jpn},
#if VERSION != VERSION_PAL
    {sels_caption_standard, sels_caption_standard_ger, sels_caption_standard_fra, sels_caption_standard_spa, sels_caption_standard_ita, sels_caption_standard_jpn},
#else
    {sels_caption_standard, sels_caption_standard_ger, sels_caption_standard_fra, sels_caption_standard_spa, sels_caption_standard, sels_caption_standard_jpn},
#endif
    {sels_caption_expert, sels_caption_expert_ger, sels_caption_expert_fra, sels_caption_expert_spa, sels_caption_expert_ita, sels_caption_expert_jpn},
    {sels_caption_master, sels_caption_master_ger, sels_caption_master_fra, sels_caption_master_spa, sels_caption_master_ita, sels_caption_master_jpn},
}};

void sels_disp_race_settings(u32 x, u32 y, s32 width, s32 height, s32 is_practice, f32 z) {
    u8 *strings;
    PanelWords values;
    SettingLabelTextTable labels;
    ClassNameTextTable choices;
    char *(*labelRow)[6];
    s32 value_x;
    s16 row;
    s16 originX;
    s16 originY;
    f32 selectedAlpha;
    f32 arrowLeft;
    f32 arrowRight;
    f32 arrowOffset;
    f32 scale;
    f32 alpha;
    f32 half;
    u32 old_anchor;
    RaceSelect *state;
    strings = (u8 *)&sels_str_non;
    values = *(const PanelWords *)&sels_race_settings_value_texts;
    labels = sels_race_settings_labels;
    choices = sels_race_settings_class_names;
    alpha = 1.0f;
    scale = 0.8f;
    originX = x + 21 - (s16)width / 2;
    originY = y + 21 - (s16)height / 2;
#if VERSION != VERSION_JPN
    if ((s32)main_language != 5) scale = 0.73333335f;
#endif
    if ((race_select.slide_flags & 0x80000000) && (race_select.slide_flags & 0x20)) {
        half = race_select.slide_end / 2.0f;
        if (race_select.slide_flags & 2) {
            alpha = PANEL_CLAMP(PANEL_MAX(race_select.slide_value - half, 0.0f) / half, 0.0f, 1.0f);
        } else if (race_select.slide_flags & 1) {
            alpha = 1.0f - PANEL_CLAMP(race_select.slide_value / half, 0.0f, 1.0f);
        }
    } else if (race_select.mode == -1) {
        return;
    }
    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(scale, scale);
    font_set_alpha(alpha);
    font_set_z(z);
    labelRow = labels.text;
    state = &race_select;
    arrowOffset = 12.0f * scale;
    selectedAlpha = 0.5f * alpha;
    arrowLeft = (originX + 158) + arrowOffset;
    arrowRight = (originX + 301) + arrowOffset;
    value_x = originX + 238;
    for (row = 0; row < 9; labelRow++, row++) {
        GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(color);
        if (row == state->setting_cursor) {
            FontDrawPacket packet;
            packet = sprite_default_packet;
            packet.image = 18;
            packet.x = (s16)x;
            packet.y = (originY - 2);
            packet.z = 0.010009999f;
            packet.flags = 6;
            packet.scale_x *= 44.0f;
            packet.scale_y *= 3.0f;
            packet.color.r = (52.0f + (27.0f * mathutil_sin((s32)(16384.0f + (65536.0f * (game_menu_frame_count % 60)) / 60.0f))));
            packet.color.g = (112.0f + (47.0f * mathutil_sin((s32)(16384.0f + (65536.0f * (game_menu_frame_count % 60)) / 60.0f))));
            packet.color.b = (112.0f + (47.0f * mathutil_sin((s32)(16384.0f + (65536.0f * (game_menu_frame_count % 60)) / 60.0f))));
            packet.alpha = selectedAlpha;
            SprToBuf(&packet);
        }
        if (is_practice == 1 && sels_is_practice_setting_disabled_inline(row, state) && row != 5) continue;
        if (is_practice == 0 && sels_is_vs_setting_disabled_inline(row, state)) continue;
        if (row == 8) {
            font_set_pos((s16)x, originY);
            font_set_align(1);
            font_printf((char *)&strings[PANEL_TEXT(0x11cc)], (*labelRow)[main_language]);
        } else {
            if (is_practice == 1 && sels_is_practice_setting_disabled_inline(row, state) && row == 5) {
                GXColor disabledColor = {0x80, 0x80, 0x80, 0x00};
                font_set_color(disabledColor);
            }
            font_set_pos(originX, originY);
            font_set_align(0);
#if VERSION == VERSION_PAL
            font_printf_fit_width(155.0f, (char *)&strings[PANEL_TEXT(0x11cc)], (*labelRow)[main_language]);
#else
            font_printf((char *)&strings[PANEL_TEXT(0x11cc)], (*labelRow)[main_language]);
#endif
            {
                alpha = originY + arrowOffset;
                font_set_pos(arrowLeft, alpha);
                old_anchor = font_set_anchor(10);
                font_set_rotation(0x4444);
                font_printf((char *)&strings[PANEL_TEXT(0x11d0)]);
                font_set_anchor(old_anchor);
                font_set_pos(arrowRight, alpha);
                old_anchor = font_set_anchor(10);
                font_set_rotation(0xbbbb);
                font_printf((char *)&strings[PANEL_TEXT(0x11d0)]);
                font_set_anchor(old_anchor);
                font_set_rotation(0);
            }
        }
        font_set_pos(value_x, originY);
        font_set_align(1);
#if VERSION == VERSION_PAL
        if ((s32)main_language != 5) {
            font_set_space_scale(0.5f);
        }
#endif
        switch (row) {
        case 4:
            font_printf((char *)&strings[PANEL_TEXT(0x11d4)], state->cpu_num);
            break;
        case 6:
            if (state->layout_3p == 0) PRINT_WORD(0);
            else PRINT_WORD(1);
            break;
        case 3:
            if (state->cpu_on == 0) PRINT_VALUE(VERSION_SELECT(5, 5, 3));
            else PRINT_VALUE(VERSION_SELECT(4, 4, 2));
            break;
        case 1:
            if (state->handicap_on == 0) PRINT_VALUE(3);
            else PRINT_VALUE(2);
            break;
        case 7:
            if (state->split_type == 0) PRINT_WORD(VERSION_SELECT(7, 7, 5));
            else PRINT_WORD(VERSION_SELECT(6, 6, 4));
            break;
        case 2:
            if (is_practice == 1) {
                if (state->practice_restore_on == 0) PRINT_VALUE(3);
                else PRINT_VALUE(2);
            } else {
                if (state->vs_restore_on == 0) PRINT_VALUE(3);
                else PRINT_VALUE(2);
            }
            break;
        case 0:
            if (is_practice == 1) {
                s16 count = state->practice_lap_num;
                if (count == 0) PRINT_WORD(VERSION_SELECT(8, 8, 6));
                else font_printf((char *)&strings[PANEL_TEXT(0x11d4)], count);
            } else font_printf((char *)&strings[PANEL_TEXT(0x11d4)], state->vs_lap_num);
            break;
        case 5:
            PRINT_FIT(124.0f, choices.text[state->class_id][main_language]);
            break;
        }
        originY += 23;
    }
}

#if VERSION == VERSION_JPN
char sels_caption_difficulty_jpn[] = "\223\357\210\325\223x\201F";
char sels_caption_difficulty[] = "Difficulty:";
#endif
u32 sels_str_difficulty_star = 0x819A0000U;

#define CLAMP(x) ((x) < 0.0f ? 0.0f : (x) > 1.0f ? 1.0f : (x))
#define MAXF(a, b) ((a) > (b) ? (a) : (b))
/* REVIEW NOTE: the clamps are inferred. The first rate is worked out once (sels_clamp); the others are
   worked out again at each use (the macros). */

static const GXColor sels_menu_window_color = {0x00, 0x00, 0x00, 0x00};

void sels_disp_menu_window(u32 x, u32 y, u32 full_width, u32 full_height, u32 flags, f32 z, f32 alpha) {
    FontDrawPacket packet;
    f32 rate;
    f32 half;
    f32 width;
    f32 inner;
    f32 fade;

    rate = 1.0f;
    if (race_select.slide_flags & 0x80000000) {
        half = race_select.slide_end / 2.0f;
        if (race_select.slide_flags & 2) {
            rate = sels_clamp(race_select.slide_value / half, 0.0f, 1.0f);
        } else if (race_select.slide_flags & 1) {
            rate = 1.0f - CLAMP(MAXF(race_select.slide_value - half, 0.0f) / half);
        }
    } else if (race_select.mode == -1) {
        return;
    }
    packet = sprite_default_packet;
    packet.image = 0xA109;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = z;
    width = (s16)full_width * rate;
    fade = width / 96.0f;
    packet.alpha = alpha * CLAMP(fade);
    packet.flags = flags;
    sprite_draw_nine_slice(&packet, MAXF(width, 97.0f), MAXF(((s16)full_height * rate), 57.0f), 44.0f, 28.0f);

    packet = sprite_default_packet;
    packet.image = 18;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = 0.5f + z;
    packet.flags = flags;
    inner = 0.99f * width;
    packet.alpha = 0.64705884f * CLAMP(inner / 96.0f);
    *(GXColor *)&packet.color = sels_menu_window_color;
    sprite_draw_nine_slice(&packet, MAXF(inner, 96.0f), MAXF(0.9f * ((s16)full_height * rate), 56.0f), 2.0f, 2.0f);

    packet = sprite_default_packet;
    packet.image = 0xA109;
    packet.flags = 6;
    packet.x = (s16)x;
    packet.y = (s16)y - MAXF(((s16)full_height * rate), 57.0f) / 2.0f;
    packet.z = z - 1e-6f;
    packet.alpha = alpha * CLAMP(fade);
    sprite_set_image_rect(&packet, packet.image, 68, 0, 8, 28);
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0xA109;
    packet.flags = 14;
    packet.x = (s16)x;
    packet.y = (s16)y + MAXF(((s16)full_height * rate), 57.0f) / 2.0f;
    packet.z = z - 1e-6f;
    packet.alpha = alpha * CLAMP(fade);
    sprite_set_image_rect(&packet, packet.image, 68, 64, 8, 28);
    SprToBuf(&packet);
}


const u32 sels_story_course_background_image_ids[10] = {
    0x0000A400U, 0x0000A400U, 0x0000A500U, 0x0000A600U, 0x0000A700U, 0x0000A800U, 0x0000A900U, 0x0000AA00U, 0x0000AB00U, 0x0000AC00U
};

void sels_disp_course_background(u8 course, int is_record, int is_story) {
    u32 choices[10];
    FontDrawPacket obj = sprite_default_packet;
    int index;
    if (is_story != 0) {
        choices[0] = sels_story_course_background_image_ids[0];
        choices[1] = sels_story_course_background_image_ids[1];
        choices[2] = sels_story_course_background_image_ids[2];
        choices[3] = sels_story_course_background_image_ids[3];
        choices[4] = sels_story_course_background_image_ids[4];
        choices[5] = sels_story_course_background_image_ids[5];
        choices[6] = sels_story_course_background_image_ids[6];
        choices[7] = sels_story_course_background_image_ids[7];
        choices[8] = sels_story_course_background_image_ids[8];
        choices[9] = sels_story_course_background_image_ids[9];
        index = course - 0x24;
        obj.image = choices[index < 0 ? 0 : index > 9 ? 9 : index];
    } else {
        obj.image = sels_course_background_image_ids[background_venue_ids[background_index_by_course[course]]];
    }
    obj.x = 3.2e2f;
    obj.y = 2.4e2f;
    if (is_record == 0) {
        obj.color.b = 0xB4;
        obj.color.g = 0xB4;
        obj.color.r = 0xB4;
    }
    obj.alpha = 0.8f;
    obj.flags = 10;
    if (screen_is_wide() || is_record != 0) {
        obj.scale_x *= 1.34f;
        obj.scale_y *= 1.34f;
    }
    sprite_draw_now(&obj);
}

typedef struct {
    u32 words[11];
} U32x11;

extern int SprToBuf(FontDrawPacket *);

static const u32 sels_cup_icon_image_ids[11] = {
    0x0000A102U, 0x0000A102U, 0x0000A103U, 0x0000A104U, 0x0000A105U, 0x0000A106U, 0x0000A106U, 0x0000A106U, 0x0000A106U, 0x0000A102U, 0x0000A102U
};

void sels_disp_cup_icons(s16 cup, s32 x, s32 y) {
    U32x11 ids;
    FontDrawPacket packet;
    f32 v;

    ids = *(U32x11 *)sels_cup_icon_image_ids;

    packet = sprite_default_packet;
    packet.image = ids.words[cup];
    packet.x = x;
    packet.y = y;
    packet.z = 5.0e1f;
    packet.scale_x *= 0.58f;
    packet.scale_y *= 0.58f;
    packet.flags = 10;
    SprToBuf(&packet);

    v = 6.4e2f - x;
    packet.x = v;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x10000 - 0x5EF7;
    packet.x = x;
    packet.y = y;
    packet.z = 6.0e1f;
    packet.scale_x *= 0.47f;
    packet.scale_y *= 0.58f;
    packet.flags = 10;
    SprToBuf(&packet);

    packet.x = v;
    SprToBuf(&packet);

    sels_disp_cup_glow(cup, x, y, 0x2D, 0.58f);
    sels_disp_cup_glow(cup, (s32)v, y, 0x2D, 0.58f);
}

// At full brightness.
void sels_disp_cup_glow(u8 cup, u32 x, u32 y, u32 z, f32 size_scale) {
    sels_disp_cup_glow_at_brightness(cup, x, y, z, size_scale, 1.0f);
}


static const Tbl sels_cup_glow_colors = {{
    {0xFF, 0x83, 0xF2, 0x00},
    {0x00, 0xCA, 0xFF, 0x00},
    {0x00, 0xF0, 0xAE, 0x00},
    {0xF0, 0xEC, 0xAA, 0x00},
    {0xD4, 0x18, 0x93, 0x00}
}};

void sels_disp_cup_glow_at_brightness(u8 cup, s32 x, s32 y, s32 z, f32 size_scale, f32 brightness)
{
    Tbl tbl;
    FontDrawPacket pkt;
    s32 idx;
    s32 j;
    f32 v;

    tbl = sels_cup_glow_colors;
    j = (cup & 0xFF) - 1;
    if (j < 0) {
        idx = 0;
    } else {
        idx = 4;
        if ((u32)j <= 4) {
            idx = j;
        }
    }
    v = brightness * (0.55f + 0.1f * (1.0f + mathutil_sin((s32)(65536.0f * (game_frame_count % 4) / 4.0f))) / 2.0f);
    pkt = sprite_default_packet;
    pkt.image = SEL_IMAGE(0x10000 - 0x5EEE);
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.scale_x = pkt.scale_x * size_scale;
    pkt.scale_y = pkt.scale_y * size_scale;
    pkt.color.r = (v * tbl.e[(u8)idx].r);
    pkt.color.g = (v * tbl.e[(u8)idx].g);
    pkt.color.b = (v * tbl.e[(u8)idx].b);
    pkt.flags = 0x4000000 + 0xA;
    pkt.vertex_callback = (FontVertexCallback)sprite_additive_callback;
    SprToBuf(&pkt);
}


void sels_disp_course_name(s16 course) {
    font_reset();
    font_set_type(8);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_enable_flags(1u << 31);
    font_set_align(1);
    font_set_scale(0.9583333f, 0.9583333f);
    font_set_spacing(2.0f, 0.0f);
    font_set_pos(3.2e2f, 79.0f);
    font_print(
            background_venue_names[background_index_by_course[(s16)course]]);

    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_enable_flags(1u << 31);
    font_set_align(1);
    font_set_spacing(2.0f, 0.0f);
    font_set_scale(0.75f, 0.75f);
    font_set_pos(3.2e2f, 105.0f);
    font_print(background_course_names_by_language[(s16)course][main_language]);
}

typedef struct {
    u16 v[6];
} SelsWindowDecoWidths;

typedef struct {
    u16 v[5];
} SelsWindowDecoXSteps;

static const SelsWindowDecoWidths sels_window_deco_5_courses_widths = {
    {0x2C, 0x14, 0x14, 0x14, 0x14, 0x2C}
};

static const SelsWindowDecoXSteps sels_window_deco_5_courses_x_steps = {
    {0x60, 0x52, 0x52, 0x52, 0x60}
};

void sels_disp_window_deco_5_courses(s32 x, s32 y) {
    FontDrawPacket packet;
    SelsWindowDecoWidths widths;
    SelsWindowDecoXSteps x_steps;
    u16 *width_ptr;
    u16 *step_ptr;
    s32 x_offset;
    s32 src_x;
    u32 i;
    u32 image;
    const FontDrawPacket *src;

    widths = sels_window_deco_5_courses_widths;
    x_steps = sels_window_deco_5_courses_x_steps;
    image = (0x10000 - 0x5EF1);
    x_offset = 0;
    src_x = 0;
    width_ptr = widths.v;
    step_ptr = x_steps.v;
    i = 0;
    src = &sprite_default_packet;
    do {
        packet = *src;
        packet.image = image;
        sprite_set_image_rect(&packet, packet.image, src_x, 0, *width_ptr,
                   bitmap_get_image_height(packet.image));
        packet.x = ((((x) + (0x16)) + x_offset));
        packet.y = (y + 0x12);
        packet.z = 7.0e1f;
        packet.flags = 10;
        SprToBuf(&packet);
        x_offset += *step_ptr;
        src_x += *width_ptr;
        if (i == 4) {
            src_x += 0x14;
        }
        i += 1;
        width_ptr += 1;
        step_ptr += 1;
    } while (i < 6);
}


typedef struct {
    u16 v[7];
} Copy922C;

static const Copy922C sels_window_deco_6_courses_widths = {{0x2C, 0x14, 0x14, 0x14, 0x14, 0x14, 0x2C}};

static const SelsWindowDecoWidths sels_window_deco_6_courses_x_steps = {{0x60, 0x52, 0x52, 0x52, 0x52, 0x60}};

void sels_disp_window_deco_6_courses(s32 x, s32 y) {
	Copy922C wid;
	SelsWindowDecoWidths ln;
	FontDrawPacket pkt;
	u32 xoff = 0;
	s32 aoff = 0;
	u32 i;
	u32 base_x = x;
	s32 base_y = y;
	u32 id = 0xA10F;
	s16 w;

	wid = sels_window_deco_6_courses_widths;	ln = sels_window_deco_6_courses_x_steps;

	for (i = 0; i < 7; i++) {
		pkt = sprite_default_packet;
		pkt.image = id;
		w = bitmap_get_image_height(pkt.image);
		sprite_set_image_rect(&pkt, pkt.image, aoff, 0,
			wid.v[i], w);
		pkt.x = (s32)((((base_x) + (0x16)) + xoff));
		pkt.y = base_y + 0x12;
		pkt.z = 7.0e1f;
		pkt.flags = 10;
		SprToBuf(&pkt);
		xoff += ln.v[i];
		aoff += wid.v[i];
	}
}


typedef struct {
    u8 a[111];
} CourseDifficultyTable;


static const CourseDifficultyTable sels_course_difficulty_stars = {
    {0x00U, 0x01U, 0x00U, 0x04U, 0x00U, 0x04U, 0x00U, 0x02U, 0x03U, 0x04U, 0x03U, 0x03U, 0x00U, 0x03U, 0x02U, 0x02U, 0x01U, 0x04U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x03U, 0x04U, 0x02U, 0x05U, 0x06U, 0x03U, 0x00U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x01U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U}
};

void sels_disp_course_difficulty(s16 course) {
    CourseDifficultyTable loc;
    u8 i;
#if VERSION == VERSION_JPN
    const char *data = (const char *)&sels_str_non;
#endif
    loc = sels_course_difficulty_stars;
    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_set_scale(0.75f, 0.75f);
    font_set_pos(VERSION_SELECT(2.2e2f, 3.2e2f, 273.0f), 3.0e2f);
#if VERSION == VERSION_JPN
    if ((s32)main_language == 5) {
        font_print(data + 0x11CC);
    } else {
        font_enable_flags(0x80000000);
        font_print(data + 0x11D8);
    }
#else
    font_enable_flags(0x80000000);
#if VERSION == VERSION_PAL
    font_set_align(2);
#endif
    {
        s32 language = (&main_language)[0];
        f32 width = VERSION_SELECT(1.0e2f, 150.0f, 1.0e2f);
        font_print_fit_width(width, (const char *)sels_message_texts.text[18][(s16)language]);
    }
#if VERSION == VERSION_PAL
    font_set_align(0);
#endif
#endif
    for (i = 1; i <= loc.a[(course < 0) ? 0 : ((course > 110) ? 110 : course)]; i++) {
        font_set_pos((i * 18 + VERSION_SELECT(300, 300, 323)), 3.0e2f);
#if VERSION == VERSION_JPN
        font_print(data + 0x11E4);
#else
        font_print((const char *)&sels_str_difficulty_star);
#endif
    }
}

extern u8 sels_music_0_on;
extern u8 sels_music_1_on;
extern u8 game_progress_is_music_owned(s32);
extern void font_set_add_color(GXColor value);

void sels_disp_course_music_toggle(u8 course) {
    s32 owned;
    s32 on;
    u8 *table;
    u32 idx;
    f32 wave;
    f32 scaled;
    s32 level;
    FontDrawPacket packet;
    GXColor bytes;
    GXColor color;

    owned = 0;
    on = 0;
    if ((pad_buttons[race_select.port].pressed.buttons >> 4) & 1) {
        sels_music_toggle_time = game_frame_count;
    }
    table = background_index_by_course;
    idx = course;
    if (table[idx] == 1 || table[idx] == 17) {
        if (game_progress_is_music_owned(0)) {
            owned = 1;
            if (sels_music_0_on == 1) {
                on = 1;
            } else {
                on = 0;
            }
        }
    }
    if (table[idx] == 4) {
        if (game_progress_is_music_owned(1)) {
            owned = 1;
            if (sels_music_1_on == 1) {
                on = 1;
            } else {
                on = 0;
            }
        }
    }
    if (owned == 0) {
        return;
    }

    packet = sprite_default_packet;
    packet.image = 0x10000 - 0x5EF5;
    packet.x = 3.2e2f;
    packet.y = 144.0f;
    packet.z = 1.0e1f;
    packet.flags = 10;
    if (on == 0) {
        packet.color.b = 0x80;
        packet.color.g = 0x80;
        packet.color.r = 0x80;
    }
    if (on != 0) {
        if (game_frame_count - sels_music_toggle_time < 15) {
            wave = mathutil_sin((s32)(16384.0f + (65536.0f * (((s32)game_frame_count - (s32)sels_music_toggle_time) % 60)) / 6.0e1f));
            level = (128.0f * wave);
            packet.color_add.b = level;
            packet.color_add.g = level;
            packet.color_add.r = level;
        }
    }
    SprToBuf(&packet);

    font_reset();
    font_set_pos(3.2e2f, 168.0f);
    font_set_z(9.0f);
    font_set_align(9);
    if (on == 0) {
        scaled = 1.0f + mathutil_sin((s32)(16384.0f + (65536.0f * (((s32)game_frame_count - (s32)sels_music_toggle_time) % 60)) / 6.0e1f));
        bytes.a = 0;
        level = (64.0f * scaled / 2.0f);
        bytes.b = level;
        bytes.g = level;
        bytes.r = level;
        font_set_add_color(bytes);
    }
    font_print((const char *)sels_str_music_toggle_symbols);
}

typedef struct PlayerOrderEntry {
    u8 pad[0x0E];
    s16 value;
    u8 tail[0x10];
} PlayerOrderEntry;


u8 sels_get_player_order(u8 player) {
    PlayerOrderEntry *entry;
    u32 index = player & 0xFF;
    u8 count = 0;

    if (index >= 4) {
        return 0;
    }
    entry = ((PlayerOrderEntry *)&race_select);
    if (race_select.players[(u8)player].car == -1) {
        return 0;
    }
    for (; (s32)index > 0; index--) {
        if (entry->value != -1) {
            count++;
        }
        entry++;
    }
    return count;
}

typedef struct PlayerByOrderEntry {
    u8 pad[0x0E];
    s16 value;
    u8 tail[0x10];
} PlayerByOrderEntry;


int sels_get_player_by_order(u8 order) {
    PlayerByOrderEntry *entry = ((PlayerByOrderEntry *)&race_select);
    s32 index = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (entry->value != -1) {
            if (++index == order) {
                return i;
            }
        }
        entry++;
    }
    return 0;
}

void result_draw(void) {
    ((void (**)(void))result_draw_funcs)[result_mode]();
}
