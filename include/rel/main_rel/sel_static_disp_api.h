#ifndef REL_MAIN_REL_SEL_STATIC_DISP_API_H
#define REL_MAIN_REL_SEL_STATIC_DISP_API_H

#include "game/button_guide.h"
#include "dolphin/gx/GXStruct.h"
#include "game/machine_parameters.h"
#include "font_callback.h"
#include "game/emb_projection.h"
#include "game/main_rel/car_types.h"
#include "game/rob.h"
#include "game/sel_machine_config.h"
#include "types.h"

void SelS_MachineConfigDisp(void *ctx);
void sels_disp_machine_config_ac(SelMachineConfig *ctx);
void sels_disp_machine_config(SelMachineConfig *ctx);
void sels_disp_other_player_names(void);
void sels_disp_bottom_clasps(void);
void SelS_DispPolygonBG(void *context);
void sels_disp_polygon_bg_reduced(void *context);
void sels_disp_polygon_bg_common(intptr_t draw_corners, s32 reduced);
void SelS_DispSpriteBG(void);
void sels_disp_bottom_frame_1p(s32 draw_side_images, s32 alternate, s32 wide_sides, f32 hide_side_overlays);
void sels_disp_car_name_translated(s16 x, s16 y, f32 scale_x, f32 scale_y, s32 align, s16 car, s16 language, s16 player, s32 unavailable);
void sels_disp_car_weight(s16 player, s32 unavailable, s32 with_class);
void sels_disp_car_ratings(s32 car, s16 player, s32 unavailable, f32 x, f32 y, f32 value_offset_x, f32 scale_x, f32 scale_y);
void sels_disp_car_ratings_row(u32 x, u32 y, s16 car, s16 player);
void sels_get_car_ratings(int index, void* body, void* boost, void* grip, s16 player);
void sels_get_stock_car_ratings(int index, u8* body, u8* boost, u8* grip, s16 player);
void sels_get_custom_car_ratings(s32 car, u8* body, u8* boost, u8* grip, s16 player);
void sels_disp_balance_bar(u32 layout, s32 x, s32 y, u32 car, s32 player);
void sels_disp_message_bar(const void *message);
void sels_disp_message_bar_full(void* message);
void sels_disp_message_bar_sized(const char *message, s32 ac_mode);
void sels_disp_accel_graph(f32 value, s32 x, s32 y, s32 w, s32 h, s16 car, s16 index);
int sels_is_player_decided(s16 player);
void sels_disp_pilot_name(s16 x, s16 y, s32 align, s16 car, s32 unavailable, f32 scale_x, f32 scale_y);
void sels_disp_pilot_name_japanese(s16 x, s16 y, f32 scaleX, f32 scaleY, s32 align, s16 car, s16 language, s32 unavailable);
void sels_disp_pilot_name_japanese_fit(
    s16 x, s16 y, s32 align, s16 car, s16 language, int unavailable, int max_width, f32 scale_x, f32 scale_y);
void sels_disp_button_guide(u32 buttons);
void sels_disp_ac_button_guide(u32 buttons, s32 alternate);
s32 sels_disp_ac_control_icon(s32 draw, s32 x, s32 y, u8 button);
void sels_set_unavailable_mul_color(void);
void sels_reset_mul_color(void);
void SelS_MiniStageDisp(void *context);
void sels_disp_next_course(u8 course);
void sels_disp_time_left(void);
void sels_disp_separator_bar(s32 x, s32 y, s32 width, s32 alternate);
void sels_disp_ac_bg_objects(void);
void sels_disp_ac_card_icons(void);
void sels_disp_ac_card_lights(void);
void sels_disp_ax_course_record_window(s32 x, s32 y, u32 image, s32 y_offset);
void sels_get_car_params(s16 car, s16 player, MachineParameterRecord *params);
char *sels_get_weight_class_text(f32 weight, s16 language, char *buffer);
const char *sels_get_message_text(s16 id, s16 language);
void sels_clear_emb_projections(void);
void sels_alloc_emb_projection(u8 slot_arg);
void sels_free_emb_projections(void);
void sels_clear_emblem_car_models(void);
void sels_alloc_emblem_car_model(u8 slot_arg);
void sels_free_emblem_car_models(void);
u32 sels_is_vs_setting_disabled(s16 row);
int sels_is_practice_setting_disabled(u32 row);
void sels_disp_menu_window(u32 x, u32 y, u32 full_width, u32 full_height, u32 flags, f32 z, f32 alpha);
void sels_disp_course_background(u8 course, int is_record, int is_story);
void sels_disp_cup_icons(s16 cup, s32 x, s32 y);
void sels_disp_cup_glow(u8 cup, u32 x, u32 y, u32 z, f32 size_scale);
void sels_disp_cup_glow_at_brightness(u8 cup, s32 x, s32 y, s32 z, f32 size_scale, f32 brightness);
void sels_disp_course_name(s16 course);
void sels_disp_window_deco_5_courses(s32 x, s32 y);
void sels_disp_window_deco_6_courses(s32 x, s32 y);
void sels_disp_course_difficulty(s16 course);
void sels_disp_course_music_toggle(u8 course);
u8 sels_get_player_order(u8 player);
int sels_get_player_by_order(u8 order);
void result_draw(void);
void sels_disp_rob(s16 idx, Vec3 eye, Vec3 target, Rob *robs, Rob *partners, s32 mode);
s32 sels_rob_view_callback(void *context);
s32 sels_car_view_callback(SelMachineConfig *ctx, f32 unused_value);
void sels_disp_weight_class(f32 z, f32 size, f32 alpha, s32 weight, s32 x, s32 y, s32 align, FontVertexCallback callback);
void sels_disp_weight_class_fit(f32 z, f32 size, f32 width, f32 alpha, s32 weight, s32 x, s32 y, s32 align, FontVertexCallback callback);
EmbProjection *sels_get_emb_projection(u8 slot);
Car *sels_get_emblem_car_model(u8 slot);

void sels_disp_param_graph(
    s16 x, s16 y, s16 z, MachineParameterRecord *rec, s32 image, GXColor tint, FontVertexCallback callback, f32 alpha);

#endif
