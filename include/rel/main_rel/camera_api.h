#ifndef REL_MAIN_REL_CAMERA_API_H
#define REL_MAIN_REL_CAMERA_API_H

#include "game/game_camera.h"
#include "types.h"
#include "game/vec3.h"

void camera_set_2p_split_type(u8 value);
u8 camera_get_2p_split_type(void);
void camera_set_3p_layout(u8 value);
u8 camera_get_3p_layout(void);
s8 camera_set_type(s8 type, u32 car_index);
void camera_reset_all_views(void);
void camera_reset_viewport(s32 index);
void CameraExec(void *context);
void CameraDisp(void *context);
void camera_manager_destroy(void);
s8 camera_get_mode(void);
u32 camera_get_current_view_kind(void);
s32 camera_get_view_kind(s32 value);
s32 camera_is_free_active(void);
void free_camera_update(void);
s32 camera_is_sphere_visible(void *sphere_pos, f32 radius);
void camera_get_view_prev_pos(u8 index, Vec3 *output);
void camera_get_view_interest(u8 index, Vec3 *output);
void camera_get_view_up(u8 index, Vec3 *output);
void camera_get_view_follow_mtx(u8 value, void *output);
s16 camera_get_3p_live_car(void);
s16 camera_get_view_car(s32 index);
void camera_change_view_car(void);
void camera_set_first_view_car(s16 value);
u32 camera_get_current_view_flags(void);
u32 camera_get_view_flags(u32 index);
void camera_set_view_cut(u8 index);
s32 camera_is_view_driving(u8 index);
u32 camera_is_fix_mode(void);
s32 camera_is_live_course_shot(void);
s32 camera_is_live_stage_shot(void);
s32 camera_is_car_viewed(u8 car_index);
void camera_set_view_state(u8 index, s16 value);
void camera_set_view_preset_id(u8 index, s16 value);
s16 camera_get_view_state(u32 index);
s16 camera_get_view_preset_id(u32 index);
void camera_update_car_sounds(void);
s32 camera_compare_car_dist(const u8 *lhs_index, const u8 *rhs_index);
void camera_setup_car_views(s8 type);
void camera_setup_live_views(s8 mode);
void camera_setup_fix_view(s8 type);
s16 camera_get_game_view_car(u32 index);
void camera_set_forced_view_count(u8 value);
void camera_set_wide_pers_level(u8 value);
s32 camera_get_current_viewport_scale(f32 *scale_x, f32 *scale_y);
s32 camera_get_viewport_scale(s32 view, f32 *scale_x, f32 *scale_y);
void live_camera_set_shake(s32 duration, f32 *delta);
void live_camera_stop_shake(void);
void game_camera_set_shake(s16 index, s16 car_index, s32 duration, f32 *delta);
void game_camera_stop_shake(s16 index);
void camera_reset_first_view(void);
LiveCamera *live_camera_get(void);
GameCamera *game_camera_get(void);

void camera_setup_view_mtx(CameraState *state);

#endif
