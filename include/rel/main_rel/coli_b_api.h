#ifndef REL_MAIN_REL_COLI_B_API_H
#define REL_MAIN_REL_COLI_B_API_H

#include "types.h"
#include "game/machine_parameters.h"
#include "game/main_rel/car_progress.h"
#include "game/main_rel/car_types.h"
#include "game/vec3.h"

/* rel/main_rel/coli_b.c */
void car_phys_init(CarBody *obj, MachineParameterRecord *desc);
void car_phys_sim_accel(MachineParameterRecord *ctrl, f32 *engine_speed, f32 *speed);
void car_phys_apply_balance(MachineParameterRecord *params, f32 balance);
void car_phys_set_params(CarBody *self, MachineParameterRecord *source);
void car_phys_reset(CarBody *self, int keep);
void car_phys_reset_at_speed(CarBody *self, f32 value);
void car_phys_clear_curve_cache(CurveCache *self);
void car_phys_reset_progress(CarProgress *self, int value);
void car_phys_update(CarBody *body);
s32 car_phys_collide_cars(CarBody *car_a, CarBody *car_b);
int car_phys_check_restart(CarBody *self, int force);
void car_phys_end_frame(CarBody *car);
int car_phys_take_damage(CarBody *self, f32 value);
void car_phys_crash(CarBody *self);
void car_phys_finish_race(CarBody *self);
s32 car_phys_sweep_spheres(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, f32 *out, s32 *flag, f32 radius_a, f32 radius_b);
void car_phys_apply_drive(CarBody *body, Vec3 *momentum, f32 steer_torque);
void car_phys_update_drift_flags(CarBody *self);
s32 car_phys_calc_course_push(CarBody *body);
void car_phys_collide_course(CarBody *obj);
f32 car_phys_calc_drive_force(CarBody *car, f32 forward, f32 side, f32 slip);
f32 car_phys_apply_corner_grip(CarBody *car, CarCorner *corner, f32 yaw_momentum);
void car_phys_move_ground_point(CarBody *obj);
s32 car_phys_probe_ground(CarBody *car);
void car_phys_hit_mine(CarBody *body);
void car_phys_check_surfaces(CarBody *self);
void car_phys_update_attacks(CarBody *self);
void car_phys_begin_frame(CarBody *body, u32 *out, Vec3 *normal);
void car_phys_apply_torque(CarBody *self, Vec3 *vec, Vec3 *force);
void car_phys_apply_gravity_and_align(CarBody *body);
void car_phys_apply_drag(CarBody *body);
void car_phys_update_air_pitch(CarBody *body);
void car_phys_calc_draw_mtx(CarBody *body);
void car_phys_limit_angular_momentum(CarBody *obj);
void car_phys_align_to_ground(CarBody *self);
void car_phys_reward_destroy(CarBody *self);
void car_phys_reward_boost(CarBody *self);
f32 car_phys_get_hit_power(CarBody *self, int other_is_boosting);
s32 car_phys_sweep_course(CarBody *self, Vec3 *end, Vec3 *start, Vec3 *a, u32 b, f32 *outF);
int car_phys_sweep_center(CarBody *self, Vec3 *start, TrackQuery *query, u32 mask, Vec3 *out0, Vec3 *out1);
int car_phys_sweep_point(
    CarBody *car, BodyPoint *point, TrackQuery *query, u32 flags, Vec3 *corrections, u32 **links, u32 *masks, u32 mask_bit);
void car_phys_update_hover_corner(CarBody *body, CarCorner *wheel);
s32 car_phys_update_hover(CarBody *racer, Vec3 *normal);
f32 car_phys_get_road_heading_cos(CarBody *car);
void car_phys_apply_start_shake(CarBody *self);
void car_phys_throw_wreck(CarBody *obj);
void car_phys_update_wreck(CarBody *body);
void car_phys_update_car_ahead_dir(CarBody *self, CarBody *other, f32 distance);
s32 car_phys_update_restart(CarBody *body);
void car_phys_clear_course_state(CarBody *car);

#endif
