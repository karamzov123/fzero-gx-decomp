#ifndef REL_MAIN_REL_CAR_API_H
#define REL_MAIN_REL_CAR_API_H

#include "game/machine_parameters.h"
#include "game/race_state.h"
#include "dol/av_model.h"
#include "game/main_rel/car_types.h"
#include "game/vec3.h"
#include "rel/main_rel/task_types.h"
#include "types.h"
#include "game/car_load_entry.h"

void car_draw_emblem_part_animated(Car *car, u32 part, f32 alpha);
void car_draw_emblem_part_placed(Car *car, u32 part, f32 alpha);
void car_draw_emblem_part(Car *car, u32 part, f32 alpha);
CarEmblemModel (*car_load_emblem_models(void *machine_record, s16 lod_mask))[6];
uintptr_t car_get_emblem_work(u32 port);
char *car_get_file_name(s16 car_type, char *name, s32 use_common_name);
char *car_get_tex_file_name(s16 car_type, char *name, u8 suffix, s32 use_common_name);
void car_free(Car *car);
void car_preload_common_textures(void);
void car_preload_crash_models(void);
void car_init_load_entry(s8 car_id, CarLoadEntry *entry);
void car_init_load_entry_e(s16 car_id, CarLoadEntry *entry);
void car_init_load_entry_p(s16 car_id, CarLoadEntry *entry);
void car_init_common_textures(AvModelArchive *model);
void car_load(CarLoadEntry *entry, Car *car);
s32 car_load_from_archive(s32 id, s32 mode, s32 use_common_name, Car *car);
void car_free_with_archive(s32 arc, Car *car);
s32 car_get_load_lod_mask(s32 value);
void car_set_all_start_hold(void);
void car_clear_all_start_hold(void);
void car_get_port_cars(void *out);
void car_set_port_and_camera_slot(s8 car_index, s8 port, s8 camera_slot);
MachineParameterRecord *car_get_machine_parameters(s16 port, s16 car_type, MachineParameterRecord *out);
u8 car_get_port_cpu_car_index(s16 index);
void car_exit(void);
void car_calc_mtxA_from_grid_slot(s32 index, f32 road_flat_width);
void car_place_on_course(CarBody *obj, f32 speed, f32 x, f32 y, f32 z, int sect);
void car_place_on_start_grid(void);
void car_place_on_start_grid_at_speed(f32 speed);
void car_reset_cpu_drivers(void);
int car_get_own_player_index(void);
uintptr_t car_get_bodies(void);
CarBody *car_get_body(int index);
void car_get_body_mtx(int index, void *mtx);
void car_get_tilt_mtx(int index, void *mtx);
void car_get_model_mtx(int index, void *out_mtx);
u32 car_get_flags(int index);
u32 car_get_flags2(u32 index);
u32 car_get_surface_flags(int index);
f32 car_get_speed(int index);
f32 car_get_engine_speed(s32 index);
f32 car_get_camera_follow_rate(int index);
f32 car_get_camera_up_rate(int index);
u8 car_get_count(void);
s8 car_get_camera_slot(s32 index);
u16 car_get_restart_timer(int index);
u8 car_get_port(int index);
s8 car_get_kind(s8 index);
s32 car_get_port_car_index(u32 port);
u32 car_has_drifting_corner(u32 index);
f32 car_get_energy(int index);
u8 car_get_rank(int index);
u8 car_get_index_at_rank(int index);
s16 car_get_camera_road_up_flag(int index);
Car *car_get_port_data(s32 port);
void car_get_road_forward(s32 index, Vec3 *out);
void car_get_road_up(int index, u32 *out);
u8 car_get_destroy_count(u32 index);
void car_reset_flash_timers(void);
void car_calc_mtxA_from_restart_pos(CarBody *car);
u8 car_get_player_count(void);
void car_init_ranking_without_race(void);
u8 car_get_best_player_rank(void);
u8 car_get_worst_player_rank(void);
f32 car_get_best_player_race_distance(void);
f32 car_get_worst_player_race_distance(void);
u32 car_get_lap(u32 index);
s32 car_get_sect(u32 index);
f32 car_get_sect_ratio(u32 index);
u32 car_get_followed_sect(u32 index);
u32 car_get_nearest_sect(u32 index);
u32 car_get_time_extension_gate_count(s32 index);
f32 car_get_side_gap(u32 a, s32 b);
f32 car_get_course_gap(u32 a, s32 b);
u32 car_get_kind_flags(s16 index);
s16 car_get_cost(s16 index);
s32 car_is_owned(s16 car_type);
s32 car_is_available_as_rival(s16 index);
s16 car_count_available_as_rival(void);
void car_set_all_cpu_control(void);
void car_restore_all_player_control(void);
s32 car_is_debug_enabled(void);
void car_set_debug_enabled(u8 value);
void car_measure_lod_draw_times(void);
void SetAllCarLOD(void *context);
void car_free_array(Car *cars, s8 count);
void car_get_common_file_name(s16 car_type, void *name);
void car_load_stock_emblem_models(CarEmblemModel *models, s16 idx, s16 mask);
void car_free_stock_emblem_models(CarEmblemModel *models);
void car_set_color(Car *car, s16 from, s16 to);
void car_set_color_by_mask(Car *car, u8 fromMask, u8 toMask);
s8 car_get_lod_model_count(Car *car, s8 lod);
void car_set_calc_callback(CarHook hook);
void car_init_models(TaskManager *update_manager, TaskManager *draw_manager, CarLoadEntry *input, u32 count, u32 load_mode);
CarBody *car_init_bodies(TaskManager *manager, TaskManager *unused, CarLoadEntry *items, u32 count);
void car_set_race_active(s32 enabled);
f32 car_calc_screen_size(Car *obj, s16 index, u8 is_custom, f32 value);
s16 car_get_crash_model_index(s16 value, s16 divisor);
void car_free_bodies(void);
void car_free_models(void);
s32 car_compare_grid_order(s16 *a, s16 *b);
void car_place_on_start_grid_common(f32 speed);
void car_reset_at_speed(CarBody *car, f32 speed);
void car_get_effect_pos(u32 index, Vec3 *out);
Car *car_find_data_by_kind(int id);
void car_clear_time(u32 *p, u32 val);
void car_update_progress_without_race(CarBody *car, s32 reset);
f32 car_get_road_forward_x(u32 index);
f32 car_get_road_forward_y(u32 index);
f32 car_get_road_forward_z(u32 index);
f32 car_get_road_up_x(u32 index);
f32 car_get_road_up_y(u32 index);
f32 car_get_road_up_z(u32 index);
f32 car_get_road_flat_width(u32 index);
u32 car_get_branch_record_count(u32 index);
u32 car_get_branch(u32 index);
f32 car_get_race_distance(u32 index);
f32 car_get_course_length(u32 index);
f32 car_get_lap_distance(u32 index);
u8 car_get_progress_rank(u32 index);
u8 car_get_unread_progress_byte(u32 index);
u16 car_get_yaw_on_road(u32 index);
f32 car_get_rel_xpos(u32 index);
f32 car_get_pitch_input(u32 index);
f32 car_get_slide_input(u32 index);
f32 car_get_steer_input(u32 index);
f32 car_get_accel_input(s32 index);
f32 car_get_brake_input(s32 index);
s32 car_get_cpu_flags(s32 index);
s32 car_get_cpu_mode(s32 index);
s16 *car_get_kind_ptr(void);
Vec3 *car_get_pos_ptr(void);
u32 *car_get_unread_data_bytes_ptr(void);
void *car_get_data_kind_ptr(void);
u32 *car_get_tex_size_ptr(void);
f32 *car_get_tex_percent_ptr(void);
u32 *car_get_vtx_num_ptr(void);
f32 *car_get_vtx_percent_ptr(void);
void car_draw_model_tex_info(AvModel *obj, s8 tex_index, s16 x, s16 y, u32 value, f32 scale);
void car_load_story_model(void);
void car_free_story_model(void);
void car_draw_story_model(void *mtx);
void car_set_override_color(Car *obj, u32 value);
void car_begin_color_override(uintptr_t value);
void car_end_color_override(void);

extern const f32 car_enlarged_scales[4];
extern char *car_code_names[41];
void car_load_data(CarLoadEntry *entry, Car *car, s32 keep_copies);
void car_calc_part_mtxs_from_joints(Car *object, Car *data);
f32 car_get_alpha(Car *obj);
void car_draw_main_model(Car *car, s8 index, f32 alpha);
void car_print_tex_list(struct AvTextureList *table);
s8 car_get_loaded_lod(Car *car, s8 level);
void *car_get_garage_record(CarBody *obj);

void car_get_prev_pos(int index, Vec3 *out);

void car_draw_parts_immediate(Car *self, Car *joint_source, s8 lod, f32 value);
void car_set_grid_race_state(RaceState *value);
void car_set_cpu_control(CarBody *car);
void car_draw_emblem_part_common(Car *car, u32 part, u32 flags, f32 alpha);
void car_apply_wheel_input(CarBody *car);
void car_init_ranking(RaceState *race);
CarBody *car_get_first_body(void);
f32 *car_get_pos_y_ptr(void);
f32 *car_get_pos_z_ptr(void);
s8 *car_get_count_ptr(void);

void car_draw_parts(Car *self, Car *joint_source, s8 lod, f32 value);
Car *car_get_data(s8 index);
void car_create_update_event(void *race, TaskManager *manager, CarHook car_callback);
void car_free_stock_array(Car *cars);

void car_load_array(Car *cars, CarLoadEntry *entries, s8 count);
void car_free_emblem_models(Car *car);
void car_preload(CarLoadEntry *entry);

void car_draw_body_emblem(Car *car, f32 alpha);

#endif
