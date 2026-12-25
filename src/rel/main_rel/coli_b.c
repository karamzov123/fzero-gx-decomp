#include "game/car_id.h"
#include "game/rumble.h"
#include "game/sound_id.h"
#include "game/main_rel/car_flags.h"
#include "game/course_id.h"
#include "game/flag_bit.h"
#include "game/float_constants.h"
#include "game/inline_math.h"
#include "game/float_check.h"
#include "game/main_rel/live_camera_types.h"
#include "dol/mathutil_angle.h"
#include "dol/mathutil_quat.h"
#include "game/mtx34.h"
#include "game/quat.h"
#include "rel/main_rel/effect_car_api.h"
#include "rel/main_rel/rumble_api.h"
#include "dol/render.h"
#include "rel/main_rel/stcoli_api.h"
#include "rel/main_rel/coli_api.h"
#include "minmax.h"
#include "game/machine_parameters.h"
#include "game/mode.h"
#include "version.h"
#include "rel/main_rel/sound_se.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "game/vec3.h"
#include "psvec.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_vec_dot_prod.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_set_translate_at.h"
#include "mathutil_mtxA_translate_y.h"
#include "mathutil_vec_cross_prod.h"
#include "fpscr_floorf.h"
#include "psvec_set_xyz.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/screen_effect_api.h"

/* coli_sweep_road */

/* coli_sweep_road */

typedef struct CornerQuad {
    u8 corners[4];
} CornerQuad;

typedef struct ContactAxisResult {
    u8 pad0[0xC];
    Vec3 dir;           /* 0x0C */
    Vec3 axis;          /* 0x18 */
    u8 pad24[0x30 - 0x24];
    f32 speed;          /* 0x30 */
    f32 axis_z;          /* 0x34 */
} ContactAxisResult;

extern CarProgress *car_get_progress(s32 index);
#include "game/story_progress.h"
#include "game/game_main.h"
/* One collision contact (hit or candidate) of the collision work area, 0x48 bytes. */

/* One probe record of the collision work area, 0x80 bytes. */

/* One box volume of the collision work area, 0x40 bytes. */

/* The collision state block of the work area (0x1B0 bytes in); coli_get_state returns its address. */

/* The collision work area that game_scene_work points to. */

#include "game/scene_work.h"
#include "mathutil_data.h"
extern s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio);
void car_phys_init(CarBody *obj, MachineParameterRecord *desc);
void car_phys_sim_accel(MachineParameterRecord *ctrl, f32 *engine_speed, f32 *speed);
void car_phys_apply_balance(MachineParameterRecord *params, f32 balance);
void car_phys_set_params(CarBody *self, MachineParameterRecord *source);
void car_phys_reset(CarBody *self, int keep);
void car_phys_reset_at_speed(CarBody *self, f32 value);
void car_phys_clear_track_query(TrackQuery *self);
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
f32 car_phys_apply_steer_torque(CarBody *body);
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
void car_phys_apply_angular_momentum(CarBody *body, Vec3 *src, f32 bias);
void car_phys_apply_torque(CarBody *self, Vec3 *vec, Vec3 *force);
void car_phys_apply_gravity_and_align(CarBody *body);
void car_phys_apply_drag(CarBody *body);
void car_phys_update_air_pitch(CarBody *body);
void car_phys_calc_tilt_mtx(CarBody *self);
void car_phys_calc_draw_mtx(CarBody *body);
void car_phys_limit_angular_momentum(CarBody *obj);
void car_phys_align_to_ground(CarBody *self);
void car_phys_reward_destroy(CarBody *self);
void car_phys_reward_boost(CarBody *self);
f32 car_phys_get_hit_power(CarBody *self, int other_is_boosting);
s32 car_phys_sweep_course(CarBody *self, Vec3 *end, Vec3 *start, Vec3 *a, u32 b, f32 *outF);
void car_phys_calc_corner_pos(CarBody *car, CarCorner *self);
void car_phys_set_sweep_start(CarBody *self, BodyPoint *dest);
int car_phys_sweep_center(CarBody *self, Vec3 *start, TrackQuery *query, u32 mask, Vec3 *out0, Vec3 *out1);
int car_phys_sweep_point(CarBody *car, BodyPoint *point, TrackQuery *query, u32 flags, Vec3 *corrections, u32 **links, u32 *masks, u32 mask_bit);
void car_phys_update_hover_corner(CarBody *body, CarCorner *wheel);
s32 car_phys_update_hover(CarBody *racer, Vec3 *normal);
f32 car_phys_get_road_heading_cos(CarBody *car);
void car_phys_apply_start_shake(CarBody *self);
void car_phys_throw_wreck(CarBody *obj);
void car_phys_update_wreck(CarBody *body);
void car_phys_update_car_ahead_dir(CarBody *self, CarBody *other, f32 distance);
f32 car_phys_calc_contact_axis(CarBody *obj, ContactAxisResult *out, Vec3 *src);
s32 car_phys_update_restart(CarBody *body);
void car_phys_clear_course_state(CarBody *car);

/* fzgx:begin car_phys_init */
/* 0x5c */

/* 0x30 */

void car_phys_init(CarBody *obj, MachineParameterRecord *desc)
{
    s32 i;
    f32 len;
    f32 ax;
    BodyPoint *pt;

    obj->flags = 0;
    obj->index = 0;
    obj->kind = 0;
    strncpy(obj->name, desc->name, 31);
    obj->name[31] = 0;
    car_phys_set_params(obj, desc);

    obj->inertia_x = 52.0f * obj->mass / 16.0f;
    obj->inertia_y = 45.0f * obj->mass / 16.0f;
    obj->inertia_z = 52.0f * obj->mass / 16.0f;

    obj->boost_thrust = 0.0f;
    for (i = 0; i < 4; i++) {
        obj->corners[i].compression = 0.0f;
        obj->corners[i].pos = desc->corner_pos[i];
        obj->corners[i].prev_pos.x = 0.0f;
        obj->corners[i].prev_pos.y = 0.0f;
        obj->corners[i].prev_pos.z = 0.0f;
        obj->corners[i].flags = 0;
        obj->corners[i].cleared_float = 0.0f;
        obj->corners[i].rest_length = 1.7f;
    }

    obj->bound_radius = 0.0f;
    obj->half_width = 1.0f;
    for (i = 0; i < 4; i++) {
        pt = &obj->body_points[i];
        pt->pos = desc->point_pos[i];
        pt->push.x = 0.0f;
        pt->push.y = 0.0f;
        pt->push.z = 0.0f;
        len = vec3_len(&pt->pos);
        if (obj->bound_radius < len) {
            obj->bound_radius = len;
        }
        ax = PPC_FABS(pt->pos.x);
        if (obj->half_width < ax) {
            obj->half_width = ax;
        }
    }

    obj->bound_radius += 0.1f;
    obj->port = -1;
    obj->camera_slot = -1;
    obj->controller_kind = 0;
    obj->max_energy = 100;
    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    car_phys_reset(obj, 1);
    mathutil_mtxA_pop();
}
/* fzgx:end car_phys_init */

/* fzgx:begin car_phys_sim_accel */
static void car_phys_restart(CarBody *obj)
{
    u16 timer;
    f32 energy;
    u8 count;
    u32 bit;
    f32 half;

    timer = obj->restart_timer;
    energy = obj->energy;
    bit = obj->flags & BODY_CAN_RESTART;
    count = obj->restart_count;
    mathutil_mtxA_push();
    mathutil_mtxA_from_mtx(obj->restart_target_mtx);
    car_phys_reset(obj, 0);
    obj->restart_timer = timer;
    obj->flags |= BODY_RUNNING;
    obj->run_frames = 60;
    obj->restart_count = count + 1;
    obj->flags|= bit;
    half = obj->max_energy / 2.0f;
    if (energy <= half) {
        obj->energy = half;
    } else {
        obj->energy = energy;
    }
    car_update_progress_without_race(obj, 1);
    mathutil_mtxA_pop();
}

void car_phys_sim_accel(MachineParameterRecord *ctrl, f32 *engine_speed, f32 *speed)
{
    f32 y;
    f32 x;
    f32 delta;
    f32 mag;
    f32 falloff;
    x = ctrl->accel_power;
    y = ctrl->top_speed_factor;
    mag = *speed;
{
    f32 total;
    total = 40.0f * x / 348.0f + *engine_speed;
    falloff = total / (36.0f + (40.0f * y));
    delta = total - mag;

    if (falloff < 0.0f) {
        falloff = 0.0f;
    }
    falloff = falloff * (x * (0.6f + x) * 4.0f);
    if (mag < 0.0f) {
        falloff *= 5.0f;
    }

    *engine_speed = total - (((((delta)) * ((falloff)))));
}
    {
        f32 lim;
        if (*engine_speed > (lim = ctrl->engine_speed_loss)) {
            *engine_speed = *engine_speed - lim;
        } else {
            *engine_speed = 0.0f;
        }
    }

    if (mag < 0.0f) {
        delta *= 0.05f;
    }

    *speed = *speed + (((1000.0f * ((delta))))) / ctrl->weight;
    *speed = *speed - ((*speed * *speed) * 8.0f) / ctrl->weight;
    if (216.0 * *speed < 2.0) {
        *speed = 0.0f;
    }
}
/* fzgx:end car_phys_sim_accel */

/* fzgx:begin car_phys_apply_balance */
/* Unknown retail function: the retail link removed it and no surviving code holds a copy of it.
   Its literals are .rodata 8A0..8BC (0.25f, 0.07f, 0.2f, 0.84, 2.0f; 0.07f and 0.84 have no retail reader).
   The retail body is not known: this placeholder only recreates the literals 8A0..8BC in retail order.
   LOST CODE (docs/LOST_CODE.md): the function that used these five numbers is gone. Nothing shows what it did.
   STRIPPED-FUNCTION STAND-IN, not original code (the body is a placeholder that only rebuilds the literals) */
static f32 car_phys_stripped_scale_chain(f32 x)
{
    f32 y;

    y = 0.25f * x;
    y += 0.07f;
    y *= 0.2f;
    y = y * 0.84;
    return y * 2.0f;
}

void car_phys_apply_balance(MachineParameterRecord *params, f32 balance) {
    f32 best_top_speed;
    f32 best_accel;
    f32 offset;
    f32 t;
    f32 k;
    f32 range;
    f32 drag_factor;
    f32 x;
    s32 flag;
    f32 scale;

    flag = 1;
    offset = balance - 0.5f;
    if (offset > 0.0f) {
        best_accel = 0.0f;
        best_top_speed = 1.0f;
        x = params->slip_scale;
        if (x > 1.0f) {
            params->slip_scale = x - 1.8f * (x * offset);
        }
    } else {
        x = params->slip_scale;
        best_top_speed = 0.0f;
        best_accel = 1.4f;
        if (x < 1.0f) {
            params->slip_scale = x - 2.0f * ((2.0f - x) * offset);
        } else if (x < 1.5f) {
            params->slip_scale = x - 1.2f * (x * offset);
        } else {
            params->slip_scale = x - (1.2f - (x - 1.5f)) * (x * offset);
        }
        if (params->slip_scale > 2.3f) {
            params->slip_scale = 2.3f;
        }
    }

    if (offset < 0.0f && params->accel_power >= 0.5f && params->top_speed_factor <= 0.2f) {
        flag = 0;
    }

    t = offset * PPC_FABS(best_top_speed - params->top_speed_factor);
    if (offset > 0.0f) {
        k = 1.0f;
        if (params->accel_power < 0.4f) {
            k = 3.2f;
        } else if (params->accel_power >= 0.5f) {
            if (params->top_speed_factor < 0.15f) {
                k = 0.0f;
            } else {
                k = -0.25f;
            }
        }
        t *= 0.16f * k;
    } else {
        range = (params->top_speed_factor - 0.12f) / 0.08f;
        if (range > 1.0f) {
            range = 1.0f;
        }
        t *= 0.45f * (0.4f + 0.2f * range);
    }

    x = params->accel_power;
    if (x > 0.6f && offset < 0.0f) {
        params->accel_power = x + (2.0f * offset) * PPC_FABS(0.7f - x);
    } else {
        params->accel_power += 0.6f * (-offset * PPC_FABS(best_accel - x));
    }

    if (params->accel_power < 0.4f) {
        drag_factor = 1.0f;
        if (params->accel_power < 0.31f) {
            t *= 1.5f;
            drag_factor = 1.5f;
        }
        if (params->side_speed_drag > 0.03f) {
            drag_factor *= 1.5f;
        }
        if (offset < 0.0f) {
            drag_factor *= 2.0f;
        }
        params->side_speed_drag -= PPC_FABS(0.7f * (drag_factor * (params->side_speed_drag * offset)));
        if (params->side_speed_drag < 0.01f) {
            params->side_speed_drag = 0.01f;
        }
    }

    if (params->weight < 700.0f && params->accel_power > 0.7f) {
        params->accel_power = 0.7f;
    }

    params->top_speed_factor += t;
    if (offset > 0.0f) {
        params->steer_torque *= 1.0f - 0.6f * offset;
    } else {
        params->steer_torque *= 1.0f - 0.2f * offset;
    }

    scale = 1.0f;
    params->grip_limit = params->grip_limit * (scale + 0.25f * offset);
    params->drift_grip_limit = params->drift_grip_limit * (scale + 0.25f * offset);

    if (flag) {
        params->boost_power *= scale + 0.1f * offset;
    }
}

/* fzgx:end car_phys_apply_balance */

/* fzgx:begin car_phys_set_params */
void car_phys_set_params(CarBody *self, MachineParameterRecord *source) {
    float first = source->weight;

    self->mass = first;
    self->grip_limit = source->grip_limit;
    self->drift_grip_limit = source->drift_grip_limit;
    self->steer_torque = source->steer_torque;
    self->slide_yaw_scale = source->slide_yaw_scale;
    self->steer_yaw_scale = source->steer_yaw_scale;
    self->drift_torque_scale = source->drift_torque_scale;
    self->damage_scale = source->damage_scale;
    self->grip_factor = source->grip_factor;
    self->slip_scale = source->slip_scale;
    self->grip_frames = source->grip_frames;
    self->camera_follow_rate = source->camera_follow_rate;
    self->camera_up_rate = source->camera_up_rate;
    self->slide_steer_torque = source->slide_steer_torque;
    self->accel_power = source->accel_power;
    self->top_speed_factor = source->top_speed_factor;
    self->boost_power = 0.57 * source->boost_power;
    self->boost_duration = source->boost_duration;
    self->side_speed_drag = source->side_speed_drag;
    self->engine_speed_loss = source->engine_speed_loss;
    if (source->body_flags & MACHINE_NO_DRIFT_CAMERA) {
        self->flags |= BODY_NO_DRIFT_CAMERA;
    } else {
        self->flags &= ~BODY_NO_DRIFT_CAMERA;
    }
    if (source->body_flags & MACHINE_PART_FLAG_2) {
        self->flags |= BODY_PART_FLAG_2;
    } else {
        self->flags &= ~BODY_PART_FLAG_2;
    }
}
/* fzgx:end car_phys_set_params */

/* fzgx:begin car_phys_reset */
#include "mathutil_lc.h"
#include "mathutil_mtxA_get_translate_vec.h"
/* Unknown retail object: .rodata 918, 0.57f (the float twin of the 0.57 that car_phys_set_params reads), no retail reader */
const f32 stcoli_unknown_918 = 0.57f;

void car_phys_reset(CarBody *self, int keep) {
    s32 i;

    vec_set_xyz(&self->momentum, 0.0f, 0.0f, 0.0f);
    self->steer_momentum.x = 0.0f;
    self->steer_momentum.y = 0.0f;
    self->steer_momentum.z = 0.0f;
    self->local_momentum.x = 0.0f;
    self->local_momentum.y = 0.0f;
    self->local_momentum.z = 0.0f;
    vec_set_xyz(&self->angular_momentum, 0.0f, 0.0f, 0.0f);
    vec_set_xyz(&self->course_push, 0.0f, 0.0f, 0.0f);
    vec_set_xyz(&self->push_min, 0.0f, 0.0f, 0.0f);
    vec_set_xyz(&self->push_max, 0.0f, 0.0f, 0.0f);
    self->cleared_float_a = 0.0f;
    self->cleared_float_b = 0.0f;
    self->cleared_float_c = 0.0f;
    vec_set_xyz(&self->wreck_angular_momentum_sum, 0.0f, 0.0f, 0.0f);
    vec_set_xyz(&self->wreck_angular_momentum, 0.0f, 0.0f, 0.0f);
    mathutil_mtxA_tf_vec_xyz(&self->ground_normal, 0.0f, 1.0f, 0.0f);
    mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &self->pos);
    mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &self->prev_pos);
    mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &self->frame_start_pos);

    mathutil_mtxA_push();
    mathutil_mtxA_translate_xyz(0.0f, -0.1f, 0.0f);
    mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &self->ground_point);
    mathutil_mtxA_pop();
    mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &self->unread_pos_copy);

    self->steer = 0.0f;
    self->prev_steer = 0.0f;
    self->drag = 0.0f;
    self->accel = 0.0f;
    self->brake = 0.0f;
    self->slide = 0.0f;
    self->pitch = 0.0f;
    self->ground_proximity = 0.0f;
    self->ground_sect = 0;
    self->ground_ratio = 0.0f;
    self->tilt_impulse_x = 0.0f;
    self->camera_road_up_flag = 0;
    self->tilt_impulse_z = 0.0f;
    self->energy = self->max_energy;
    self->boost_drain_timer = 0;
    self->air_pitch = 0.0f;
    self->boost_timer = 0;
    self->slide_roll_sum = 0.0f;
    self->slide_roll = 0.0f;
    self->run_frames = 0;
    self->speed = 0.0f;
    self->start_charge = 0.0f;
    self->controller_kind = 0;
    self->boost_lift = 0.0f;
    self->grip_timer = 0;
    self->air_frames = 0;
    self->spin_angle = 0;
    self->spin_speed = 0;
    self->spin_dir = 0;
    self->unread_reset_float = 200.0f;
    self->damage = 0.0f;
    self->frame_count = 0;
    self->side_attack_timer = 0;
    self->brake_frames = 0;
    self->attack_destroy_count = 0;
    self->points = 0;
    self->restart_timer = 0;
    self->wall_hit_timer = 0;
    self->surface_flags = 0;
    self->ground_search = 0;
    self->ground_flags = 0;
    self->dash_plate_count = 0;
    self->car_ahead_timer = 0;
    self->car_ahead_index = 255;
    self->countdown_timer = 0;
    self->wreck_timer = 0;
    self->lateral_force = 0.0f;
    self->out_se_played = 0;
    self->boost_lock_timer = 0;
    self->collide_damage_timer = 0;
    self->retired_rumble_timer = 0;
    self->side_attack_tap = 0;
    self->ground_surface_flags = 0;
    self->branch = 4;
    self->restart_blend_speed = 0.0f;
    self->restart_blend = 0.0f;
    self->draw_yaw_target = 0.0f;
    self->draw_yaw = 0.0f;
    self->idle_sway = 0.0f;
    self->wreck_frames = 0;
    self->boost_drain_scale = 1.0f;
    self->cleared_byte = 0;
    self->destroy_reward_timer = 0;
    self->no_damage_timer = 0;
    self->corner_override_latch = 0;
    self->collision_radius = 2.0f;
    {
        Quat identity = {0.0f, 0.0f, 0.0f, 1.0f};

        self->draw_quat = identity;
    }
    self->collision_ignore_mask = -1;
    self->collision_ignore_timer = 0;

    mathutil_mtxA_push();
    mathutilData->mtxA[0][3] = 0.0f;
    mathutilData->mtxA[1][3] = 0.0f;
    mathutilData->mtxA[2][3] = 0.0f;
    mathutil_mtxA_to_mtx(self->body_mtx);
    mathutil_mtxA_to_mtx(self->prev_body_mtx);
    car_phys_calc_tilt_mtx(self);
    mathutil_mtxA_get_3x3(self->restart_body_mtx);
    self->restart_body_mtx[0][3] = self->pos.x;
    self->restart_body_mtx[1][3] = self->pos.y;
    self->restart_body_mtx[2][3] = self->pos.z;
    mathutil_mtx_copy(self->restart_body_mtx, self->restart_target_mtx);
    mathutil_mtxA_pop();

    mathutil_mtxA_push();
    if (self->kind > CAR_RAINP) {
        mathutil_mtxA_translate_xyz(0.0f, 0.5f, 0.0f);
    }
    mathutil_mtxA_to_mtx(self->mtx);
    mathutil_mtxA_to_mtx(self->restart_mtx);
    mathutil_mtxA_pop();

    self->engine_speed = 0.0f;
    self->boost_thrust = 0.0f;
    self->thrust_cut_timer = 0;
    self->thrust_cut_frames = 0;
    vec_set_xyz(&self->effect_pos_x, 0.0f, 0.0f, 0.0f);
    if (keep) {
        self->flags &= BODY_NO_DRIFT_CAMERA | BODY_CPU | BODY_CPU_CONTROL | BODY_NOT_RANKED;
        self->restart_count = 0;
        self->max_speed = 0.0f;
        self->destroy_count = 0;
        self->wall_hit_frames = 0;
        self->boost_count = 0;
    } else {
        self->flags &= BODY_NO_DRIFT_CAMERA | BODY_CPU | BODY_FINISHED | BODY_CPU_CONTROL | BODY_NOT_RANKED;
        self->flags2 &= BODY2_USED_PIT;
    }
    self->flags2 &= ~(BODY2_WRECKED | BODY2_WRECK_TUMBLES | BODY2_EXPLODED | BODY2_EXPLODES | BODY2_TOUCHED_LAVA);

    for (i = 0; i < 4; i++) {
        CarCorner *corner = &self->corners[i];
        BodyPoint *sub = &self->body_points[i];

        corner->flags = 0;
        corner->compression = 0.0f;
        corner->normal_force = 0.0f;
        mathutil_mtxA_tf_point(&corner->pos, &corner->prev_pos);
        mathutil_mtxA_tf_point(&corner->pos, &corner->contact);
        vec_set_xyz(&corner->force, 0.0f, 0.0f, 0.0f);
        mathutil_mtxA_tf_vec_xyz(&corner->hit_normal, 0.0f, 1.0f, 0.0f);
        mathutil_mtxA_tf_vec_xyz(&corner->normal, 0.0f, 1.0f, 0.0f);
        mathutil_mtxA_tf_point_xyz(&sub->sweep_start, 0.0f, 0.1f, 0.0f);
        mathutil_mtxA_tf_point(&sub->pos, &sub->world_pos);
        vec_set_xyz(&sub->push, 0.0f, 0.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        car_phys_clear_track_query(self->track_queries[i]);
    }
    car_phys_clear_curve_cache(self->curve_cache);
    car_phys_reset_progress(self->progress, keep);
}
/* fzgx:end car_phys_reset */

/* fzgx:begin car_phys_reset_at_speed */
void car_phys_reset_at_speed(CarBody *self, f32 value) {
    f64 factor;
    f32 amount;
    f32 one;

    factor = value / 216.0;
    amount = factor * self->mass;
    car_phys_reset(self, 1);
    if (0.0f != value) {
        mathutil_mtxA_tf_vec_xyz(&self->momentum, 0.0f, 0.0f, -amount);
        one = 1.0f;
        self->engine_speed = value / 200.0f;
        self->flags |= BODY_RUNNING;
        self->accel = one;
        self->run_frames = 0x5a;
    }
    car_update_progress_without_race(self, 1);
}
/* fzgx:end car_phys_reset_at_speed */

/* fzgx:begin car_phys_clear_track_query */
void car_phys_clear_track_query(TrackQuery *self) {
    if (self != 0) {
        memset(self, 0, sizeof(*self));
        self->cur = &self->results[0];
        self->prev = &self->results[1];
    }
}
/* fzgx:end car_phys_clear_track_query */

/* fzgx:begin car_phys_clear_curve_cache */
void car_phys_clear_curve_cache(CurveCache *self) {
    if (self != 0) {
        memset(self, 0, sizeof(CurveCache));
    }
}
/* fzgx:end car_phys_clear_curve_cache */

/* fzgx:begin car_phys_reset_progress */
void car_phys_reset_progress(CarProgress *self, int value) {
    if (self != 0) {
        if (value != 0) {
            memset(self, 0, sizeof(CarProgress));
            self->line_cross_count = -1;
            self->gate_mask = -1;
        } else {
            memset(self, 0, offsetof(CarProgress, best_lap_index));
        }
        self->needs_sect_search = value;
        self->sects = &self->followed_sects[0];
        self->sect_ratios = &self->followed_ratios[0];
        self->in_sect[0] = -1;
        self->followed_sects[0] = -1;
        self->nearest_sects[0] = -1;
    }
}
/* fzgx:end car_phys_reset_progress */

/* fzgx:begin car_phys_update */
#include "mathutil_lc.h"

/* game/vec3.h: inlined above */

/* translation column of the current matrix in the locked cache */

static inline void car_phys_set_mtxA_translate(f32 x, f32 y, f32 z) {
    mathutilData->mtxA[0][3] = x;
    mathutilData->mtxA[1][3] = y;
    mathutilData->mtxA[2][3] = z;
}


void car_phys_update(CarBody *body) {
    f32 yaw_momentum;
    f32 steer_torque;
    f32 inv;
    s32 i;
    Vec3 momentum;
    Vec3 hit;
    s32 found;
    u8 n;
    f32 zero;

    if (car_phys_update_restart(body) != 0) {
        body->flags2 &= ~BODY2_UPDATED;
        return;
    }
    body->flags2 |= BODY2_UPDATED;
    car_phys_begin_frame(body, (void *)&found, &hit);
    if (car_phys_probe_ground(body) != 0 && found != 0) {
        body->ground_normal = hit;
    }
    momentum = body->momentum;
    steer_torque = car_phys_apply_steer_torque(body);
    car_phys_update_drift_flags(body);
    yaw_momentum = body->angular_momentum.y;
    if (body->run_frames != 0) {
        for (i = 0; i < 4; i++) {
            car_phys_apply_corner_grip(body, &body->corners[i], yaw_momentum);
        }
    }
    if (body->flags & BODY_LONG_AIRBORNE) {
        body->lateral_force *= 0.02f;
    }
    if (PPC_FABS(body->slide) > 0.009999999776482582) {
        body->lateral_force *= 0.04f;
    }
    car_phys_apply_drive(body, &momentum, steer_torque);
    car_phys_limit_angular_momentum(body);
    mathutil_mtxA_from_mtx(body->body_mtx);
    car_phys_update_air_pitch(body);
    car_phys_apply_gravity_and_align(body);
    car_phys_apply_drag(body);
    inv = 1.0f / body->mass;
    psvec_scale_add(&body->pos, &body->momentum, inv, &body->pos);
    car_phys_hit_mine(body);
    mathutil_mtxA_set_translate(&body->pos);
    car_phys_apply_angular_momentum(body, (&body->angular_momentum), 0.0f);
    zero = 0.0f;
    car_phys_set_mtxA_translate(zero, zero, zero);
    mathutil_mtxA_to_mtx(body->body_mtx);
    if (body->flags & BODY_ACCEL_TAPPED) {
        body->flags |= BODY_ENGINE_KICK;
    }
    if (body->flags & BODY_START_HOLD) {
        body->flags &= ~(BODY_ENGINE_KICK | BODY_LAUNCHED);
    }
    if (body->flags & BODY_RUNNING) {
        n = body->run_frames;
        if (n < 30) {
            if (n % 6 == 0) {
                car_phys_apply_start_shake(body);
            }
        } else if (n < 90) {
            zero = 0.0f;
            body->angular_momentum.x = zero;
            body->angular_momentum.y = zero;
            body->angular_momentum.z = zero;
        }
    }
    if ((body)->wall_hit_timer != 0) {
        (body)->wall_hit_timer--;
    }
    body->flags &= ~(BODY_COMBO_PRESSED | BODY_ACCEL_TAPPED | BODY_HIT_WALL | BODY_PUSHED | BODY_HIT_CAR);
    (body)->unread_reset_float = 200.0f;
    car_phys_move_ground_point(body);
}
/* fzgx:end car_phys_update */

/* fzgx:begin car_phys_collide_cars */
static inline void coli_ignore_no_more(CarBody *car_a, CarBody *car_b) {
    car_a->collision_ignore_mask &= ~(0x80000000U >> car_b->index);
    car_b->collision_ignore_mask &= ~(0x80000000U >> car_a->index);
}

s32 car_phys_collide_cars(CarBody *car_a, CarBody *car_b) {
    f32 bounce_a, bounce_b, cos_a, cos_b, impulse_scale_a, impulse_scale_b, mass_a, mass_b, power_a, power_b, scratch, other_scratch, distance, moved, axis_depth, speed_b, damage;
    f32 radius_a, radius_b;
    f32 scale_a, scale_b, offset_a, impulse_ratio;
    int colliding, both_cpu, destroyed_a, destroyed_b, a_takes_damage, b_takes_damage;
    ContactAxisResult contact_a;
    ContactAxisResult contact_b;
    Vec3 hit_pos_a, hit_pos_b, start_a, start_b, momentum_a, momentum_b, normal;
    Vec3 impulse_a, impulse_b, midpoint, hit_axis, scaled_impulse, half_normal, local_impulse;
    f32 hit_time;
    s32 no_motion;

    if ((car_a->flags2 | car_b->flags2) & BODY2_WRECKED) return 0;
    if (car_a->flags & BODY_NOT_RANKED) {
        if (car_a->kind >= 2) scale_a = 1.0f;
        else scale_a = car_enlarged_scales[car_a->kind * 2 + 1];
        radius_a = car_a->collision_radius * scale_a;
        radius_a = 0.8f * radius_a;
        mass_a = car_a->mass;
    } else {
        radius_a = car_a->collision_radius;
        mass_a = car_a->mass;
    }
    if (car_b->flags & BODY_NOT_RANKED) {
        if (car_b->kind >= 2) scale_b = 1.0f;
        else scale_b = car_enlarged_scales[car_b->kind * 2 + 1];
        radius_b = car_b->collision_radius * scale_b;
        radius_b = 0.8f * radius_b;
        mass_b = car_b->mass;
    } else {
        radius_b = car_b->collision_radius;
        mass_b = car_b->mass;
    }
    distance = vec3_distance(&car_a->pos, &car_b->pos);
    if (distance > radius_b + (radius_a + (car_a->speed / 216.0 + car_b->speed / 216.0))) {
        coli_ignore_no_more(car_a, car_b);
        return 0;
    }
    car_phys_update_car_ahead_dir(car_a, car_b, distance);
    car_phys_update_car_ahead_dir(car_b, car_a, distance);
    moved = vec3_distance(&car_a->frame_start_pos, &car_a->pos);
    if (moved > 13.88888888888889) {
        psvec_sub(&car_a->pos, &car_a->frame_start_pos, &start_a);
        mathutil_vec_set_len(13.888889f, &start_a, &start_a);
        psvec_add(&car_a->pos, &start_a, &start_a);
        mathutil_vec_set_len((13.88888888888889 * mass_a), &car_a->momentum, &momentum_a);
    } else {
        start_a = car_a->frame_start_pos;
        momentum_a = car_a->momentum;
    }
    moved = vec3_distance(&car_b->frame_start_pos, &car_b->pos);
    if (moved > 13.88888888888889) {
        psvec_sub(&car_b->pos, &car_b->frame_start_pos, &start_b);
        mathutil_vec_set_len(13.888889f, &start_b, &start_b);
        psvec_add(&car_b->pos, &start_b, &start_b);
        mathutil_vec_set_len((13.88888888888889 * mass_b), &car_b->momentum, &momentum_b);
    } else {
        start_b = car_b->frame_start_pos;
        momentum_b = car_b->momentum;
    }
    if (!car_phys_sweep_spheres(&start_a, &car_a->pos, &start_b, &car_b->pos, &hit_time, &no_motion, radius_a, radius_b)) {
        if (!no_motion) { coli_ignore_no_more(car_a, car_b); }
        return 0;
    }
    other_scratch = radius_a + radius_b;
    hit_time = 1.0f - hit_time;
    mathutil_vec_lerp(&start_a, &car_a->pos, &hit_pos_a, hit_time);
    mathutil_vec_lerp(&start_b, &car_b->pos, &hit_pos_b, hit_time);
    scratch = vec3_distance(&hit_pos_a, &hit_pos_b);
    colliding = 0;
    if (scratch < other_scratch && scratch > FLT_EPSILON) colliding = 1;
    if (colliding) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (BIT_TEST_MSB(car_a->collision_ignore_mask, car_b->index) || BIT_TEST_MSB(car_b->collision_ignore_mask, car_a->index)) colliding = 0;
    } else {
        coli_ignore_no_more(car_a, car_b);
    }
    if (colliding) {
        psvec_sub(&hit_pos_b, &hit_pos_a, &normal);
        mathutil_vec_normalize_len(&normal);
        {
            f32 offsetB = 0.5f * ((0.01f + other_scratch) - scratch);
            offset_a = -offsetB;
            psvec_scale_add(&hit_pos_a, &normal, offset_a, &car_a->pos);
            psvec_scale_add(&hit_pos_b, &normal, offsetB, &car_b->pos);
        }
        psvec_add(&car_a->pos, &car_b->pos, &midpoint);
        psvec_scale(&midpoint, 0.5f, &midpoint);
        other_scratch = car_phys_calc_contact_axis(car_a, &contact_a, &midpoint);
        axis_depth = car_phys_calc_contact_axis(car_b, &contact_b, &midpoint);
        if (other_scratch > axis_depth) hit_axis = contact_a.axis;
        else {
            hit_axis.x = -contact_b.axis.x;
            hit_axis.y = -contact_b.axis.y;
            hit_axis.z = -contact_b.axis.z;
        }
        other_scratch = vec3_len(&momentum_a);
        if (other_scratch > FLT_EPSILON) scratch = other_scratch * (mathutil_vec_cos_between_unchecked(&hit_axis, &momentum_a) / mass_a);
        else scratch = 0.0f;
        other_scratch = vec3_len(&momentum_b);
        if (other_scratch > FLT_EPSILON) speed_b = other_scratch * (mathutil_vec_cos_between_unchecked(&hit_axis, &momentum_b) / mass_b);
        else speed_b = 0.0f;
        impulse_ratio = (2.0f * (scratch - speed_b)) / (mass_a + mass_b);
        car_a->engine_speed += 800.0f * (contact_a.axis_z * impulse_ratio);
        car_b->engine_speed += 800.0f * (contact_b.axis_z * impulse_ratio);
        if (car_a->engine_speed < 0.0f) car_a->engine_speed = 0.0f;
        if (car_b->engine_speed < 0.0f) car_b->engine_speed = 0.0f;
        {
            scratch = mass_a * impulse_ratio;
            other_scratch = -mass_b * impulse_ratio;
            power_a = car_phys_get_hit_power(car_a, car_b->flags & BODY_CPU);
            power_b = car_phys_get_hit_power(car_b, car_a->flags & BODY_CPU);
            if (car_a->flags & BODY_ENERGY_OUT) {
                power_a *= 1.5f;
                power_b *= 1.2f;
            }
            if (car_b->flags & BODY_ENERGY_OUT) {
                power_b *= 1.5f;
                power_a *= 1.2f;
            }
            impulse_scale_a = power_b * (other_scratch * mass_a);
            impulse_scale_b = power_a * (scratch * mass_b);
        }
        psvec_scale(&normal, impulse_scale_a, &impulse_a);
        psvec_scale(&normal, impulse_scale_b, &impulse_b);
        scaled_impulse.x = 0.95f * (impulse_a.x * car_a->ground_normal.x);
        scaled_impulse.y = 0.95f * (impulse_a.y * car_a->ground_normal.y);
        scaled_impulse.z = 0.95f * (impulse_a.z * car_a->ground_normal.z);
        psvec_sub(&impulse_a, &scaled_impulse, &impulse_a);
        scaled_impulse.x = 0.95f * (impulse_b.x * car_b->ground_normal.x);
        scaled_impulse.y = 0.95f * (impulse_b.y * car_b->ground_normal.y);
        scaled_impulse.z = 0.95f * (impulse_b.z * car_b->ground_normal.z);
        psvec_sub(&impulse_b, &scaled_impulse, &impulse_b);
        *(&car_a->unread_push) = impulse_a;
        *(&car_b->unread_push) = impulse_b;
        if ((car_a->flags | car_b->flags) & (BODY_SPIN_ATTACK | BODY_SIDE_ATTACK)) bounce_a = bounce_b = 1.5f;
        else bounce_a = bounce_b = 2.2f;
        if (car_a->flags & BODY_NOT_RANKED) bounce_a = 1.0f;
        if (car_b->flags & BODY_NOT_RANKED) bounce_b = 1.0f;
        psvec_scale(&impulse_a, bounce_a, &scaled_impulse);
        if (vec3_len(&car_a->momentum) > 0.1f &&
            vec3_len(&impulse_a) > 0.1f) {
            cos_a = mathutil_vec_cos_between_unchecked(&car_a->momentum, &impulse_a);
            if (cos_a > 0.0f) cos_a = 0.0f;
            cos_a = 1.0f + 0.7f * cos_a;
            psvec_scale(&scaled_impulse, cos_a, &scaled_impulse);
        }
        psvec_add(&scaled_impulse, &momentum_a, &car_a->momentum);
        psvec_scale(&impulse_b, bounce_b, &scaled_impulse);
        if (vec3_len(&car_b->momentum) > 0.1f &&
            vec3_len(&impulse_b) > 0.1f) {
            cos_b = mathutil_vec_cos_between_unchecked(&car_b->momentum, &impulse_b);
            if (cos_b > 0.0f) cos_b = 0.0f;
            cos_b = 1.0f + 0.7f * cos_b;
            psvec_scale(&scaled_impulse, cos_b, &scaled_impulse);
        }
        psvec_add(&scaled_impulse, &momentum_b, &car_b->momentum);
        mathutil_mtxA_push();
        destroyed_a = 0;
        destroyed_b = 0;
        if ((car_a->flags & BODY_CPU) && (car_b->flags & BODY_CPU)) both_cpu = 1;
        else both_cpu = 0;
        a_takes_damage = b_takes_damage = 1;
        if (!(car_a->flags & BODY_CPU)) {
            if ((car_b->flags & BODY_CPU) && (car_a->flags & (BODY_SPIN_ATTACK | BODY_SIDE_ATTACK)) && !(car_b->flags & (BODY_SPIN_ATTACK | BODY_SIDE_ATTACK))) a_takes_damage = 0;
        } else {
            if (!(car_b->flags & BODY_CPU) && (car_b->flags & (BODY_SPIN_ATTACK | BODY_SIDE_ATTACK)) && !(car_a->flags & (BODY_SPIN_ATTACK | BODY_SIDE_ATTACK))) b_takes_damage = 0;
        }
        mathutil_mtxA_from_mtx(car_a->body_mtx);
        psvec_scale(&normal, -0.5f, &half_normal);
        mathutil_mtxA_rigid_inv_tf_vec(&half_normal, &half_normal);
        mathutil_mtxA_rigid_inv_tf_vec(&impulse_a, &local_impulse);
        car_a->tilt_impulse_x += local_impulse.x;
        car_a->tilt_impulse_z += local_impulse.z;
        {
            f32 damage0;
            damage0 = (power_b * (0.002f * vec3_len(&impulse_a))) / power_a;
            if (both_cpu) damage0 *= 0.001f;
            if (car_b->flags & BODY_ENERGY_OUT) damage0 *= 0.3f;
            if (a_takes_damage && !car_a->collide_damage_timer && car_phys_take_damage(car_a, damage0)) destroyed_a = 1;
            RumbleSetUnlessRetired(car_a->port, (void *)RUMBLE_HALF_BRAKE, (void *)12);
            mathutil_mtxA_from_mtx(car_b->body_mtx);
            psvec_scale(&normal, 0.5f, &half_normal);
            mathutil_mtxA_rigid_inv_tf_vec(&half_normal, &half_normal);
            mathutil_mtxA_rigid_inv_tf_vec(&impulse_b, &local_impulse);
            car_b->tilt_impulse_x += local_impulse.x;
            car_b->tilt_impulse_z += local_impulse.z;
            damage = (power_a * (0.002f * vec3_len(&impulse_b))) / power_b;
            if (both_cpu) damage *= 0.001f;
            if (car_a->flags & BODY_ENERGY_OUT) damage *= 0.3f;
            if (b_takes_damage && !car_b->collide_damage_timer && car_phys_take_damage(car_b, damage)) destroyed_b = 1;
            if (destroyed_a) {
                car_phys_reward_destroy(car_b);
                if (car_b->camera_slot != -1 && !(car_b->flags & (BODY_CPU | BODY_CPU_CONTROL))) sound_se_play(SE_MACHINE_DESTROYED);
            }
            if (destroyed_b) {
                car_phys_reward_destroy(car_a);
                if (car_a->camera_slot != -1 && !(car_a->flags & (BODY_CPU | BODY_CPU_CONTROL))) sound_se_play(SE_MACHINE_DESTROYED);
            }
            RumbleSetUnlessRetired(car_b->port, (void *)RUMBLE_HALF_BRAKE, (void *)12);
            damage = damage0 + damage;
        }
        if (damage > 0.4) {
            RumbleSetUnlessRetired(car_a->port, (void *)RUMBLE_ON, (void *)9);
            RumbleSetUnlessRetired(car_b->port, (void *)RUMBLE_ON, (void *)9);
        } else if (damage > 0.1) {
            RumbleSetUnlessRetired(car_a->port, (void *)RUMBLE_HALF, (void *)9);
            RumbleSetUnlessRetired(car_b->port, (void *)RUMBLE_HALF, (void *)9);
        }
        if (car_a->flags & BODY_ENERGY_OUT) car_a->energy = 0.0f;
        if (car_b->flags & BODY_ENERGY_OUT) car_b->energy = 0.0f;
        mathutil_mtxA_pop();
        car_a->flags |= BODY_RUNNING | BODY_HIT_CAR;
        car_b->flags |= BODY_RUNNING | BODY_HIT_CAR;
        return 1;
    }
    return 0;
}
/* fzgx:end car_phys_collide_cars */

/* fzgx:begin car_phys_check_restart */
// 1 if the car has to be put back on the course; also plays the crash and out of energy sounds once.

int car_phys_check_restart(CarBody *self, int force) {
    int result;
    int test;

    result = 0;
    if (self->flags & BODY_OUT_OF_COURSE) {
        if (self->flags & BODY_CAN_RESTART) {
            result = 1;
        } else if (self->flags & BODY_FINISHED) {
            result = 1;
        }
        if (!(self->flags & BODY_FINISHED) && self->out_se_played == 0) {
#if VERSION != VERSION_JPN
            if (mode_current == MD_STORY && (char)story_progress.chapter == 5) {
            } else if ((char)story_progress.chapter == 6) {
            } else
#else
            if (mode_current == MD_STORY && (char)story_progress.chapter == 6) {
            } else
#endif
            if (self->camera_slot != -1 && !(self->flags & (BODY_CPU | BODY_CPU_CONTROL))) {
                sound_se_play(SE_CALL_COURSE_OUT);
            }
            self->out_se_played = 1;
        }
    } else {
        test = self->flags & BODY_ENERGY_OUT;
        if (test && self->out_se_played == 0 && !(self->flags & BODY_FINISHED)) {
            if (self->camera_slot != -1 && !(self->flags & (BODY_CPU | BODY_CPU_CONTROL))) {
                sound_se_play(SE_CALL_ENERGY_OUT);
            }
            self->out_se_played = 1;
        }
        if ((self->flags & BODY_CAN_RESTART) && test) {
            if ((self->flags & (BODY_FINISHED | BODY_HIT_WALL | BODY_HIT_CAR)) || force) {
                result = 1;
            }
        }
    }
    if ((self->flags & BODY_CRASHED) && (self->flags & BODY_CAN_RESTART)) {
        result = 1;
    }
    if (self->flags & BODY_TIME_UP) {
        result = 0;
    }
    return result;
}
/* fzgx:end car_phys_check_restart */

/* fzgx:begin car_phys_end_frame */
static void car_phys_update_speed(CarBody *car)
{
    f32 momentum_len;
    s32 below;

    if (car->flags & BODY_START_HOLD) {
        car->speed = 0.0f;
    } else {
        momentum_len = vec3_len(&car->momentum);
        car->speed = 216.0 * (momentum_len / car->mass);
        if (car->speed > car->max_speed) {
            below = car->speed < 80.0f + car->max_speed;
            below |= car->speed < 1700.0f;
            below &= !(car->flags & (BODY_HIT_WALL | BODY_PUSHED | BODY_HIT_CAR));
            if (below) {
                car->max_speed = car->speed;
            }
        }
    }
}

static void car_phys_start_restart_timer(CarBody *car, s32 contact)
{
    if (car->restart_timer == 0) {
        car->restart_timer = 180;
        if ((car->flags & BODY_ENERGY_OUT) && ((car->flags & (BODY_HIT_WALL | BODY_HIT_CAR)) || contact != 0)) {
            car->restart_timer += 90.0;
        }
        if (car->flags & BODY_CRASHED) {
            car->restart_timer = 180;
        }
    }
}

void car_phys_end_frame(CarBody *car) {
    s32 i;
    s32 contact;
    f32 speed;
    f32 y;
    f32 zero;
    u32 flags;
    Car *car_data;

    if (!(car->flags2 & BODY2_UPDATED)) {
        return;
    }
    mathutil_mtxA_from_mtx(car->body_mtx);
    mathutil_mtxA_set_translate(&car->pos);
    if (car->wreck_timer != 0) {
        car_phys_update_wreck(car);
    }
    if ((car->surface_flags / SURFACE_LAVA) & 1) {
        car_phys_take_damage(car, 0.33333334f);
        contact = 1;
        if ((car->flags2 & BODY2_TOUCHED_LAVA) && (car->flags & BODY_ENERGY_OUT)) {
            car_phys_crash(car);
        }
    }
    mathutil_mtxA_from_mtx(car->body_mtx);
    mathutil_mtxA_set_translate(&car->pos);
    for (i = 0; i < 4; i++) {
        CarCorner *corner = &car->corners[i];
        BodyPoint *point = &car->body_points[i];
        corner->prev_pos = corner->contact;
        mathutil_mtxA_tf_point_xyz(&corner->contact, corner->pos.x, corner->pos.y + corner->compression - corner->rest_length, corner->pos.z);
        point->sweep_start = point->world_pos;
        mathutil_mtxA_tf_point(&point->pos, &point->world_pos);
    }
    if (!(car->flags2 & BODY2_WRECKED)) {
        y = car->pos.y;
        if (y < -5000.0f || stcoli_data->min_y[0] - 900.0f > y) {
            car_phys_crash(car);
        }
    }
    if (car->pos.y < -10000.0f) {
        car->pos.y = -10000.0f;
        zero = 0.0f;
        car->momentum.x = zero;
        car->momentum.y = zero;
        car->momentum.z = zero;
    }
    car_phys_calc_draw_mtx(car);
    car_phys_update_speed(car);
    if (car_phys_check_restart(car, 1) != 0) {
        car_phys_start_restart_timer(car, contact);
    } else {
        flags = car->flags;
        if (!(flags & (BODY_CAN_RESTART | BODY_CPU | BODY_RETIRED))) {
            if ((flags & BODY_ENERGY_OUT) && car->wreck_timer == 0) {
                car_phys_throw_wreck(car);
            }
        } else if ((flags & (BODY_ENERGY_OUT | BODY_CPU)) == (BODY_ENERGY_OUT | BODY_CPU)) {
            speed = car->speed;
            if (speed < 10.0f) {
                zero = 0.0f;
                car->momentum.x = zero;
                car->momentum.y = zero;
                car->momentum.z = zero;
                car->pos = car->prev_pos;
                car->flags |= BODY_RETIRED;
                car_data = car_get_data(car->index);
                if (!(car->flags2 & BODY2_EXPLODED)) {
                    car->flags2 |= BODY2_EXPLODES;
                    car_data->flags |= CAR_FLAG_DESTROYED;
                }
                car->flags2 |= BODY2_EXPLODED;
                if (game_total_frame_count + car->index == 0) {
                    sound_se_play(SE_EXPLOSION_SMALL);
                    if (car->camera_slot != -1 && !(car->flags & (BODY_CPU | BODY_CPU_CONTROL))) {
                        sound_se_play(SE_MACHINE_LOST);
                    }
                }
            } else if (speed < 100.0f) {
                psvec_scale(&car->momentum, 0.95f, &car->momentum);
            } else if (speed < 400.0f) {
                psvec_scale(&car->momentum, 0.99f, &car->momentum);
            }
        }
    }
    if (car->car_ahead_timer == 0 && !(car->flags & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE))) {
        if (vec3_len(&car->car_ahead_dir) < 200.0f) {
            car->car_ahead_timer = 60;
        }
    }
}
/* fzgx:end car_phys_end_frame */

/* fzgx:begin car_phys_take_damage */
int car_phys_take_damage(CarBody *self, f32 value) {
    f32 amount;
    f32 energy;
    int result;

    if (self->restart_timer != 0 || self->no_damage_timer != 0) {
        return 0;
    }

    amount = value * self->damage_scale;
    if ((self->flags & BODY_CPU) == 0 && amount > 20.0f) {
        amount = 20.0f;
    }

    if (amount > 1.01f * self->max_energy) {
        amount = 1.01f * self->max_energy;
    }

    self->damage = amount;
    energy = self->energy - self->damage;
    self->energy = energy;
    if (energy < 0.0f) {
        if ((self->flags & (BODY_ENERGY_OUT | BODY_FINISHED)) != 0) {
            result = 0;
        } else {
            result = 1;
            self->no_damage_timer = 0x3c;
        }
        self->flags |= BODY_ENERGY_OUT;
        self->energy = 0.0f;
        self->engine_speed = 0.0f;
        return result;
    }

    return 0;
}
/* fzgx:end car_phys_take_damage */

/* fzgx:begin car_phys_crash */
void car_phys_crash(CarBody *self) {
    Car *result;
    f32 zero;

    result = car_get_data(self->index);
    if ((self->flags2 & BODY2_WRECKED) == 0) {
        if ((s8)(u8)self->port != -1) {
            RumbleSetUnlessRetired((s8)(u8)self->port, (void *)(RUMBLE_ON), (void *)(0x1e));
        }
        zero = 0.0f;
        self->flags |= BODY_OUT_OF_COURSE;
        self->flags |= BODY_ENERGY_OUT;
        self->flags |= BODY_HIT_WALL;
        self->flags |= BODY_CRASHED;
        self->flags2 |= BODY2_WRECKED;
        self->energy = zero;
        self->engine_speed = zero;
        self->momentum.x = zero;
        self->momentum.y = zero;
        self->momentum.z = zero;
        self->angular_momentum.x = zero;
        self->angular_momentum.y = zero;
        self->angular_momentum.z = zero;
        self->speed = zero;
        self->flags2 &= ~BODY2_EXPLODED;
        result->flags &= ~CAR_FLAG_DESTROYED;
        result->flags |= CAR_FLAG_GONE;
    }
}
/* fzgx:end car_phys_crash */

/* fzgx:begin car_phys_finish_race */
void car_phys_finish_race(CarBody *self) {
    u16 value;
    f32 add;
    f32 elapsed;
    u32 delta;

    if ((self->flags & BODY_FINISHED) == 0) {
        value = self->points;
        add = 0.5f * self->energy;
        elapsed = value + add;
        delta = ((u32)self->wall_hit_frames * 60) / 60;
        self->points = elapsed;
        if (self->boost_count == 0) {
            self->points += 25;
        }
        if (self->dash_plate_count == 0) {
            self->points += 25;
        }
        if ((self->flags2 & BODY2_USED_PIT) == 0) {
            self->points += 40;
        }
        if (self->flags & BODY_ENERGY_OUT) {
            self->points += 25;
        }
        if (self->points > delta) {
            self->points -= delta;
        } else {
            self->points = 0;
        }
    }
    self->flags |= BODY_FINISHED;
}
/* fzgx:end car_phys_finish_race */

/* fzgx:begin car_phys_sweep_spheres */
s32 car_phys_sweep_spheres(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, f32 *out, s32 *flag, f32 radius_a, f32 radius_b) {
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len2;
    f32 cterm;
    f32 dot;
    f32 disc;

    *out = 100.0f;
    *flag = 0;

    ux = a->x - c->x;
    uy = a->y - c->y;
    uz = a->z - c->z;
    dx = b->x - d->x - ux;
    dy = b->y - d->y - uy;
    dz = b->z - d->z - uz;
    len2 = dx * dx + dy * dy + dz * dz;

    if (FLT_EPSILON > len2) {
        *flag = 1;
        return 0;
    }

    dot = ux * dx + uy * dy + uz * dz;
    cterm = ux * ux + uy * uy + uz * uz - (radius_a + radius_b) * (radius_a + radius_b);
    disc = dot * dot - len2 * cterm;

    if (0.0f > disc) {
        return 0;
    }
    if (0.0f >= cterm) {
        *out = 0.0f;
        return 1;
    }
    if (!(0.0f >= (cterm + (dot + (len2 + dot))))) {
        if (0.0f <= dot) {
            return 0;
        }
        if (-dot >= len2) {
            return 0;
        }
    }
    *out = -(dot + mathutil_sqrt(disc)) / len2;
    return 1;
}
/* fzgx:end car_phys_sweep_spheres */

/* fzgx:begin car_phys_apply_steer_torque */
// Adds the yaw torque of the steering; less for each drifting corner.

// 0x5c

f32 car_phys_apply_steer_torque(CarBody *body) {
    f32 torque, v, s;
    u32 flags = body->flags;
    int i;

    if (!(flags & BODY_RUNNING)) {
        return 0.0f;
    }

    v = 1.0f;
    s = 0.25f;
    for (i = 0; i < 4; i++) {
        if (body->corners[i].flags & CORNER_SLIDING) {
            v -= s;
        }
    }

    torque = body->slide_steer_torque * (body->slide * body->steer);
    v *= torque;
    torque = body->steer_torque + v;
    torque *= -body->steer;
    if (flags & BODY_SIDE_ATTACK) {
        torque *= 0.3f;
    }

    {
        f32 t = 1.5f * torque;
        body->angular_momentum.y += t;
    }
    if (PPC_FABS(body->angular_momentum.y) < 1.0) {
        body->angular_momentum.y = 0.0f;
    }
    body->prev_steer = body->steer;
    return torque;
}
/* fzgx:end car_phys_apply_steer_torque */

/* fzgx:begin car_phys_apply_drive */
void car_phys_apply_drive(CarBody *body, Vec3 *momentum, f32 steer_torque)
{
    Vec3 push;
    Vec3 kick;
    f32 drive;
    f32 grip;
    f32 side_momentum;
    f32 momentum_len;
    f32 slip;
    f32 steer_turn;
    f32 turn_deg;
    f32 *mtx;

    drive = -body->local_momentum.z;
    side_momentum = PPC_FABS(body->local_momentum.x);
    momentum_len = vec3_len(&body->steer_momentum);
    if (!(body->flags & (BODY_HIT_WALL | BODY_PUSHED | BODY_HIT_CAR)) && momentum_len > (10.0f * body->mass) / 216.0) {
        slip = body->steer_momentum.z / momentum_len;
        slip *= slip;
        slip = (1.0f - slip) * body->slip_scale;
        if (slip > 1.0f) {
            slip = 1.0f;
        }
    } else {
        slip = 0.0f;
    }
    drive = car_phys_calc_drive_force(body, drive, side_momentum, slip);
    grip = car_phys_get_road_heading_cos(body);
    grip = 0.6f + (f64)(0.55f * PPC_FABS(grip));
    if (grip > 1.0f) {
        grip = 1.0f;
    }
    drive *= grip;
    psvec_scale(&body->momentum, grip, &body->momentum);

    if (body->flags & BODY_BOOSTING) {
        body->tilt_impulse_z += 0.05f * drive;
    } else {
        body->tilt_impulse_z += 0.25f * drive;
    }

    if (body->flags & BODY_AIRBORNE) {
        mtx = av_system_mathutil_data->mtxA[0];
        grip = 3.4f * (0.3f + ((mtx[10] * body->ground_normal.z) + ((mtx[2] * body->ground_normal.x) + (mtx[6] * body->ground_normal.y))));
        if (grip > 1.0f) {
            grip = 1.0f;
        } else {
            if (grip < 0.0f) {
                grip = 0.0f;
            }
            grip *= grip;
        }
    } else {
        grip = 1.0f;
    }

    mathutil_mtxA_push();
    steer_turn = body->steer * body->steer_yaw_scale;
    turn_deg = -(steer_turn + (body->slide * body->slide_yaw_scale));
    if (body->flags & BODY_SIDE_ATTACK) {
        turn_deg = 0.0f;
    }
    body->draw_yaw_target = 0.75f * -steer_turn;
    mathutil_mtxA_rotate_y((s32)(ANGLE_PER_DEGREE * CLAMP_LOW_FIRST(turn_deg, -45.0f, 45.0f)));
    mathutil_mtxA_tf_vec_xyz(&push, 0.0f, 0.0f, -drive * grip);
    psvec_add(&push, &body->momentum, &body->momentum);
    mathutil_mtxA_pop();

    momentum_len = vec3_len(&body->momentum);
    if (momentum_len / body->mass > 0.9259259259259259) {
        if (body->side_attack_timer == 6) {
            f32 limit = momentum_len;
            if (momentum_len > 5.555555555555555 * body->mass) {
                limit = 5.555555555555555 * body->mass;
            }
            mathutil_mtxA_tf_vec_xyz(&kick, body->side_attack_kick * limit, 0.0f, 0.0f);
            psvec_add(&kick, &body->momentum, &body->momentum);
        }
        if ((body->surface_flags / SURFACE_JUMP_PLATE) & 1) {
            mathutil_mtxA_tf_vec_xyz(&kick, 0.0f, 1.13f * momentum_len, 0.0f);
            psvec_add(&kick, &body->momentum, &body->momentum);
            body->flags2 |= BODY2_JUMPED;
            body->angular_momentum.x = 0.0f;
            body->angular_momentum.z = 0.0f;
        }
    }

    body->slide_roll = body->slide_roll_sum / 20.0f;
    body->slide_roll_sum = body->slide_roll_sum + ((8.0f * body->slide) - (5.0f * body->slide_roll));
}
/* fzgx:end car_phys_apply_drive */

/* fzgx:begin car_phys_update_drift_flags */
void car_phys_update_drift_flags(CarBody *self) {
    u32 flags;
    int trigger;

    if (self->grip_timer != 0) {
        self->grip_timer--;
    }
    flags = self->flags;
    if ((flags & BODY_AIRBORNE) == 0) {
        if (self->engine_speed > 0.1f) {
            if ((flags & BODY_ACCEL_TAPPED) != 0) {
                self->corners[0].flags &= ~CORNER_SLIDING;
                self->corners[1].flags &= ~CORNER_SLIDING;
                self->corners[2].flags &= ~CORNER_SLIDING;
                self->corners[3].flags &= ~CORNER_SLIDING;
                self->grip_timer = self->grip_frames;
            } else {
                trigger = 0;
                if ((flags & BODY_COMBO_PRESSED) != 0 &&
                    PPC_FABS(self->steer) > 0.10000000149011612) {
                    trigger = 1;
                }
                if ((self->flags & BODY_SPIN_ATTACK) != 0) {
                    trigger = 1;
                }
                if (trigger != 0) {
                    self->corners[0].flags |= CORNER_SLIDING;
                    self->corners[1].flags |= CORNER_SLIDING;
                    self->corners[2].flags |= CORNER_SLIDING;
                    self->corners[3].flags |= CORNER_SLIDING;
                }
            }
        }
    } else {
        self->corners[0].flags &= ~CORNER_SLIDING;
        self->corners[1].flags &= ~CORNER_SLIDING;
        self->corners[2].flags &= ~CORNER_SLIDING;
        self->corners[3].flags &= ~CORNER_SLIDING;
    }
    flags = self->flags;
    if ((flags & BODY_DRIFTING) != 0 &&
        PPC_FABS(self->steer) < 0.10000000149011612) {
        self->flags &= ~BODY_DRIFTING;
    }
    if (PPC_FABS(self->slide) > 0.30000001192092896) {
        self->flags |= BODY_DRIFTING;
    }
    if ((self->flags & BODY_DRIFTING) == 0) {
        return;
    }
    self->corners[0].flags |= CORNER_DRIFT_INPUT;
    self->corners[1].flags |= CORNER_DRIFT_INPUT;
    self->corners[2].flags |= CORNER_DRIFT_INPUT;
    self->corners[3].flags |= CORNER_DRIFT_INPUT;
}
/* fzgx:end car_phys_update_drift_flags */

/* fzgx:begin car_phys_calc_course_push */
/* the track query result a corner's M+0x488[k] pair points at */

/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */


#define MINMAX(lo, hi, c)         \
    if (game_scene_work->scratchVec.c > (hi).c) {        \
        (hi).c = game_scene_work->scratchVec.c;          \
    } else if (game_scene_work->scratchVec.c < (lo).c) { \
        (lo).c = game_scene_work->scratchVec.c;          \
    }

static inline void car_phys_add_bounds(Vec3 *v, Vec3 *lo, Vec3 *hi)
{
    mathutil_mtxA_tf_vec(v, &game_scene_work->scratchVec);
    MINMAX(*lo, *hi, x)
    MINMAX(*lo, *hi, y)
    MINMAX(*lo, *hi, z)
}

s32 car_phys_calc_course_push(CarBody *body)
{
    Vec3 vecs[4][4];
    Vec3 lo[3];
    Vec3 hi[3];
    u32 masks[4];
    Vec3 center_push;
    Vec3 swept_center;
    Vec3 sum0;
    Vec3 sum1;
    u32 mask;
    u32 *row_mask;
    u32 wall_sides;
    s32 hit;
    s32 k;
    s32 nearest_sect;
    s32 followed_sect;
    s32 i;
    s32 j;
    s32 found;
    f32 len1;
    f32 len0;
    s32 sect;
    BodyPoint *nearest_point;
    TrackResult *result;
    u32 flags;
    CarCorner *corner;
    TrackQuery *pair;
    BodyPoint *point;
    s32 pushed;
    SceneWork *scene;
    BodyPoint *body_point;
    f32 dist;
    u32 *refs[4][4];
    f32 best;
    s32 nearest;

    mask = COLI_SECT_GIVEN | COLI_OBJECTS;
    if (body->flags & BODY_AIRBORNE) {
        mask |= COLI_AIR_OBJECTS | COLI_CRASH_IN_VIEW | COLI_CRASH | COLI_OUT_OF_COURSE;
    }
    hit = car_phys_sweep_center(body, &body->body_points[0].sweep_start, NULL, mask, &center_push, &swept_center);
    nearest_sect = car_get_nearest_sect(body->index);
    followed_sect = car_get_followed_sect(body->index);
    flags = COLI_ROADSIDE | COLI_SECT_GIVEN | COLI_WALLS | COLI_ROAD;
    if (nearest_sect < 0 || nearest_sect == followed_sect) {
        flags |= COLI_ROAD_FROM_BEHIND;
    }
    switch (stage_get_course_id()) {
    case COURSE_TRIDENT:
        if (body->branch < 4) {
            flags |= 0x80000000 >> body->branch;
        }
        break;
    case COURSE_SPLIT_OVAL:
        sect = *body->progress->sects;
        if (sect >= 0x62 && sect <= 0x77) {
            flags |= 0x80000000 >> body->branch;
        }
        break;
    case COURSE_LOOP_CROSS:
        sect = *body->progress->sects;
        if ((sect >= 0x22 && sect <= 0x24) || (sect >= 0x2D && sect <= 0x2F)) {
            flags |= 0x80000000 >> body->branch;
        }
        break;
    case COURSE_SLIM_LINE_SLITS:
        sect = *body->progress->sects;
        if ((sect >= 0x77 && sect <= 0x8E) || (sect >= 0xAA && sect <= 0xC4)) {
            flags |= 0x80000000 >> body->branch;
        }
        break;
    }
    row_mask = masks;
    masks[0] = 0;
    masks[1] = 0;
    masks[2] = 0;
    masks[3] = 0;
    point = body->body_points;
    for (i = 0; i < 4; i++, point++) {
        pair = body->track_queries[i];
        car_phys_sweep_point(body, point, pair, flags, vecs[i], refs[i], masks, 1 << (31 - i));
    }
    for (i = 0; i < 4; i++) {
        result = body->track_queries[i]->prev;
        if (hit) {
            result->center_push = center_push;
        } else {
            result->center_push.x = 0.0f;
            result->center_push.y = 0.0f;
            result->center_push.z = 0.0f;
        }
    }
    if (body->ground_proximity <= FLT_EPSILON) {
        body->corner_override_latch = 0;
    } else if (!(body->ground_flags & (ROAD_CYLINDER | ROAD_OPEN_CYLINDER)) && (body->flags & BODY_AIRBORNE)) {
        body->corner_override_latch = 0;
    }
    found = 0;
    if ((stage_get_course_id() != COURSE_DOUBLE_BRANCHES && stage_get_course_id() != COURSE_STORY_3) || hit == 0) {
        for (i = 0; i < 4; i++) {
            pair = body->track_queries[i];
            if (body->corner_override_latch != 0 || (pair->prev->flags & COLI_BRANCHES) != COLI_BRANCHES) {
                if (!(body->flags & BODY_AIRBORNE) && body->ground_proximity > FLT_EPSILON) {
                    body->corner_override_latch = 1;
                }
                found = 1;
                break;
            }
        }
    }
    corner = body->corners;
    for (i = 0; i < 4; i++, corner++) {
        if (found) {
            corner->flags |= CORNER_OFF_ROAD;
            masks[0] = 0;
            vecs[i][0].x = 0.0f;
            vecs[i][0].y = 0.0f;
            vecs[i][0].z = 0.0f;
            vecs[i][1] = vecs[i][3];
            masks[1] = masks[3];
            if (refs[i][0] != NULL) {
                *refs[i][0] &= 0x0FFFFFFF;
            }
            if (refs[i][1] != NULL) {
                *refs[i][1] &= 0x0FFFFFFF;
            }
        } else {
            corner->flags &= ~CORNER_OFF_ROAD;
            masks[3] = 0;
            if (refs[i][3] != NULL) {
                *refs[i][3] &= ~4;
            }
        }
    }
    if (hit && masks[0]) {
        for (i = 0; i < 4; i++) {
            if (BIT_TEST_MSB(masks[0], i) && mathutil_vec_dot_prod(&center_push, &vecs[i][0]) < 0.0f) {
                vecs[i][0].x = 0.0f;
                vecs[i][0].y = 0.0f;
                vecs[i][0].z = 0.0f;
                masks[0] &= ~(0x80000000 >> i);
                if (refs[i][0] != NULL) {
                    *refs[i][0] &= 0x0FFFFFFB;
                }
            }
        }
    }
    wall_sides = 0;
    for (i = 0; i < 4; i++) {
        if (BIT_TEST_MSB(masks[0], i)) {
            wall_sides |= *refs[i][0];
        }
    }
    wall_sides &= SIDE_HIT_WALLS;
    if (wall_sides == SIDE_HIT_WALLS) {
        wall_sides = 0;
    }
    for (i = 0; i < 4; i++) {
        body->track_queries[i]->prev->wall_side_flags = wall_sides;
    }
    for (i = 0; i < 4; i++) {
        psvec_add(&vecs[i][0], &vecs[i][2], &body->body_points[i].push);
    }
    vec_set_xyz(&body->push_max, 0.0f, 0.0f, 0.0f);
    vec_set_xyz(&body->push_min, 0.0f, 0.0f, 0.0f);
    if (hit || masks[0] || masks[1] || masks[2]) {
        mathutil_mtxA_push();
        mathutil_mtxA_rigid_invert();
        /* retail steps the vecs column (i) after mp, apart from the lo/hi row (j) */
        for (j = 0, i = 0; j < 3; j++, row_mask++, i++) {
            lo[j].x = 0.0f;
            hi[j].x = 0.0f;
            lo[j].y = 0.0f;
            hi[j].y = 0.0f;
            lo[j].z = 0.0f;
            hi[j].z = 0.0f;
            if (j == 0 && hit) {
                car_phys_add_bounds(&center_push, &lo[j], &hi[j]);
            }
            for (k = 0; k < 4; k++) {
                if (BIT_TEST_MSB(*row_mask, k)) {
                    car_phys_add_bounds(&vecs[k][i], &lo[j], &hi[j]);
                }
            }
        }
        mathutil_mtxA_pop();
        psvec_add(&hi[0], &hi[1], &body->push_max);
        psvec_add(&hi[2], &body->push_max, &body->push_max);
        psvec_add(&lo[0], &lo[1], &body->push_min);
        psvec_add(&lo[2], &body->push_min, &body->push_min);
        mathutil_mtxA_tf_vec(&body->push_min, &body->push_min);
        mathutil_mtxA_tf_vec(&body->push_max, &body->push_max);
    }
    psvec_add(&body->push_max, &body->push_min, &body->course_push);
    if (hit) {
        psvec_sub(&swept_center, &body->course_push, &game_scene_work->scratchVec);
        scene = game_scene_work;
        body_point = body->body_points;
        for (i = 0; i < 4; i++, body_point++) {
            dist = mathutil_vec_distance_sq(&scene->scratchVec, &body_point->world_pos);
            if (i == 0 || best > dist) {
                nearest = i;
                best = dist;
            }
        }
        nearest_point = &body->body_points[nearest];
        if (nearest_point->push.x == 0.0f && nearest_point->push.y == 0.0f && nearest_point->push.z == 0.0f) {
            nearest_point->push = center_push;
        }
    }
    if (masks[3]) {
        body->surface_flags |= SURFACE_LAVA;
        body->flags2 |= BODY2_TOUCHED_LAVA;
    }
    pushed = hit || (masks[0] && (hi[0].x != 0.0f || hi[0].y != 0.0f || hi[0].z != 0.0f || lo[0].x != 0.0f ||
                              lo[0].y != 0.0f || lo[0].z != 0.0f));
    if (!pushed) {
        return 0;
    }
    pushed = masks[1] && (hi[1].x != 0.0f || hi[1].y != 0.0f || hi[1].z != 0.0f || lo[1].x != 0.0f ||
                      lo[1].y != 0.0f || lo[1].z != 0.0f);
    if (!pushed) {
        return 1;
    }
    psvec_add(&hi[0], &lo[0], &sum0);
    psvec_add(&hi[1], &lo[1], &sum1);
    len1 = vec3_len_sq(&sum1);
    len0 = vec3_len_sq(&sum0);
    if (len1 < len0 || (hit && len1 < vec3_len_sq(&center_push))) {
        return 1;
    }
    return 0;
}
#undef BIT
#undef MINMAX
/* fzgx:end car_phys_calc_course_push */

/* fzgx:begin car_phys_collide_course */

static inline f32 car_phys_split_momentum(f32 cos_normal, CarBody *obj,
                                  Vec3 *projected, Vec3 *remainder,
                                  f32 projection)
{
    f32 factor = 2.0 * PPC_FABS(0.5f + cos_normal);
    psvec_scale(&obj->ground_normal, projection, projected);
    psvec_sub(&obj->momentum, projected, remainder);
    return factor;
}

static void car_phys_absorb_landing(CarBody *obj)
{
    Vec3 up;
    Vec3 projected;
    Vec3 remainder;
    f32 cos_normal;
    f32 dot;
    f32 k;

    if (!(vec3_len(&obj->momentum) / obj->mass < 0.046296296296296294)) {
        f32 len;
        mathutil_mtxA_tf_vec_xyz(&up, 0.0f, 1.0f, 0.0f);
        k = mathutil_vec_cos_between_unchecked(&up, &obj->ground_normal);
        cos_normal = mathutil_vec_cos_between_unchecked(&obj->momentum, &obj->ground_normal);
        len = vec3_len(&obj->momentum);
        if (k < 0.0f) {
            k = 0.0f;
        }
        obj->engine_speed *= k;
        dot = len * cos_normal;
        len = car_phys_split_momentum(cos_normal, obj, &projected, &remainder, dot);
        if (len < 0.9f) {
            mathutil_vec_set_len(0.9f * ((1.0f - (1.11f * len)) * k), &remainder, &remainder);
        }
        psvec_scale(&projected, k, &projected);
        psvec_sub(&obj->momentum, &projected, &obj->momentum);
        psvec_add(&obj->momentum, &remainder, &obj->momentum);
    }
}

void car_phys_collide_course(CarBody *obj)
{
    Vec3 impulse;
    Vec3 converted;
    Vec3 part;
    f32 dot;
    f32 k;
    f32 speed;
    f32 collisionLength;
    f32 damage;
    s32 hit;
    s32 active;
    s32 i;

    hit = car_phys_calc_course_push(obj);
    collisionLength = vec3_len(&obj->course_push);
    speed = vec3_len(&obj->momentum) / obj->mass;
    if (collisionLength > 0.0023148148148148147) {
        if (hit != 0) {
            obj->flags |= BODY_HIT_WALL;
            if (obj->wall_hit_frames < 180) {
                obj->wall_hit_frames++;
            }
        } else {
            obj->flags |= BODY_PUSHED;
        }
        if ((obj->flags & BODY_LANDED) && obj->speed > 0.1) {
            if (collisionLength > 2.0) {
                RumbleSetUnlessRetired(obj->port, (void *)RUMBLE_ON, (void *)9);
            } else if (collisionLength > 0.5) {
                RumbleSetUnlessRetired(obj->port, (void *)RUMBLE_HALF, (void *)9);
            } else {
                RumbleSetUnlessRetired(obj->port, (void *)RUMBLE_HALF_BRAKE, (void *)9);
            }
        }
    }
    active = 0;
    if (collisionLength > 0.004629629629629629 && speed > 0.004629629629629629) {
        active = 1;
    }
    if (obj->run_frames > 60) {
        active = active && (obj->flags & BODY_HIT_WALL);
    }
    if (active) {
        obj->unread_push = obj->course_push;
        dot = mathutil_vec_cos_between_unchecked(&obj->course_push, &obj->momentum);
        if (dot > 0.0f) {
            dot = 0.0f;
        }
        if (speed > 0.023148148148148147) {
            f32 normalDot = mathutil_vec_cos_between_unchecked(&obj->course_push, &obj->ground_normal);
            damage = 0.0f;
            if ((f32)PPC_FABS(normalDot) < 0.7f) {
                normalDot = dot;
                normalDot *= dot;
                normalDot = (0.15f + normalDot) / 1.5f;
                normalDot *= vec3_len(&obj->momentum);
                damage = normalDot;
                if (obj->flags & BODY_CPU) {
                    damage /= 2000.0f;
                } else {
                    damage /= 500.0f;
                    if (obj->wall_hit_timer) {
                        damage *= 0.15f;
                    }
                }
            }
            if (dot < -0.5f) {
                obj->flags &= ~(BODY_BOOSTING | BODY_BOOST_PRESSED | BODY_PLATE_BOOST | BODY_ON_BOOST_PLATE);
                obj->boost_timer = 0;
                obj->boost_drain_timer = 0;
            }
            if (obj->speed > 0.1f) {
                if (damage > 0.4) {
                    RumbleSetUnlessRetired(obj->port, (void *)RUMBLE_ON, (void *)9);
                } else if (damage > 0.2) {
                    RumbleSetUnlessRetired(obj->port, (void *)RUMBLE_HALF, (void *)9);
                } else {
                    RumbleSetUnlessRetired(obj->port, (void *)RUMBLE_HALF_BRAKE, (void *)9);
                }
            }
            if ((obj->flags & BODY_HIT_WALL) && obj->restart_timer == 0 && obj->no_damage_timer == 0) {
                f32 amount;
                f32 limit;
                amount = damage * obj->damage_scale;
                if (!(obj->flags & BODY_CPU) && amount > 20.0f) {
                    amount = 20.0f;
                }
                limit = 1.01f * obj->max_energy;
                if (amount > limit) {
                    amount = limit;
                }
                obj->damage = amount;
                if ((obj->energy -= obj->damage) < 0.0f) {
                    if (!(obj->flags & (BODY_ENERGY_OUT | BODY_FINISHED))) {
                        obj->no_damage_timer = 60;
                    }
                    obj->flags |= BODY_ENERGY_OUT;
                    obj->energy = 0.0f;
                    obj->engine_speed = 0.0f;
                }
            }
        }
        mathutil_vec_set_len(dot * vec3_len(&obj->momentum), &obj->course_push, &impulse);
        if (dot < 0.0f) {
            if (obj->wall_hit_timer == 0) {
                f32 t = dot / 0.7f;
                f32 m = 0.2f + (0.6f * mathutil_sqrt(1.0f - (t * t)));
                obj->engine_speed *= m;
                obj->boost_thrust *= 0.3f + (0.4f * m);
            } else {
                f32 t = dot / 0.7f;
                f32 m = 0.64f + (0.35f * mathutil_sqrt(1.0f - (t * t)));
                obj->engine_speed *= m;
                obj->boost_thrust *= 0.3f + (0.6f * m);
            }
        }
        if (speed > 1.8518518518518519) {
            f32 factor;
            if (obj->flags & BODY_ENERGY_OUT) {
                factor = 3.4000000953674316 - (1.7000000476837158 * PPC_FABS(dot));
            } else if (obj->wall_hit_timer) {
                factor = 2.0 - PPC_FABS(dot);
            } else {
                factor = 3.0 - (1.5 * PPC_FABS(dot));
            }
            if (dot < -0.4f && speed > 3.240740740740741) {
                k = -factor;
                psvec_scale(&impulse, k, &impulse);
                psvec_add(&impulse, &obj->momentum, &obj->momentum);
            } else {
                k = -factor;
                psvec_scale(&impulse, k, &impulse);
                psvec_add(&impulse, &obj->momentum, &obj->momentum);
            }
            if (obj->wall_hit_timer == 0) {
                obj->corners[0].flags |= CORNER_SLIDING;
                obj->corners[1].flags |= CORNER_SLIDING;
                obj->corners[2].flags |= CORNER_SLIDING;
                obj->corners[3].flags |= CORNER_SLIDING;
            }
            obj->wall_hit_timer = 20;
        } else {
            k = -1.0f;
            psvec_scale(&impulse, k, &impulse);
            psvec_add(&impulse, &obj->momentum, &obj->momentum);
        }
        mathutil_mtxA_rigid_inv_tf_vec(&impulse, &converted);
        obj->tilt_impulse_x += converted.x;
        obj->tilt_impulse_z += converted.z;
        if (obj->flags & BODY_RUNNING) {
            for (i = 0; i < 4; i++) {
                part = obj->body_points[i].pos;
                part.z += 0.2f;
                car_phys_apply_torque(obj, &part, &obj->body_points[i].push);
            }
        }
        if (obj->run_frames > 60) {
            car_phys_align_to_ground(obj);
        }
    } else if (obj->flags & BODY_LANDED) {
        car_phys_absorb_landing(obj);
    }
    psvec_add(&obj->pos, &obj->course_push, &obj->pos);
}
/* fzgx:end car_phys_collide_course */

/* fzgx:begin car_phys_calc_drive_force */


f32 car_phys_calc_drive_force(CarBody *car, f32 forward, f32 side, f32 slip) {
    u32 flags = car->flags, status_word;
    s32 boost_pressed;
    f32 accel, boost_ratio, lockout_frames, target_speed, drive_term, two, response, speed_loss, brake_drop,
        coast_scale, speed_ratio;
    f32 start_charge, charge_left, boost_thrust, prev_boost_thrust;
    s32 boost_frames;
    if ((flags & BODY_ENERGY_OUT) && car->wreck_timer < 120) {
        status_word = car->brake_frames;
        if (status_word > 60) {
            car->accel = 0.0f;
            car->brake = 0.0001f;
        } else
            car->brake_frames = status_word + 1;
        return 0.0f;
    }
    accel = car->accel;
    if (car->flags2 & BODY2_WHEEL_INPUT) {
        if (accel < 0.0f || car->brake_frames >= 30)
            accel = 0.0f;
    } else {
        if (accel < 0.0f || car->brake > 0.0f)
            accel = 0.0f;
    }
    if (!(flags & BODY_RUNNING) && accel < 0.3f)
        accel = 0.0f;
    if (accel > FLT_EPSILON) {
        if (!(flags & BODY_RUNNING)) {
            car->flags |= BODY_RUNNING;
            car->run_frames = 1;
        }
        if (car->flags & BODY_START_HOLD)
            car->start_charge = car->start_charge + accel;
        else if (car->start_charge > 0.0f) {
            car->engine_speed = 1.0f;
            car->flags |= BODY_ENGINE_KICK | BODY_LAUNCHED;
            car->start_charge = 0.0f;
        }
    } else {
        start_charge = car->start_charge;
        if (start_charge > 0.0f) {
            charge_left = start_charge - 2.0f;
            car->start_charge = charge_left;
            if (charge_left < 0.0f)
                car->start_charge = 0.0f;
            if (!(car->flags & BODY_START_HOLD))
                car->engine_speed = 0.0f;
        } else if (flags & BODY_START_HOLD)
            car->engine_speed = 0.0f;
    }
    status_word = car->flags;
    if (status_word & BODY_START_HOLD) {
        car->engine_speed = 0.014f * car->start_charge;
        car->thrust_cut_frames = 0;
        car->thrust_cut_timer = 0;
        return -forward;
    }
    forward = forward / car->mass;
    if ((s8)(u8)car->port != -1) {
        boost_pressed = (status_word >> 6) & 1;
        if (car->boost_lock_timer) {
            car->flags = status_word & ~BODY_BOOST_PRESSED;
            car->boost_lock_timer--;
        }
        if (boost_pressed != 0) {
            if (car->boost_lock_timer)
                car->boost_lock_timer++;
            else
                car->boost_lock_timer = 6;
        }
    }
    status_word = car->flags;
    if (status_word & BODY_ON_BOOST_PLATE) {
        boost_ratio = 1.0f - (car->boost_thrust / (9.0f * car->boost_power));
        boost_frames = 0.5f * (60.0f * car->boost_duration);
        car_phys_reward_boost(car);
        if ((u8)boost_frames > car->boost_timer)
            car->boost_timer = boost_frames;
        car->flags &= ~BODY_BOOST_PRESSED;
        car->flags |= BODY_BOOSTING;
        if (boost_ratio < 0.2f)
            boost_ratio = 0.2f;
        car->boost_thrust = car->boost_thrust + ((2.0f * car->boost_power) * boost_ratio);
        RumbleSetUnlessRetired(car->port, (void *)RUMBLE_HALF, (void *)15);
        if (car->dash_plate_count < 100)
            car->dash_plate_count++;
    } else if (car->boost_timer) {
        car->flags = status_word & ~BODY_BOOST_PRESSED;
        car->flags |= BODY_BOOSTING;
    } else if ((status_word & BODY_BOOST_PRESSED) && car->energy > 1.0f && accel > 0.0f) {
        boost_ratio = 1.0f - (car->boost_thrust / (9.0f * car->boost_power));
        car_phys_reward_boost(car);
        boost_frames = 60.0f * car->boost_duration;
        car->boost_timer = boost_frames;
        car->boost_drain_timer = boost_frames;
        car->flags |= BODY_BOOSTING;
        car->flags &= ~BODY_PLATE_BOOST;
        if (boost_ratio < 0.2f)
            boost_ratio = 0.2f;
        if (car->boost_count < 100)
            car->boost_count++;
        car->boost_thrust = car->boost_thrust + (car->boost_power * boost_ratio);
        RumbleSetUnlessRetired(car->port, (void *)RUMBLE_ON_BRAKE, (void *)15);
    } else {
        car->flags &= ~(BODY_BOOSTING | BODY_BOOST_PRESSED | BODY_PLATE_BOOST);
        car->boost_thrust = car->boost_thrust - ((4.0f + (0.5f * car->boost_thrust)) / 60.0f);
    }
    if (car->flags & BODY_SPIN_ATTACK) {
        boost_thrust = car->boost_thrust;
        car->boost_thrust = boost_thrust - ((3.0f + (0.5f * boost_thrust)) / 60.0f);
        accel *= 0.8f;
    } else {
        prev_boost_thrust = car->boost_thrust;
        car->boost_thrust = prev_boost_thrust - ((2.0f + (0.5f * prev_boost_thrust)) / 60.0f);
    }
    if (car->boost_thrust < 0.0f)
        car->boost_thrust = 0.0f;
    accel *= 40.0f * car->accel_power;
    if (car->flags & BODY_BOOSTING) {
        if (car->boost_drain_timer) {
            car->energy = car->energy - (0.16666667f * car->boost_drain_scale);
            car->boost_drain_timer--;
        }
        if (--car->boost_timer == 0 && car->speed > 1200.0f) {
            lockout_frames = (car->speed - 1200.0f) / 60.0f;
            if (lockout_frames > 10.0f)
                lockout_frames = 10.0f;
            if (lockout_frames > car->boost_lock_timer)
                car->boost_lock_timer = lockout_frames;
        }
        if (car->energy < 0.01f) {
            car->energy = 0.01f;
            car->boost_drain_timer = 0;
            if (car->flags & BODY_PLATE_BOOST) {
                boost_frames = 0.5f * (60.0f * car->boost_duration);
                if (car->boost_timer > (u8)boost_frames)
                    car->boost_timer = boost_frames;
            } else
                car->boost_timer = 0;
        }
    }
    {
        f32 top_speed_term, mass, zero, response_divisor;
        target_speed = accel / 348.0f;
        drive_term = car->top_speed_factor;
        top_speed_term = 40.0f * drive_term;
        target_speed += car->engine_speed;
        two = 2.0f;
        response_divisor = (36.0f + top_speed_term) + (car->boost_thrust * two);
        mass = car->mass;
        zero = 0.0f;
        side = (side * car->accel_power) / mass;
        drive_term = target_speed - forward;
        response = target_speed / response_divisor;
        if (response < zero)
            response = zero;
        response *= 4.0f * (car->accel_power * (0.6f + car->accel_power));
        status_word = car->flags;
        if (status_word & (BODY_ON_BOOST_PLATE | BODY_BOOST_PRESSED))
            response = 0.0f;
        else if (status_word & BODY_BOOSTING) {
            if (mass > 1000.0f)
                response *= 0.5f;
            else
                response *= 0.3f;
        }
    }
    if (drive_term > 0.0f && (forward < 0.0f || ((car->surface_flags / SURFACE_DIRT) & 1)))
        response *= 5.0f;
    speed_loss = (1.0f - slip) * ((drive_term * response) + (side * car->side_speed_drag));
    if (car->accel < 1.0f)
        speed_loss = speed_loss * (0.05f + (0.95f * car->accel));
    car->engine_speed = target_speed - speed_loss;
    if (car->brake > 0.05f) {
        if (car->brake_frames < 30)
            car->brake_frames++;
    } else
        car->brake_frames = 0;
    if (car->flags2 & BODY2_WHEEL_INPUT) {
        if (car->brake_frames >= 15)
            brake_drop = car->brake * (0.5f * response);
        else
            brake_drop = 0.0f;
    } else
        brake_drop = car->brake * (0.5f * response);
    if (brake_drop > 0.12f)
        brake_drop = 0.12f;
    if (brake_drop > car->engine_speed)
        car->engine_speed = 0.0f;
    else
        car->engine_speed = car->engine_speed - brake_drop;
    if (car->engine_speed > car->engine_speed_loss)
        car->engine_speed -= car->engine_speed_loss;
    else
        car->engine_speed = 0.0f;
    if (!(brake_drop > 0.0f)) {
        coast_scale = 1.0f;
        if (!(car->flags & BODY_ACCEL_TAPPED))
            coast_scale = 0.3f;
        if (forward < 0.0f)
            drive_term = drive_term * (0.5f * coast_scale);
        else if (drive_term < 0.0f)
            drive_term = drive_term * (0.5f * coast_scale);
    }
    if (car->thrust_cut_frames) {
        f32 ratio = car->thrust_cut_timer / (3.0f * car->thrust_cut_frames);
        car->engine_speed = car->engine_speed * (1.0f - (0.6f * (ratio * ratio)));
        if (car->thrust_cut_timer > car->thrust_cut_frames || car->engine_speed <= 0.0f) {
            car->thrust_cut_timer = 0;
            car->thrust_cut_frames = 0;
        } else
            car->thrust_cut_timer++;
    }
    status_word = car->flags;
    if (status_word & BODY_ENERGY_OUT) {
        speed_ratio = car->speed / 100.0f;
        if (speed_ratio > 1.0f)
            speed_ratio = 1.0f;
        drive_term = drive_term * (0.2f - (0.15f * speed_ratio));
    }
    if (status_word & (BODY_PLATE_BOOST | BODY_BOOSTING)) {
        if (car->mass > 1000.0f)
            drive_term = 1600.0f * drive_term;
        else
            drive_term = 1200.0f * drive_term;
    } else
        drive_term = 1000.0f * drive_term;
    return drive_term;
}
/* fzgx:end car_phys_calc_drive_force */

/* fzgx:begin car_phys_apply_corner_grip */
f32 car_phys_apply_corner_grip(CarBody *car, CarCorner *corner, f32 yaw_momentum) {
    f64 move_len;
    s32 sliding;
    f32 steer_turn, deg_to_angle, turn_deg;
    s16 turn_angle;
    Vec3 *move_ptr;
    f32 speed_ratio;
    s32 full_grip;
    f32 grip_limit, base_grip, side_move;
    u32 flags;
    s32 may_slide;
    f32 wreck_ratio, wreck_scale, grip_coef;
    u32 corner_flags;
    f32 speed_min, full_ratio, drift_blend, speed_clamped, speed_max, recover_ratio;
    f64 base_ratio;
    u32 surface;
    f32 side_force_mag;
    Vec3 *force_ptr;
    f32 prev_yaw_momentum;
    Vec3 move;
    Vec3 world_force;
    Vec3 side_force;
    Vec3 force;
    f64 speed_kmh;
    sliding = corner->flags & CORNER_SLIDING;
    psvec_sub(&corner->prev_pos, &corner->contact, &move);
    mathutil_mtxA_push();
    steer_turn = car->steer * car->steer_yaw_scale;
    deg_to_angle = ANGLE_PER_DEGREE;
    turn_deg = -(steer_turn + (car->slide * car->slide_yaw_scale));
    turn_angle = deg_to_angle * (turn_deg < -45.0f ? -45.0f : (turn_deg > 45.0f ? 45.0f : turn_deg));
    mathutil_mtxA_rotate_y((s16)(turn_angle / 2));
    move_ptr = &move;
    mathutil_mtxA_rigid_inv_tf_vec(move_ptr, move_ptr);
    move_len = vec3_len(&move);
    speed_kmh = 216.0 * move_len;
    side_force.y = 0.0f;
    side_force.x = 1.0f;
    side_force.z = 0.0f;
    speed_ratio = speed_kmh / 1000.0;
    side_move = move.x;
    full_grip = 0;
    if (sliding == 0 && (corner->flags & CORNER_DRIFT_INPUT) != 0) full_grip = 1;
    if (full_grip != 0 || car->grip_timer != 0) {
        grip_limit = 20.0f;
    } else {
        base_grip = car->grip_limit;
        grip_limit = base_grip;
        if ((car->flags2 & BODY2_WHEEL_INPUT) != 0) {
            if (sliding != 0 && car->brake_frames < 30) {
                grip_limit = car->drift_grip_limit;
                if (grip_limit > base_grip) grip_limit = base_grip;
            }
        } else {
            if (sliding != 0 && car->brake_frames == 0)
                grip_limit = car->drift_grip_limit;
        }
    }
    if (PPC_FABS(side_move) < car->drift_grip_limit) corner->flags &= ~CORNER_DRIFT_INPUT;
    may_slide = 1;
    if (sliding == 0 && !(PPC_FABS(car->steer) > 0.7f)) may_slide = 0;
    if (PPC_FABS(side_move) > grip_limit && may_slide != 0) {
        corner->flags |= CORNER_SLIDING;
        if (side_move < 0.0f) grip_limit = -grip_limit;
        side_move = grip_limit;
    } else {
        if (PPC_FABS(side_move) < FLT_EPSILON) side_move = 0.0f;
        corner->flags &= ~CORNER_SLIDING;
    }
    flags = car->flags;
    if ((flags & (BODY_SIDE_ATTACK | BODY_HIT_WALL | BODY_PUSHED | BODY_HIT_CAR)) != 0) side_move = 0.0f;
    if ((flags & BODY_RETIRED) != 0) {
        side_move *= 0.2f;
    } else if ((flags & BODY_ENERGY_OUT) != 0) {
        wreck_ratio = 0.01f * (car->wreck_timer - 4.0f);
        wreck_scale = CLAMP_LOW_FIRST(wreck_ratio, 0.0f, 0.05f);
        side_move *= wreck_scale;
    }
    if (0.0f != side_move) {
        grip_coef = car->grip_factor;
        side_force_mag = side_move * car->mass;
        if (grip_coef < 0.1f && car->grip_timer == 0) {
            corner_flags = corner->flags;
            if ((corner_flags & CORNER_LIFTED) == 0 && (flags & BODY_BOOST_PRESSED) == 0) {
                speed_min = 0.2f;
                full_ratio = 1.0f;
                recover_ratio = full_ratio - car->wall_hit_timer / 20.0f;
                speed_clamped = speed_ratio;
                if (speed_ratio < speed_min) speed_clamped = speed_min;
                else {
                    speed_max = 0.8f;
                    if (speed_ratio > speed_max) speed_clamped = speed_max;
                }
                drift_blend = ((speed_clamped - 0.2f) / 0.6f) * (grip_coef - 0.1f);
                if ((corner_flags & CORNER_SLIDING) != 0) drift_blend = 0.0f;
                else {
                    base_ratio = 0.3f;
                    drift_blend *= base_ratio + (f64)0.7f * PPC_FABS(car->steer);
                }
                side_force_mag *= 0.1f + (drift_blend * recover_ratio);
            } else side_force_mag *= 0.1f;
        } else side_force_mag *= grip_coef;
        surface = car->surface_flags;
        if (surface >> 31) side_force_mag *= 0.003f;
        else if ((surface >> 29) & 1) side_force_mag *= 2.0f;
        psvec_scale(&side_force, side_force_mag, &side_force);
        mathutil_mtxA_tf_vec(&side_force, &world_force);
        psvec_add(&world_force, &corner->force, &corner->force);
        if ((corner->flags & CORNER_SLIDING) != 0) side_force_mag *= 0.6f;
        car->lateral_force += side_force_mag;
    }
    mathutil_mtxA_pop();
    force = corner->force;
    psvec_add(&force, &car->momentum, &car->momentum);
    if (car->wall_hit_timer < 6)
        car_phys_apply_torque(car, &corner->pos, &corner->force);
    force_ptr = &force;
    mathutil_mtxA_rigid_inv_tf_vec(force_ptr, force_ptr);
    if (sliding != 0 && (car->flags & BODY_HIT_CAR) == 0) yaw_momentum *= car->drift_torque_scale;
    prev_yaw_momentum = car->angular_momentum.y;
    car->angular_momentum.y = prev_yaw_momentum - (0.125f * yaw_momentum);
    return prev_yaw_momentum;
}
/* fzgx:end car_phys_apply_corner_grip */

/* fzgx:begin car_phys_move_ground_point */
void car_phys_move_ground_point(CarBody *obj)
{
    Vec3 delta;
    if (!(obj->flags & BODY_START_HOLD)) {
        psvec_sub(&obj->pos, &obj->prev_pos, &delta);
        psvec_add(&obj->ground_point, &delta, &obj->ground_point);
    }
}
/* fzgx:end car_phys_move_ground_point */

/* fzgx:begin car_phys_probe_ground */
s32 car_phys_probe_ground(CarBody *car)
{
    TrackQuery ctx;
    Vec3 probe_end;
    Vec3 out;
    Vec3 cur;
    f32 dist;
    ColiState *mgr;
    u32 mode;
    CarBody *obj = car;
    s32 ret;
    s32 a;
    s32 b;

    mode = COLI_START_ON_ROAD_SIDE | COLI_SECT_OF_START | COLI_SECT_GIVEN | COLI_WALLS | COLI_ROAD;
    a = car_get_nearest_sect(obj->index);
    b = car_get_followed_sect(obj->index);
    if (a < 0 || a == b) {
        mode |= COLI_ROAD_MARKS;
    }
    obj->ground_surface_flags = 0;
    mgr = coli_get_state();
    mathutil_mtxA_tf_point_xyz(&probe_end, 0.0f, -2000.0f, 0.0f);
    psvec_set(&cur, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    obj->ground_point = probe_end;

    if (stage_get_course_id() == COURSE_SONIC_OVAL || stage_get_course_id() == COURSE_STORY_1) {
        TrackQuery *g = obj->track_queries[0];
        TrackQuery *h;
        TrackQuery *j;
        TrackQuery *k;
        ctx.cur = &ctx.results[0];
        ctx.prev = &ctx.results[1];
        ctx.prev->count = 1;
        ctx.prev->segments[0] = g->prev->segments[0];
        ctx.prev->masks[0] = g->prev->masks[0];
        ctx.prev->ids[0] = g->prev->ids[0];
        ctx.cur->count = 0;
        ctx.cur->masks[0] = g->cur->masks[0];
        h = obj->track_queries[1];
        ctx.prev->masks[0] &= h->prev->masks[0];
        ctx.cur->masks[0] &= h->cur->masks[0];
        j = obj->track_queries[2];
        ctx.prev->masks[0] &= j->prev->masks[0];
        ctx.cur->masks[0] &= j->cur->masks[0];
        k = obj->track_queries[3];
        ctx.prev->masks[0] &= k->prev->masks[0];
        ctx.cur->masks[0] &= k->cur->masks[0];
        coli_get_state()->ctx = &ctx;
    }

    if (car_phys_sweep_course(obj, &obj->ground_point, &cur, &out, mode, &dist)) {
        dist = 20.0f + (dist - 2000.0f);
        if (dist <= 0.0f && !(obj->flags & BODY_OUT_OF_COURSE)
            && (mgr->hits[3].flags & (ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER)) != 0 && (mode & COLI_ROAD_MARKS) != 0) {
            if (!(mgr->hits[3].flags & ROAD_OPEN_CYLINDER) || stage_get_course_id() != COURSE_CYLINDER_KNOT) {
                dist = FLT_EPSILON;
            }
        }
        obj->ground_surface_flags = mgr->surface_flags;
    } else {
        dist = 0.0f;
    }

    if (dist <= 0.0f) {
        ret = 0;
        vec_set_xyz(&obj->ground_normal, 0.0f, 1.0f, 0.0f);
        obj->ground_point = cur;
        obj->ground_proximity = 0.0f;
        obj->ground_search = 0;
        obj->ground_flags = 0;
    } else {
        ret = 1;
        obj->ground_normal = out;
        obj->ground_proximity = dist;
        obj->ground_sect = mgr->hits[3].sect;
        obj->ground_ratio = mgr->hits[3].ratio;
        obj->ground_search = mgr->probes[mgr->hits[3].branch].m_search;
        obj->ground_flags = mgr->hits[3].flags;
    }
    return ret;
}
/* fzgx:end car_phys_probe_ground */

/* fzgx:begin car_phys_hit_mine */

void car_phys_hit_mine(CarBody *body) {
    Vec3 pos;
    Vec3 proj;
    Vec3 delta;
    Vec3 plane_point;
    Vec3 move;
    Vec3 to_mine;
    f32 len;
    f32 t;
    f32 sign;
    f32 dist;
    f32 half_chord;
    f32 damage;
    f32 ratio;
    f32 scale;

    pos = body->pos;
    mathutil_mtxA_push();
    if ((coli_touch_surfaces(&pos, &body->prev_pos, COLI_MINES, car_get_sect(body->index))) != 0) {
        psvec_sub(&body->pos, &body->prev_pos, &move);
        psvec_sub(&pos, &body->prev_pos, &to_mine);
        len = vec3_len(&move);
        t = mathutil_vec_dot_prod(&move, &to_mine) / (len * len);
        psvec_scale(&move, t, &proj);
        psvec_add(&proj, &body->prev_pos, &proj);
        if (body->speed > 600.0f) {
            sign = 1.0f;
        } else {
            sign = -1.0f;
        }
        psvec_sub(&proj, &pos, &to_mine);
        dist = vec3_len(&to_mine);
        psvec_scale(&body->ground_normal, (dist * mathutil_vec_cos_between_unchecked(&body->ground_normal, &to_mine)), &plane_point);
        psvec_add(&plane_point, &pos, &plane_point);
        psvec_sub(&proj, &plane_point, &to_mine);
        scale = vec3_len(&to_mine);
        dist = scale / 4.0f;
        half_chord = sign * mathutil_sqrt(1.0f - dist * dist);
        dist = half_chord * half_chord;
        scale = mathutil_sqrt(1.0f - dist);
        if (scale > (FLT_EPSILON)) {
            mathutil_vec_set_len(scale, &to_mine, &to_mine);
        } else {
            to_mine.x = 0.0f;
            to_mine.y = 0.0f;
            to_mine.z = 0.0f;
        }
        if (half_chord > (FLT_EPSILON)) {
            mathutil_vec_set_len(half_chord, &move, &move);
        } else {
            move.x = 0.0f;
            move.y = 0.0f;
            move.z = 0.0f;
        }
        psvec_add(&to_mine, &move, &move);
        mathutil_vec_set_len(4.0f, &move, &move);
        psvec_add(&move, &plane_point, &body->pos);
        psvec_sub(&body->pos, &pos, &delta);
        mathutil_mtxA_from_mtx(body->body_mtx);
        mathutil_mtxA_rigid_inv_tf_vec(&delta, &delta);
        ratio = vec3_len(&delta) / 20.0f;
        sound_play_car_hit_se(body->index, CLAMP_LOW_FIRST(ratio, 0.01f, 0.6f));
        mathutil_vec_set_len(5.555555555555555 * body->mass, &delta, &delta);
        body->tilt_impulse_x = body->tilt_impulse_x + 6.0f * delta.x;
        body->tilt_impulse_z = body->tilt_impulse_z + 2.0f * delta.z;
        mathutil_mtxA_tf_vec(&delta, &delta);
        psvec_add(&delta, &body->momentum, &body->momentum);
        damage = 20.0f;
        body->surface_flags |= SURFACE_MINE;
        if (body->restart_timer == 0 && body->no_damage_timer == 0) {
            damage *= body->damage_scale;
            if (!(body->flags & BODY_CPU) && damage > 20.0f) {
                damage = 20.0f;
            }
            scale = 1.01f * body->max_energy;
            if (damage > scale) {
                damage = scale;
            }
            body->damage = damage;
            scale = body->energy - body->damage;
            body->energy = scale;
            if (scale < 0.0f) {
                if (!(body->flags & (BODY_ENERGY_OUT | BODY_FINISHED))) {
                    body->no_damage_timer = 60;
                }
                body->flags |= BODY_ENERGY_OUT;
                body->energy = 0.0f;
                body->engine_speed = 0.0f;
            }
        }
        effect_car_spawn_mine_hit(body->index, &proj, &delta, ratio / 10.0f);
    }
    mathutil_mtxA_pop();
}
/* fzgx:end car_phys_hit_mine */

/* fzgx:begin car_phys_check_surfaces */
void car_phys_check_surfaces(CarBody *self) {
    int result;
    int mask;

    mathutil_mtxA_push();

    mask = COLI_BOOST_PLATES | COLI_LAVA;
    if ((self->flags2 & BODY2_JUMPED) == 0) {
        mask |= COLI_JUMP_PLATES;
    }
    if ((self->ground_surface_flags & ROAD_MARK_PIT) == 0) {
        mask |= COLI_PITS;
    }
    if ((self->ground_surface_flags & ROAD_MARK_ICE) == 0) {
        mask |= COLI_ICE;
    }
    if ((self->ground_surface_flags & ROAD_MARK_DIRT) == 0) {
        mask |= COLI_DIRT;
    }
    if ((self->ground_surface_flags & ROAD_MARK_LAVA) == 0) {
        mask |= COLI_LAVA;
    }

    if ((self->flags & BODY_AIRBORNE) != 0) {
        result = 0;
    } else {
        result = (coli_touch_surfaces(&self->pos, &self->prev_pos,
            mask, car_get_sect(self->index)));
    }

    if ((result & COLI_BOOST_PLATES) != 0) {
        self->flags |= BODY_PLATE_BOOST | BODY_ON_BOOST_PLATE;
        self->surface_flags |= SURFACE_BOOST_PLATE;
    }
    if ((self->ground_surface_flags & ROAD_MARK_PIT) != 0 ||
        (result & COLI_PITS) != 0) {
        if ((self->flags & BODY_ENERGY_OUT) == 0) {
            self->flags2 |= BODY2_USED_PIT;
            self->surface_flags |= SURFACE_PIT;
        }
    }
    if ((self->flags & BODY_BOOSTING) == 0) {
        if ((self->ground_surface_flags & ROAD_MARK_DIRT) != 0 ||
            (result & COLI_DIRT) != 0) {
            self->surface_flags |= SURFACE_DIRT;
        }
    }
    if ((self->ground_surface_flags & ROAD_MARK_ICE) != 0 ||
        (result & COLI_ICE) != 0) {
        self->surface_flags |= SURFACE_ICE;
    }
    if ((result & COLI_JUMP_PLATES) != 0) {
        self->surface_flags |= SURFACE_JUMP_PLATE;
    }
    if ((self->ground_surface_flags & ROAD_MARK_LAVA) != 0 ||
        (result & COLI_LAVA) != 0) {
        self->surface_flags |= SURFACE_LAVA;
    }

    mathutil_mtxA_pop();
}
/* fzgx:end car_phys_check_surfaces */

/* fzgx:begin car_phys_update_attacks */
void car_phys_update_attacks(CarBody *self) {
    if (self->speed < 300.0f) {
        if (!self->spin_angle) {
            self->flags &= ~BODY_SPIN_ATTACK;
        }
        self->flags &= ~BODY_SIDE_ATTACK;
    }

    if (self->side_attack_timer != 0) {
        self->flags &= ~BODY_SPIN_ATTACK;
    }

    if ((self->flags & BODY_SPIN_ATTACK) != 0) {
        if (self->spin_angle == 0) {
            self->spin_angle = 0x40000;
            self->spin_speed = 0x1000;
            if (self->steer > 0.0f) {
                self->spin_dir = 0;
            } else {
                self->spin_dir = 1;
            }
        } else {
            if (self->spin_angle > self->spin_speed) {
                self->spin_angle -= self->spin_speed;
                if (self->spin_angle < 0x20000) {
                    self->spin_speed -= 0x41;
                    if (self->spin_speed < 0x50) {
                        self->spin_speed = 0x50;
                    }
                }
            } else {
                self->spin_angle = 0;
                self->spin_speed = 0;
                self->flags &= ~BODY_SPIN_ATTACK;
            }
        }
        self->flags &= ~BODY_SIDE_ATTACK;
    } else {
        self->spin_angle = 0;
    }

    if (self->flags & BODY_SIDE_ATTACK) {
        u8 counter;

        counter = self->side_attack_timer;
        if (counter == 0) {
            self->side_attack_timer = 6;
        } else if (counter == 1) {
            self->flags &= ~BODY_SIDE_ATTACK;
        } else {
            self->side_attack_timer = counter - 1;
        }

        if ((self->flags & (BODY_HIT_WALL | BODY_HIT_CAR)) != 0 ||
            self->accel < 0.5f) {
            self->flags &= ~BODY_SIDE_ATTACK;
            self->side_attack_timer = 1;
        }
    } else {
        self->side_attack_timer = 0;
    }

    if (self->countdown_timer != 0) {
        self->countdown_timer -= 1;
    }

    if ((self->flags & (BODY_SPIN_ATTACK | BODY_SIDE_ATTACK)) != 0) {
        return;
    }
    self->attack_destroy_count = 0;
}

/* fzgx:end car_phys_update_attacks */

/* fzgx:begin car_phys_begin_frame */
void car_phys_begin_frame(CarBody *body, u32 *out, Vec3 *normal) {
    s32 i;
    s32 pending;
    u8 *base;
    CarCorner *part;
    u8 *base2;
    u8 *point_base;
    s32 all_airborne;
    s32 j;
    f32 len;
    f32 ang;
    f32 steer_yaw;
    f32 slide_yaw;
    u16 limit;
    u32 flags;
    u8 tap_state;

    if (body->flags & BODY_START_HOLD) {
        body->steer = 0.0f;
        body->pitch = 0.0f;
        body->brake = 0.0f;
        body->slide = 0.0f;
        body->flags &= ~(BODY_SPIN_ATTACK | BODY_BOOST_PRESSED | BODY_SIDE_ATTACK);
    }
    pending = (body->surface_flags / SURFACE_BOOST_PLATE) & 1;
    body->flags &= ~(BODY_AIRBORNE | BODY_LONG_AIRBORNE | BODY_LANDED | BODY_LAP_DONE | BODY_ENGINE_KICK | BODY_LAUNCHED | BODY_ON_BOOST_PLATE | BODY_CRASHED);
    body->flags2 &= ~(BODY2_EXPLODES | BODY2_TOUCHED_LAVA);
    body->surface_flags = 0;
    if (!(body->flags & BODY_TIME_UP)) {
        car_phys_check_surfaces(body);
    }
    if (pending) {
        body->flags &= ~BODY_ON_BOOST_PLATE;
    }

    mathutil_mtxA_from_mtx(body->prev_body_mtx);
    mathutil_mtxA_set_translate(&body->prev_pos);
    mathutil_mtx_copy(body->body_mtx, body->prev_body_mtx);
    body->frame_start_pos = body->pos;
    body->prev_pos = body->frame_start_pos;

    base = (u8 *)body;
    for (i = 0; i < 4; i++) {
        part = (CarCorner *)(base + 0x244);
        car_phys_calc_corner_pos(body, part);
        if (part->flags & CORNER_SLIDING) {
            body->corners[0].flags |= CORNER_SLIDING;
            body->corners[1].flags |= CORNER_SLIDING;
            body->corners[2].flags |= CORNER_SLIDING;
            body->corners[3].flags |= CORNER_SLIDING;
        }
        base += 0x5c;
    }

    mathutil_mtxA_from_mtx(body->body_mtx);
    mathutil_mtxA_set_translate(&body->pos);

    if (body->flags & BODY_RUNNING) {
        *out = (car_phys_update_hover(body, normal));
    } else {
        *out = 0;
    }

    base2 = (u8 *)body;
    point_base = (u8 *)body;
    all_airborne = 1;
    for (j = 0; j < 4; j++) {
        if (!(((CarCorner *)(base2 + 0x244))->flags & CORNER_LIFTED)) {
            all_airborne = 0;
        }
        car_phys_set_sweep_start(body, (BodyPoint *)(point_base + 0x3B4));
        base2 += 0x5c;
        point_base += 0x30;
    }

    if (all_airborne) {
        body->flags |= BODY_AIRBORNE;
        body->air_frames += body->air_frames < 180;
        if (body->air_frames > 10) {
            body->flags |= BODY_LONG_AIRBORNE;
        }
    } else {
        if (body->air_frames != 0) {
            body->flags |= BODY_LANDED;
        }
        body->air_frames = 0;
        body->flags &= ~BODY_LONG_AIRBORNE;
        body->flags2 &= ~BODY2_JUMPED;
    }

    body->lateral_force = 0.0f;
    body->tilt_impulse_x *= 0.8f;
    body->tilt_impulse_z *= 0.9f;

    if (body->flags & BODY_RUNNING) {
        body->run_frames += body->run_frames != 255;
    }

    if ((body->flags & BODY_FINISHED) || ((body->surface_flags / SURFACE_PIT) & 1)) {
        body->energy += 1.1111112f;
        limit = body->max_energy;
        if (body->energy > limit) {
            body->energy = limit;
        }
    }

    len = vec3_len(&body->momentum);
    body->speed = 216.0 * (len / body->mass);

    flags = body->flags;
    if ((flags & BODY_RETIRED) && !(flags & BODY_AIRBORNE)) {
        if (body->speed < 10.0f) {
            body->momentum.x = 0.0f;
            body->momentum.y = 0.0f;
            body->momentum.z = 0.0f;
        } else {
            psvec_scale(&body->momentum.x, 0.9f, &body->momentum.x);
        }
    }

    car_phys_update_attacks(body);

    if (body->collide_damage_timer != 0) {
        body->collide_damage_timer--;
    } else if (body->flags & BODY_HIT_CAR) {
        body->collide_damage_timer = 6;
    }
    if (body->no_damage_timer != 0) {
        body->no_damage_timer--;
    }

    mathutil_mtxA_rigid_inv_tf_vec(&body->momentum, &body->local_momentum);
    mathutil_mtxA_push();
    steer_yaw = body->steer * body->steer_yaw_scale;
    slide_yaw = body->slide * body->slide_yaw_scale;
    ang = -(steer_yaw + slide_yaw);
    mathutil_mtxA_rotate_y((s32)(ANGLE_PER_DEGREE * CLAMP_LOW_FIRST(ang, -45.0f, 45.0f)));
    mathutil_mtxA_rigid_inv_tf_vec(&body->momentum, &body->steer_momentum);
    body->steer_momentum.y = 0.0f;
    mathutil_mtxA_pop();

    body->unread_pos_copy = body->pos;
    body->frame_count++;

    tap_state = body->side_attack_tap;
    if (tap_state != 0) {
        if ((tap_state & 0xF) - 1 != 0) {
            body->side_attack_tap = (tap_state & 0xF0) | ((tap_state & 0xF) - 1);
        } else {
            body->side_attack_tap = 0;
        }
    }

    vec_set_xyz(&body->car_ahead_dir, 10000.0f, 0.0f, 0.0f);
    if (body->car_ahead_timer != 0) {
        body->car_ahead_timer--;
    }
    tap_state = body->destroy_reward_timer;
    if (tap_state != 0) {
        if (tap_state < 120) {
            body->destroy_reward_timer = tap_state + 1;
        } else {
            body->destroy_reward_timer = 0;
        }
    }
}

/* fzgx:end car_phys_begin_frame */

/* fzgx:begin car_phys_apply_angular_momentum */
void car_phys_apply_angular_momentum(CarBody *body, Vec3 *src, f32 bias)
{
    Quat v; /* the axis, then the rotation about it */
    Mtx34 mtx;
    f32 len;

    v.x = src->x;
    v.y = src->y + bias;
    v.z = src->z;

    if (v.x > 3.0f) {
        v.x -= 3.0f;
    } else if (v.x < -3.0f) {
        v.x += 3.0f;
    } else {
        v.x = 0.0f;
    }

    if (v.z > 3.0f) {
        v.z -= 3.0f;
    } else if (v.z < -3.0f) {
        v.z += 3.0f;
    } else {
        v.z = 0.0f;
    }

    v.x /= body->inertia_x;
    v.y /= body->inertia_y;
    v.z /= body->inertia_z;
    len = vec3_len((Vec3 *)&v);

    mathutil_quat_from_axis_angle(&v, (Vec3 *)&v, 10430.378f * len);
    mathutil_mtxA_push();
    mathutil_mtxA_from_quat(&v);
    mathutil_mtxA_to_mtx(mtx.m);
    mathutil_mtxA_pop();
    mathutil_mtxA_mult_right(mtx.m);
}
/* fzgx:end car_phys_apply_angular_momentum */

/* fzgx:begin car_phys_apply_torque */

void car_phys_apply_torque(CarBody *self, Vec3 *vec, Vec3 *force)
{
    Vec3 result;
    Vec3 cross;
    Vec3 input;

    input.x = vec->x;
    input.y = vec->y;
    input.z = vec->z;
    mathutil_mtxA_rigid_inv_tf_vec(force, &result);
    mathutil_vec_cross_prod(&input, &result, &cross);
    psvec_add(&self->angular_momentum, &cross, &self->angular_momentum);
}
/* fzgx:end car_phys_apply_torque */

/* fzgx:begin car_phys_apply_gravity_and_align */
/* the machine-state fields this function touches */

/* Both branches of car_phys_apply_gravity_and_align are inline helpers: their locals get the retail stack homes (ground helper's
 * after the no-ground helper's, the nested fallback's last). In the no-ground branch the axis pointer, set
 * inside the cross call, gives retail's order: &axis2 (addi r4) before &q2, and the cross product's inputs
 * loaded around the 182.04 multiply */

static void car_phys_pick_roll_axis(CarBody *body, Vec3 *axis)
{
    Vec3 col;
    Vec3 up;

    mathutil_mtxA_tf_vec_xyz(&up, 0.0f, 1.0f, 0.0f);
    if (!(mathutil_vec_cos_between_unchecked(&up, &body->ground_normal) > 0.0f)) {
        f32 (*mtx)[4] = (f32 (*)[4])av_system_mathutil_data->mtxA[0];
        col.x = mtx[0][0];
        col.y = mtx[1][0];
        col.z = mtx[2][0];
        axis->x = mtx[0][2];
        axis->y = mtx[1][2];
        axis->z = mtx[2][2];
        if (mathutil_vec_cos_between_unchecked(&body->ground_normal, &col) > 0.0) {
            axis->x = -axis->x;
            axis->y = -axis->y;
            axis->z = -axis->z;
        }
    }
}

static void car_phys_align_in_air(CarBody *body)
{
    f32 align;
    f32 rate;
    f32 len;
    f32 sc[2];
    Vec3 axis;
    Vec3 dir;
    Quat q;
    Mtx m;

    mathutil_sin_cos(ANGLE_PER_DEGREE * body->air_pitch, sc);
    mathutil_mtxA_tf_vec_xyz(&dir, 0.0f, sc[1], sc[0]);
    align = mathutil_vec_cos_between_unchecked(&dir, &body->ground_normal);
    if (align < 0.992f) {
        align += 0.008f;
        if (body->ground_search & 0x1800000) {
            rate = 50.0f;
        } else {
            rate = 15.0f;
        }
        mathutil_vec_cross_prod(&dir, &body->ground_normal, &axis);
        len = vec3_len(&axis);
        if (len < 0.1f || align < 0.008f) {
            car_phys_pick_roll_axis(body, &axis);
        }
        if (align < 0.0) {
            align = 0.0f;
        } else {
            align *= align;
        }
        mathutil_quat_from_axis_angle(&q, &axis, ANGLE_PER_DEGREE * (rate * (1.0f - align)));
        mathutil_mtxA_to_mtx(m);
        mathutil_mtxA_from_quat(&q);
        mathutil_mtxA_mult_right(m);
    }
}

static inline void car_phys_align_on_ground(CarBody *p)
{
    Vec3 up2;
    Vec3 axis2;
    Quat align_quat;
    Mtx prior_mtx;
    f32 dot;
    Vec3 *axis_p;

    mathutil_mtxA_tf_vec_xyz(&up2, 0.0f, 1.0f, 0.0f);
    dot = mathutil_vec_cos_between_unchecked(&up2, &p->ground_normal);
    if (dot < 0.7f) {
        if (dot < 0.0) {
            dot = 0.0f;
        } else {
            dot = dot / 0.7f;
        }
        dot = 1.0f - dot;
        mathutil_vec_cross_prod(&up2, &p->ground_normal, axis_p = &axis2);
        mathutil_quat_from_axis_angle(&align_quat, axis_p, ANGLE_PER_DEGREE * (40.0f * dot));
        mathutil_mtxA_to_mtx(prior_mtx);
        mathutil_mtxA_from_quat(&align_quat);
        mathutil_mtxA_mult_right(prior_mtx);
    }
}

void car_phys_apply_gravity_and_align(CarBody *body)
{
    f32 mass;
    f32 k;
    Vec3 push;

    mass = body->mass;
    k = 1.5f + mass / 4000.0f;
    if (k < 1.8f) {
        k = 3.6 - k;
    } else if (k > 2.0f) {
        k = 2.0f;
    }
    if (body->flags & BODY_AIRBORNE) {
        if (body->ground_proximity > 0.0f) {
            if (body->flags & BODY_CPU) {
                k *= 1.8f;
            } else {
                k *= 1.3f;
            }
        } else {
            k *= 0.6f;
        }
    } else {
        k *= 1.3f;
    }
    psvec_scale(&body->ground_normal, 10.0f * -(0.009000001f * mass) * k, &push);
    psvec_add(&body->momentum, &push, &body->momentum);

    if (body->flags & BODY_AIRBORNE) {
        car_phys_align_in_air(body);
        mathutil_mtxA_to_mtx(body->body_mtx);
    } else {
        car_phys_align_on_ground(body);
        mathutil_mtxA_to_mtx(body->body_mtx);
    }
}
/* fzgx:end car_phys_apply_gravity_and_align */

/* fzgx:begin car_phys_apply_drag */

/* Fields of the machine body this drag step touches. */

void car_phys_apply_drag(CarBody *body) {
    f32 normal_momentum;
    f32 normal_drag;
    f32 clamp;
    f32 speed;
    f32 nose_up;
    f32 along;
    f32 t;
    Vec3 push;
    Vec3 drag;
    Vec3 dir;

    speed = vec3_len(&body->momentum) / body->mass;
    if (216.0 * speed < 2.0) {
        body->momentum.x = 0.0f;
        body->momentum.y = 0.0f;
        body->momentum.z = 0.0f;
        body->drag = 0.0f;
        return;
    }
    if (216.0 * speed > 9990.0) {
        mathutil_vec_set_len(46.25f, &body->momentum, &body->momentum);
        return;
    }

    along = mathutil_vec_cos_between_unchecked(&body->ground_normal, &body->momentum);
    mathutil_mtxA_tf_vec_xyz(&dir, 0.0f, 0.0f, -1.0f);
    nose_up = mathutil_vec_cos_between_unchecked(&body->ground_normal, &dir);
    normal_momentum = body->mass * (along * speed);
    speed = speed * (8.0f * speed);
    psvec_scale(&body->ground_normal, normal_momentum, &drag);
    psvec_sub(&body->momentum, &drag, &push);

    if (body->flags & BODY_AIRBORNE) {
        if (nose_up < 0.0f) {
            nose_up = 1.0f + nose_up;
            if (nose_up < 0.0f) {
                nose_up = 0.0f;
            }
            speed *= nose_up;
        } else {
            nose_up += 1.0f;
        }
    }
    mathutil_vec_set_len(speed, &push, &push);
    body->drag = speed;

    if (body->mass < 1100.0f) {
        t = body->mass / 1100.0f;
        along *= t * t;
    }

    if (!(body->flags & BODY_BOOSTING) && (body->flags & BODY_AIRBORNE)) {
        if (along < 0.0f && nose_up > 0.8f) {
            along *= 0.6f + (4.0f * (nose_up - 0.8f));
        } else {
            along *= 0.6f;
        }
    } else if (body->flags & BODY_BOOSTING) {
        along *= 0.5f;
    } else {
        along *= 0.6f;
    }

    normal_drag = speed * along;
    psvec_scale(&body->ground_normal, normal_drag, &drag);
    psvec_add(&drag, &push, &push);

    if (body->wreck_timer != 0) {
        t = 0.01f * (body->wreck_timer - 4.0f);
        if (t < 0.0f) {
            clamp = 0.0f;
        } else if (t > 1.0f) {
            clamp = 1.0f;
        } else {
            clamp = t;
        }
        psvec_scale(&push, clamp, &push);
    }
    psvec_sub(&body->momentum, &push, &body->momentum);
}
/* fzgx:end car_phys_apply_drag */

/* fzgx:begin car_phys_update_air_pitch */
void car_phys_update_air_pitch(CarBody *body) {
    s32 airborne = 0;
    f32 pitch_delta;
    f32 t;
    if (body->run_frames > 60 && (body->flags & BODY_AIRBORNE) != 0) {
        airborne = 1;
    }
    if (airborne != 0) {
        pitch_delta = 2.0 * PPC_FABS(body->steer);
        if ((body->flags2 & BODY2_JUMPED) != 0) {
            pitch_delta = 0.0f;
        }
        if (pitch_delta < 0.1f) {
            f32 input_pitch = 4.0f * body->pitch;
            pitch_delta += input_pitch;
        } else {
            f32 two = 2.0f;
            f32 double_pitch = two * body->pitch;
            f64 product = double_pitch * PPC_FABS(two - pitch_delta);
            pitch_delta += product;
            if ((body->flags & BODY_BOOSTING) != 0 && (body->flags & BODY_PLATE_BOOST) == 0) {
                pitch_delta *= two;
            }
        }
        if (body->air_frames > 60) {
            t = (body->air_frames - 60) / 120.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            pitch_delta = pitch_delta * (1.0f + (t = 0.3f * t));
            pitch_delta += t;
        }
        if ((body->ground_search & 0x1800000) != 0) {
            f32 k = 0.3f;
            pitch_delta *= k;
        }
        body->air_pitch += pitch_delta;
        {
            f32 angle = body->air_pitch;
            if (angle < -50.0f) {
                body->air_pitch = -50.0f;
            } else if (angle > 60.0f) {
                body->air_pitch = 60.0f;
            }
        }
    } else {
        body->air_pitch = 0.0f;
    }
}
/* fzgx:end car_phys_update_air_pitch */

/* fzgx:begin car_phys_calc_tilt_mtx */
void car_phys_calc_tilt_mtx(CarBody *self)
{
    f32 v;

    mathutil_mtxA_push();
    v = self->corners[2].pos.z / -self->corners[0].pos.z;
    v = CLAMP_LOW_FIRST(v - 1.0f, -0.2f, 0.2f);
    mathutil_mtxA_rotate_x(ANGLE_PER_DEGREE * (30.0f * v));
    mathutil_mtxA_to_mtx(self->tilt_mtx);
    mathutil_mtxA_pop();
}
/* fzgx:end car_phys_calc_tilt_mtx */

/* fzgx:begin car_phys_calc_draw_mtx */

#define LC ((f32 *)LC_BASE)

void car_phys_calc_draw_mtx(CarBody *body)
{
    Mtx34 mtx;
    Vec3 pos;
    Quat q;
    Vec3 jitter;
    f32 a;
    f32 t;
    f32 sway;
    f32 bounce;
    f32 speed;
    f32 scale;
    f32 pitch;
    f32 grip;
    f32 amp;
    s32 angle;
    u32 hash;
    s16 index;

    if (body->engine_speed > 2.0f) {
        sway = 0.0f;
    } else {
        sway = (2.0f - body->engine_speed) / 2.0f;
    }
    if (body->run_frames < 90) {
        sway *= body->run_frames / 90.0f;
    }
    body->idle_sway = body->idle_sway + (0.05f * (sway - body->idle_sway));
    a = body->idle_sway;
    t = (s16)(ANGLE_PER_DEGREE * (0.5f * (a * mathutil_sin((s16)(game_frame_count * 0x109)))));
    bounce = 0.006f * (a * mathutil_sin((s16)(game_frame_count * 0x1A3)));
    if (body->run_frames < 90 && body->kind > CAR_RAINP) {
        bounce = bounce + (0.5f * (1.0f - body->run_frames / 90.0f));
    }
    mathutil_mtxA_tf_vec_xyz(&pos, 0.0f, bounce - (0.2f * a), 0.0f);
    psvec_add(&pos, &body->pos, &pos);
    mathutil_mtxA_normalize_axes();
    LC[3] = 0.0f;
    LC[7] = 0.0f;
    LC[11] = 0.0f;
    mathutil_mtxA_to_mtx(body->body_mtx);
    car_phys_calc_tilt_mtx(body);
    mathutil_mtxA_rotate_z(10430.378f * (body->wreck_angular_momentum_sum.z / body->inertia_z));
    mathutil_mtxA_rotate_y(10430.378f * (body->wreck_angular_momentum_sum.y / body->inertia_y));
    mathutil_mtxA_rotate_x(10430.378f * (body->wreck_angular_momentum_sum.x / body->inertia_x));
    mathutil_mtxA_push();
    if (body->flags2 & BODY2_WRECK_TUMBLES) {
        mathutil_mtxA_from_mtx(body->mtx);
    } else {
        mathutil_mtxA_push();
        mathutil_mtxA_from_identity();
        if (body->flags & BODY_RUNNING) {
            body->draw_yaw = body->draw_yaw + (0.05f * (body->draw_yaw_target - body->draw_yaw));
            mathutil_mtxA_rotate_y(ANGLE_PER_DEGREE * body->draw_yaw);
        }
        speed = vec3_len(&body->momentum) / body->mass / 4.62962962962963;
        scale = body->slide_yaw_scale / 15.0f;
        body->slide_roll_angle = ANGLE_PER_DEGREE * (scale * (-5.0f * body->slide_roll * speed));
        angle = (s16)(10430.378f * (speed * (4.5f * (body->angular_momentum.y / body->inertia_y))));
        angle += body->slide_roll_angle;
        grip = 1.0f - PPC_ABS(angle) / 3640.0f;
        if (grip < 0.0f) {
            grip = 0.0f;
        }
        pitch = grip * (0.7f * (body->tilt_impulse_z / body->inertia_x));
        a = 2.5f * (body->tilt_impulse_x / body->inertia_z);
        if (pitch > 0.3f) {
            pitch = 0.3f;
        } else if (pitch < -0.3f) {
            pitch = -0.3f;
        }
        if (a > 0.5f) {
            a = 0.5f;
        } else if (a < -0.5f) {
            a = -0.5f;
        }
        mathutil_mtxA_rotate_x(10430.378f * pitch);
        angle += (s16)(10430.378f * -a);
        if (angle > 0x238E) {
            angle = 0x238E;
        } else if (angle < -0x238E) {
            angle = -0x238E;
        }
        mathutil_mtxA_rotate_z(angle + t);
        mathutil_mtxA_to_quat(&q);
        mathutil_quat_slerp(&body->draw_quat, &body->draw_quat, &q, 0.2f);
        mathutil_mtxA_from_quat(&body->draw_quat);
        mathutil_mtxA_to_mtx(mtx.m);
        mathutil_mtxA_pop();
        mathutil_mtxA_mult_right(mtx.m);
        if (body->spin_angle != 0) {
            if (body->spin_dir != 0) {
                mathutil_mtxA_rotate_y((s16)-body->spin_angle);
            } else {
                mathutil_mtxA_rotate_y((s16)body->spin_angle);
            }
        }
    }
    /* the locked-cache matrix (LC_BASE) gets the position as its translation */
    mathutil_mtxA_set_translate(&pos);
    amp = 6e-5f * body->drag;
    hash = FLOAT_BITS(body->momentum.z) ^ (FLOAT_BITS(body->momentum.x) ^ FLOAT_BITS(body->momentum.y));
    t = amp * ((u16)(hash ^ FLOAT_BITS(body->angular_momentum.x)) / 65536.0f);
    mathutil_mtxA_rotate_z(10430.378f * (amp * ((u16)(hash ^ FLOAT_BITS(body->angular_momentum.y)) / 65536.0f)));
    mathutil_mtxA_rotate_x(10430.378f * t);
    if (body->flags & BODY_BOOSTING) {
        f32 w = body->tilt_impulse_z;
        if (w < 0.0f) {
            w = 0.0f;
        }
        body->boost_lift = body->boost_lift + (0.2f * ((4.5f * (w / body->inertia_x)) - body->boost_lift));
        if (body->boost_lift > 0.3f) {
            body->boost_lift = 0.3f;
        }
    } else {
        body->boost_lift = body->boost_lift - (0.05f * body->boost_lift);
    }
    /* and is raised along its y column by M+0x18C */
    mathutil_mtxA_translate_y(body->boost_lift);
    if ((body->surface_flags / SURFACE_DIRT) & 1) {
        t = 0.1f + body->speed / 900.0f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        jitter.x = (u16)(hash ^ FLOAT_BITS(body->angular_momentum.y)) / 65536.0f - 0.5f;
        jitter.y = 0.0f;
        jitter.z = (u16)(hash ^ FLOAT_BITS(body->angular_momentum.z)) / 65536.0f - 0.5f;
        mathutil_mtxA_tf_vec(&jitter, &jitter);
        psvec_scale(&jitter, 0.15f * t, &jitter);
        mathutil_mtxA_translate(&jitter);
    }
    if (car_get_data(body->index)->flags & CAR_FLAG_COMMON_FILES) {
        index = body->kind;
        mathutil_mtxA_scale_uniform(index >= 2 ? 1.0f : car_enlarged_scales[index * 2]);
    }
    mathutil_mtxA_to_mtx(body->mtx);
    mathutil_mtxA_pop();
}

#undef LC
/* fzgx:end car_phys_calc_draw_mtx */

/* fzgx:begin car_phys_limit_angular_momentum */
void car_phys_limit_angular_momentum(CarBody *obj)
{
    float limit;

    if (obj->flags & BODY_AIRBORNE) {
        float damping_x = 0.9f;
        float damping_z = 0.99f;
        obj->angular_momentum.x *= damping_x;
        obj->angular_momentum.z *= damping_z;
        limit = obj->inertia_y;
    } else if (obj->flags & BODY_LANDED) {
        limit = 0.2f * obj->inertia_y;
    } else {
        limit = 0.05f * obj->inertia_y;
    }
    if (PPC_FABS(obj->angular_momentum.y) > limit) {
        if (obj->angular_momentum.y < 0.0f) {
            obj->angular_momentum.y = -limit;
        } else {
            obj->angular_momentum.y = limit;
        }
    }
}
/* fzgx:end car_phys_limit_angular_momentum */

/* fzgx:begin car_phys_align_to_ground */
void car_phys_align_to_ground(CarBody *self) {
    Quat tilt_quat;
    Vec3 up_vec;
    f32 zero_xz;
    f32 unit_y;

    zero_xz = 0.0f;
    unit_y = 1.0f;
    mathutil_mtxA_tf_vec_xyz(&up_vec, zero_xz, unit_y, zero_xz);
    mathutil_mtxA_push();
    mathutil_quat_from_two_vecs(&tilt_quat, &up_vec, &self->ground_normal);
    mathutil_mtxA_from_quat(&tilt_quat);
    mathutil_mtxA_mult_right(self->body_mtx);
    mathutil_mtxA_to_mtx(self->body_mtx);
    mathutil_mtxA_pop();
}
/* fzgx:end car_phys_align_to_ground */

/* fzgx:begin car_phys_reward_destroy */
void car_phys_reward_destroy(CarBody *self) {
    u16 max_energy;
    f32 energy;

    self->destroy_count++;
    self->attack_destroy_count++;
    self->points += self->attack_destroy_count * (self->boost_timer ? 15 : 10);
    if (self->destroy_reward_timer == 0) {
        self->destroy_reward_timer = 1;
    }
    max_energy = self->max_energy;
    energy = self->energy;
    if (energy < max_energy) {
        energy += 6.6666665f;
        self->energy = energy;
        if (energy > max_energy) {
            self->energy = self->max_energy;
        }
    }
}
/* fzgx:end car_phys_reward_destroy */

/* fzgx:begin car_phys_reward_boost */
void car_phys_reward_boost(CarBody *self) {
    if (self->boost_timer != 0) {
        if (self->flags & BODY_PLATE_BOOST) {
            self->points += 0x14;
        } else {
            self->points += 0xA;
        }
    }
}
/* fzgx:end car_phys_reward_boost */

/* fzgx:begin car_phys_get_hit_power */
f32 car_phys_get_hit_power(CarBody *self, int other_is_boosting) {
    f32 result;
    u32 flags;
    f32 delta;
    f32 half;
    f32 scaled;
    f32 t;

    flags = self->flags;
    result = 1.0f;
    if ((flags & (BODY_SPIN_ATTACK | BODY_SIDE_ATTACK)) != 0) {
        if ((flags & BODY_CPU) != 0) {
            if ((flags & BODY_SPIN_ATTACK) != 0) {
                result *= 3.5f;
            } else {
                result *= 4.0f;
            }
        } else {
            delta = self->spin_speed;
            delta *= 0.00024414062f;
            half = 0.5f;
            scaled = half * delta;
            t = half + scaled;
            if (other_is_boosting != 0) {
                if ((flags & BODY_SPIN_ATTACK) != 0) {
                    result *= 5.0f * t;
                } else {
                    result *= 6.0f;
                }
            } else {
                if ((flags & BODY_SPIN_ATTACK) != 0) {
                    result *= 3.0f * t;
                } else {
                    result *= 2.0f;
                }
            }
        }
    } else {
        if ((flags & BODY_CPU) != 0) {
            result *= 0.8f;
        }
    }
    return result;
}
/* fzgx:end car_phys_get_hit_power */

/* fzgx:begin car_phys_sweep_course */
/* result block passed to the helper; the helper fills scale and vec */

s32 car_phys_sweep_course(CarBody *self, Vec3 *end, Vec3 *start, Vec3 *a, u32 b, f32 *outF)
{
    CarBody *body = self;
    CarProgress *mgr = car_get_progress(body->index);
    Vec3 v;
    f32 t;
    s32 result;
    s32 found;
    f32 f;

    mathutil_mtxA_push();

    v = *end;
    found = coli_sweep_course(&v, start, &t, a, b, mgr->in_sect, mgr->sect_branch_count, 0,
                       body->curve_cache, self);

    if (found != 0) {
        f = (1.0f - t) * vec3_distance(end, start);

        *end = v;
        result = 1;
    } else {
        f = 0.0f;
        result = 0;
    }

    mathutil_mtxA_pop();
    *outF = f;
    return result;
}
/* fzgx:end car_phys_sweep_course */

/* fzgx:begin car_phys_calc_corner_pos */
void car_phys_calc_corner_pos(CarBody *car, CarCorner *self) {
    mathutil_mtxA_tf_point_xyz(&self->prev_pos, self->pos.x,
        self->pos.y + self->compression - self->rest_length, self->pos.z);
}
/* fzgx:end car_phys_calc_corner_pos */

/* fzgx:begin car_phys_set_sweep_start */
void car_phys_set_sweep_start(CarBody *self, BodyPoint *dest) {
    dest->sweep_start = self->pos;
}
/* fzgx:end car_phys_set_sweep_start */

/* fzgx:begin car_phys_sweep_center */
int car_phys_sweep_center(CarBody *self, Vec3 *start, TrackQuery *query, u32 mask, Vec3 *out0, Vec3 *out1) {
    Vec3 local;
    f32 work[4];
    ColiState *result;
    int status;
    if ((self->flags & BODY_AIRBORNE) == 0)
        mask &= ~(COLI_CRASH_IN_VIEW | COLI_CRASH | COLI_OUT_OF_COURSE);
    {
        psvec_set(&local.x, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    }
    mathutil_mtxA_push();
    status = (coli_sweep_course(&local, start, &work[0], &work[1], mask, self->progress->in_sect,
                                     self->progress->sect_branch_count, query, self->curve_cache, self));
    mathutil_mtxA_pop();
    if (query != NULL) {
        TrackResult *t = query->cur;
        query->cur = query->prev;
        query->prev = t;
    }
    if (status != 0) {
        result = coli_get_state();
        if (result->hits[4].flags == COLI_OUT_OF_COURSE) {
            self->flags |= BODY_OUT_OF_COURSE;
            status = 0;
        } else {
            *out0 = result->hits[4].correction;
            *out1 = local;
            if ((result->hits[4].flags & (COLI_CRASH | COLI_CRASH_IN_VIEW)) != 0) {
                car_phys_crash(self);
            }
            if ((result->hits[4].flags & COLI_OUT_OF_COURSE) != 0)
                self->flags |= BODY_OUT_OF_COURSE;
        }
    }
    if (status == 0) {
        f32 z = 0.0f;
        out0->x = z;
        out0->y = z;
        out0->z = z;
        out1->x = z;
        out1->y = z;
        out1->z = z;
    }
    return status;
}
/* fzgx:end car_phys_sweep_center */

/* fzgx:begin car_phys_sweep_point */
int car_phys_sweep_point(CarBody *car, BodyPoint *point, TrackQuery *query, u32 flags, Vec3 *corrections, u32 **links, u32 *masks, u32 mask_bit) {
    u32 normal[3];
    Vec3 end;
    u32 hit_time;
    TrackResult *swap_result;
    u32 hit_flags;
    int hit;
    ColiState *coli_state;
    CarProgress *progress;

    mathutil_mtxA_tf_point(&point->pos, &point->world_pos);
    mathutil_mtxA_push();
    end = point->world_pos;
    progress = car->progress;
    hit = coli_sweep_course(&end, &point->sweep_start, &hit_time, normal, flags, progress->in_sect, progress->sect_branch_count, query, car->curve_cache, car);
    mathutil_mtxA_pop();
    if (query != 0) {
        swap_result = query->cur;
        query->cur = query->prev;
        query->prev = swap_result;
    }
    corrections[0].x = 0.0f;
    corrections[0].y = 0.0f;
    corrections[0].z = 0.0f;
    corrections[1].x = 0.0f;
    corrections[1].y = 0.0f;
    corrections[1].z = 0.0f;
    corrections[2].x = 0.0f;
    corrections[2].y = 0.0f;
    corrections[2].z = 0.0f;
    corrections[3].x = 0.0f;
    corrections[3].y = 0.0f;
    corrections[3].z = 0.0f;
    links[3] = 0;
    links[2] = 0;
    links[1] = 0;
    links[0] = 0;
    if (hit != 0) {
        coli_state = coli_get_state();
        if (coli_state->hits[2].flags != 0) {
            corrections[0] = coli_state->hits[2].correction;
            links[0] = coli_state->hits[2].link;
            masks[0] |= mask_bit;
        }
        if (coli_state->hits[1].flags != 0) {
            corrections[1] = coli_state->hits[1].correction;
            links[1] = coli_state->hits[1].link;
            masks[1] |= mask_bit;
        }
        hit_flags = coli_state->hits[4].flags;
        if (hit_flags != 0) {
            if (hit_flags & COLI_OUT_OF_COURSE) {
                car->flags |= BODY_OUT_OF_COURSE;
                hit = 0;
            } else if (hit_flags & (COLI_CRASH | COLI_CRASH_IN_VIEW)) {
                corrections[2] = coli_state->hits[4].correction;
                car_phys_crash(car);
            } else {
                corrections[2] = coli_state->hits[4].correction;
            }
            masks[2] |= mask_bit;
        }
        if (coli_state->hits[0].flags != 0) {
            corrections[3] = coli_state->hits[0].correction;
            links[3] = coli_state->hits[0].link;
            masks[3] |= mask_bit;
        }
    }
    return hit;
}
/* fzgx:end car_phys_sweep_point */

/* fzgx:begin car_phys_update_hover_corner */
/* CarBody body fields read by the wheel suspension step. */

void car_phys_update_hover_corner(CarBody *body, CarCorner *wheel) {
    f32 k;
    f32 limit;
    f32 dist;
    f32 excess;
    f32 len;
    f32 rate;
    CarProgress *node;
    int hit;
    u32 flags;
    f32 frac;
    Vec3 start;
    Vec3 end;

    limit = 0.1f + body->run_frames / 90.0f;
    if (limit > 0.5f) {
        limit = 0.5f;
    }
    limit *= 2.0f * wheel->rest_length;

    mathutil_mtxA_tf_point(&wheel->pos, &start);
    mathutil_mtxA_tf_point_xyz(&wheel->contact, wheel->pos.x, wheel->pos.y - 2000.0f, wheel->pos.z);

    flags = wheel->flags;
    if ((flags & CORNER_OFF_ROAD) || (body->ground_proximity <= 0.0f && (flags & CORNER_LIFTED))) {
        wheel->flags |= CORNER_NO_ROAD_BELOW;
        len = 0.0f;
    } else {
        node = car_get_progress(body->index);
        mathutil_mtxA_push();
        end = wheel->contact;
        if ((coli_sweep_course(&end, &start, &frac, &wheel->hit_normal, COLI_SECT_OF_START | COLI_SECT_GIVEN | COLI_WALLS | COLI_ROAD, node->in_sect,
                node->sect_branch_count, 0, body->curve_cache, body)) != 0) {
            dist = vec3_distance(&wheel->contact, &start);
            dist = (1.0f - frac) * dist;
            hit = 1;
            wheel->contact = end;
        } else {
            dist = 0.0f;
            hit = 0;
        }
        mathutil_mtxA_pop();
        if (hit) {
            wheel->flags &= ~CORNER_NO_ROAD_BELOW;
            len = (dist - 2000.0f) + limit;
        } else {
            wheel->flags |= CORNER_NO_ROAD_BELOW;
            len = 0.0f;
        }
    }

    if (len <= 0.0f) {
        wheel->flags |= CORNER_LIFTED;
        wheel->compression = 0.0f;
        k = 0.0f;
        vec_set_xyz(&wheel->normal, 0.0f, 1.0f, 0.0f);
        if (wheel->flags & CORNER_NO_ROAD_BELOW) {
            vec_set_xyz(&wheel->hit_normal, 0.0f, 1.0f, 0.0f);
        }
    } else {
        wheel->flags &= ~CORNER_LIFTED;
        if (len > limit) {
            excess = 0.5f * (len - wheel->compression);
            k = excess * body->mass;
            len = limit;
        } else {
            k = 0.0f;
        }
        rate = body->mass / 1200.0f;
        k += 0.009000001f * (9000.0f * len) * rate;
        k -= rate * (10000.0f * (0.009000001f * (wheel->compression - len)));
        wheel->compression = len;
        wheel->normal = wheel->hit_normal;
    }
    wheel->normal_force = k;
    psvec_scale(&wheel->normal, k, &wheel->force);
}

/* fzgx:end car_phys_update_hover_corner */

/* fzgx:begin car_phys_update_hover */
/* One hover corner: 4 x 0x5C at machine +0x244 (front right, front left, back right, back left). */

/* Corner indices a, b, c, d: the normal is (a - b) x (c - d). */

/* One quad per set of corners probed: all four, then three with corner 0, 1, 2 or 3 missing. */

static inline s32 car_phys_is_modulated_course(void) {
    s32 modulated = 1;
    if (stage_get_course_id() != COURSE_SONIC_OVAL && stage_get_course_id() != COURSE_STORY_1) {
        modulated = 0;
    }
    return modulated;
}

s32 car_phys_update_hover(CarBody *racer, Vec3 *normal) {
    CornerQuad quads[5] = {{2, 1, 0, 3}, {2, 3, 1, 3}, {0, 2, 3, 2}, {3, 1, 0, 1}, {1, 0, 2, 0}};
    u8 entry[4];
    Vec3 up;
    Vec3 edge;
    f32 zero;
    f32 one;
    s32 modulated;
    s32 result;
    s32 i;
    s32 wall_hits;
    CarCorner *corner;
    u32 grounded;
    u32 probed;
    CornerQuad *quad;
    u8 no_static;
    ColiState *area;
    u32 flags;
    u32 bit;

    result = 0;
    no_static = 0;
    /* courses 36 and 37: the modulated roads */
    modulated = car_phys_is_modulated_course();
    probed = 0;
    grounded = 0;
    quad = NULL;
    wall_hits = 0;
    for (i = 0, corner = racer->corners; i < 4; i++, corner++) {
        entry[i] = 4;
        /* the pointer the modulated-road shape function reads */
        coli_get_state()->ctx = racer->track_queries[i];
        car_phys_update_hover_corner(racer, corner);
        if (!(corner->flags & CORNER_LIFTED) || (modulated && !(corner->flags & CORNER_NO_ROAD_BELOW) && racer->ground_proximity > 0.0f)) {
            area = coli_get_state();
            /* slot 4 of the query area holds no hit: the probe met no static collision */
            if (game_scene_work->coli.hits[4].flags == 0) {
                no_static++;
            }
            flags = area->hits[3].flags;
            if (flags & (ROAD_LEFT_WALL | ROAD_RIGHT_WALL)) {
                wall_hits++;
            } else if (flags & (ROAD_MODULATED | ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER | ROAD_FLAT)) {
                entry[i] = area->hits[3].branch;
            }
            bit = 1 << i;
            probed |= bit;
            if (!(corner->flags & CORNER_LIFTED)) {
                grounded |= bit;
            }
        }
    }
    /* course 15 (Cylinder Knot): contact is removed when every probe without ground hit static collision */
    if (grounded != 0 && no_static == 0 && stage_get_course_id() == COURSE_CYLINDER_KNOT) {
        grounded = 0;
        zero = 0.0f;
        one = 1.0f;
        for (i = 0; i < 4; i++) {
            corner = &racer->corners[i];
            corner->flags |= CORNER_LIFTED | CORNER_NO_ROAD_BELOW;
            corner->normal_force = zero;
            corner->compression = zero;
            vec_set_xyz(&corner->normal, zero, one, zero);
            vec_set_xyz(&corner->hit_normal, zero, one, zero);
            vec_set_xyz(&corner->force, zero, zero, zero);
        }
    }
    if (entry[0] == entry[1] && entry[1] == entry[2] && entry[2] == entry[3]) {
        racer->branch = entry[0];
    }
    if (grounded == 15) {
        quad = &quads[0];
    } else if (grounded == 14) {
        quad = &quads[1];
    } else if (grounded == 13) {
        quad = &quads[2];
    } else if (grounded == 11) {
        quad = &quads[3];
    } else if (grounded == 7) {
        quad = &quads[4];
    } else if (modulated) {
        if (probed == 15) {
            quad = &quads[0];
        } else if (probed == 14) {
            quad = &quads[1];
        } else if (probed == 13) {
            quad = &quads[2];
        } else if (probed == 11) {
            quad = &quads[3];
        } else if (probed == 7) {
            quad = &quads[4];
        }
    }
    if (quad != NULL) {
        psvec_sub(&racer->corners[quad->corners[0]].contact, &racer->corners[quad->corners[1]].contact, &up);
        psvec_sub(&racer->corners[quad->corners[2]].contact, &racer->corners[quad->corners[3]].contact, &edge);
        mathutil_vec_cross_prod(&up, &edge, &up);
        {
            if (float_is_finite(mathutil_vec_normalize_len(&up))) {
                for (i = 0, corner = racer->corners; i < 4; i++, corner++) {
                    result = 1;
                    corner->hit_normal = up;
                    *normal = corner->hit_normal;
                    if (!(corner->flags & CORNER_NO_ROAD_BELOW)) {
                        corner->normal = up;
                        psvec_scale(&corner->normal, corner->normal_force, &corner->force);
                    }
                }
            }
        }
        if (wall_hits >= 3) {
            racer->surface_flags |= SURFACE_LAVA;
            racer->flags2 |= BODY2_TOUCHED_LAVA;
        }
    }
    return result;
}

/* fzgx:end car_phys_update_hover */

f32 car_phys_get_road_heading_cos(CarBody *car) {
    CarBody *obj = car;
    CarProgress *progress;

    progress = obj->progress;
    if (!(progress->road.m_search & (ROAD_OPEN_CYLINDER | ROAD_CYLINDER)) || (obj->ground_proximity <= 0.0f)) {
        return 1.0f;
    }
    game_scene_work->scratchVec.x = -av_system_mathutil_data->mtxA[0][2];
    game_scene_work->scratchVec.y = -av_system_mathutil_data->mtxA[1][2];
    game_scene_work->scratchVec.z = -av_system_mathutil_data->mtxA[2][2];
    return mathutil_vec_cos_between_unchecked(&game_scene_work->scratchVec, &progress->road.forward);
}
/* fzgx:end car_phys_get_road_heading_cos */

/* fzgx:begin car_phys_apply_start_shake */
/* t moved away from zero by `min`, so that it is never smaller than that */
static inline f32 away_from_zero(f32 t, f32 min) {
    return t > 0.0f ? t + min : t - min;
}

void car_phys_apply_start_shake(CarBody *self) {
    u32 hash;
    u32 random_x, random_z;
    f32 z_offset, x_share;
    Vec3 push;
    Vec3 arm;
    Vec3 torque;
    Vec3 local_push;

    random_x = FLOAT_BITS(self->pos.x) ^ FLOAT_BITS(self->pos.y);
    hash = FLOAT_BITS(self->pos.z) ^ random_x;
    hash = hash ^ FLOAT_BITS(self->engine_speed);
    random_x = (hash ^ FLOAT_BITS(self->angular_momentum.x)) & 0xFFFF;
    random_z = (hash ^ FLOAT_BITS(self->angular_momentum.y)) & 0xFFFF;
    x_share = (2.0f * (random_x / 65536.0f)) - 1.0f;
    z_offset = 0.5f + (1.5f * (random_z / 65536.0f));
    arm.x = away_from_zero(x_share, 0.5f);
    push.x = 0.0f;
    push.y = 0.016203703703703703 * self->mass;
    push.z = 0.0f;
    arm.y = 0.0f;
    arm.z = z_offset;
    mathutil_mtxA_rigid_inv_tf_vec(&push, &local_push);
    mathutil_vec_cross_prod(&arm, &local_push, &torque);
    psvec_add(&self->angular_momentum.x, &torque.x, &self->angular_momentum.x);
}
/* fzgx:end car_phys_apply_start_shake */

/* fzgx:begin car_phys_throw_wreck */

static inline f32 car_phys_square_positive(f32 t) {
    if (t < 0.0) {
        t = 0.0f;
    } else {
        t *= t;
    }
    return t;
}

void car_phys_throw_wreck(CarBody *obj) {
    Vec3 dir;
    Vec3 push;
    Vec3 local_push;
    Vec3 torque;
    Vec3 up;
    Vec3 axis;
    Quat q;
    u32 hash;
    f32 t;
    f32 k;
    f32 scale;
    f32 dot;
    f32 top;

    hash = FLOAT_BITS(obj->pos.x) ^ FLOAT_BITS(obj->pos.y) ^ FLOAT_BITS(obj->pos.z);
    dir.x = (2.0f * (((hash ^ FLOAT_BITS(obj->angular_momentum.x)) & 0xFFFF) / 65536.0f)) - 1.0f;
    dir.y = 0.0f;
    dir.z = (2.0f * (((hash ^ FLOAT_BITS(obj->angular_momentum.y)) & 0xFFFF) / 65536.0f)) - 1.0f;
    t = dir.x;
    if (t > 0.0f) {
        t += 0.5f;
    } else {
        t -= 0.5f;
    }
    dir.x = t;
    if (dir.z > 0.0f) {
        dir.z += 0.5f;
    } else {
        dir.z -= 0.5f;
    }

    t = (0.0015f * obj->speed) - 1.0f;
    k = clamp_unit(t);
    top = 450.0f;
    scale = k * (top / 216.0);

    mathutil_mtxA_tf_vec_xyz(&push, -dir.x, 0.5f, -dir.z);
    psvec_scale(&push, scale * obj->mass, &push);
    obj->flags2 |= BODY2_JUMPED;
    mathutil_mtxA_rigid_inv_tf_vec(&push, &local_push);
    psvec_scale(&local_push, 0.5f, &local_push);
    mathutil_vec_cross_prod(&dir, &local_push, &torque);
    psvec_add(&obj->angular_momentum, &torque, &obj->wreck_angular_momentum);
    mathutil_vec_set_len(0.2f * (scale * obj->mass), &obj->ground_normal, &push);
    psvec_add(&obj->momentum, &push, &obj->momentum);

    if (obj->wreck_timer > 30) {
        obj->flags2 |= BODY2_WRECK_TUMBLES;
        mathutil_mtxA_push();
        mathutil_mtxA_from_mtx(obj->mtx);
        mathutil_mtxA_tf_vec_xyz(&up, 0.0f, 1.0f, 0.0f);
        dot = mathutil_vec_cos_between_unchecked(&up, &obj->ground_normal);
        if (dot < 0.99f) {
            mathutil_vec_cross_prod(&up, &obj->ground_normal, &axis);
            if (vec3_len(&axis) > 0.1f) {
                t = 1.0f - car_phys_square_positive(dot);
                t = 1365.0f * t;
                mathutil_quat_from_axis_angle(&q, &axis, t);
                mathutil_mtxA_from_quat(&q);
                mathutil_mtxA_mult_right(obj->mtx);
                mathutil_mtxA_to_mtx(obj->mtx);
            }
        }
        mathutil_mtxA_pop();
    }

    if (obj->wreck_timer < 2) {
        obj->wreck_timer = 2;
    } else if (++obj->wreck_timer >= 240) {
        obj->wreck_timer = 240;
    }
}

/* fzgx:end car_phys_throw_wreck */

/* fzgx:begin car_phys_update_wreck */
void car_phys_update_wreck(CarBody *body) {
    s32 v = VERSION_SELECT(0x3c, 0x3c, 0xf0);
    Car *car;
    f32 z;
    u32 n;
    Vec3 c;

#if VERSION != VERSION_JPN
    if (mode_current != MD_STORY) {
        v = 0xf0;
    }
#endif
    if (!(body->flags & BODY_AIRBORNE)) {
        car_phys_throw_wreck(body);
    }
    if (body->wreck_timer < 0x3c) {
        psvec_add(&body->wreck_angular_momentum, &body->wreck_angular_momentum_sum, &body->wreck_angular_momentum_sum);
    }
    n = body->wreck_frames + 1;
    body->wreck_frames = n;
    if ((u8)n >= VERSION_SELECT((u16)v, (u16)v, 0xf0)) {
        if (!(body->flags & BODY_AIRBORNE)) {
            z = 0.0f;
            body->momentum.x = z;
            body->momentum.y = z;
            body->momentum.z = z;
            c = body->prev_pos;
            body->pos = c;
            car = car_get_data(body->index);
            if (!(body->flags2 & (BODY2_WRECKED | BODY2_EXPLODED))) {
                body->flags2 |= BODY2_EXPLODED;
                body->flags2 |= BODY2_EXPLODES;
                car->flags |= CAR_FLAG_DESTROYED;
                if ((s8)(u8)body->port != -1) {
                    RumbleSetUnlessRetired((s8)(u8)body->port, (void *)(RUMBLE_ON), (void *)(0x1e));
                }
            }
            if (game_total_frame_count + body->index == 0) {
                sound_se_play(SE_EXPLOSION_SMALL);
                if ((s8)(u8)body->camera_slot != -1 && !(body->flags & (BODY_CPU | BODY_CPU_CONTROL))) {
                    sound_se_play(SE_MACHINE_LOST);
                }
            }
        }
        body->wreck_frames = v;
    }
}
/* fzgx:end car_phys_update_wreck */

/* fzgx:begin car_phys_update_car_ahead_dir */
void car_phys_update_car_ahead_dir(CarBody *self, CarBody *other, f32 distance) {
    if (self->car_ahead_timer == 0) {
        Vec3 vec;

        if (distance < vec3_len(&self->car_ahead_dir)) {
            mathutil_mtxA_push();
            mathutil_mtxA_from_mtx(self->body_mtx);
            mathutil_mtxA_set_translate(&self->pos);
            mathutil_mtxA_rigid_inv_tf_point(&other->pos, &vec);
            mathutil_vec_normalize_len(&vec);
            if (vec.z < -0.1f) {
                self->car_ahead_dir = vec;
                self->car_ahead_index = other->index;
                mathutil_vec_normalize_len(&self->car_ahead_dir);
            }
            mathutil_mtxA_pop();
        }
    } else if (self->car_ahead_index == other->index) {
        mathutil_mtxA_push();
        mathutil_mtxA_from_mtx(self->body_mtx);
        mathutil_mtxA_set_translate(&self->pos);
        mathutil_mtxA_rigid_inv_tf_point(&other->pos, &self->car_ahead_dir);
        mathutil_vec_normalize_len(&self->car_ahead_dir);
        if (self->car_ahead_dir.z > -0.1f) {
            self->car_ahead_dir.z = -0.1f;
        }
        mathutil_mtxA_pop();
    }
}
/* fzgx:end car_phys_update_car_ahead_dir */

/* fzgx:begin car_phys_calc_contact_axis */
/* Unknown retail object: .rodata BAC, 9990.0f and -10.0f, no retail reader */
const f32 stcoli_unknown_BAC[2] = {9990.0f, -10.0f};

f32 car_phys_calc_contact_axis(CarBody *obj, ContactAxisResult *out, Vec3 *src) {
    Vec3 local;
    f32 largest;
    f32 ax, ay, az;
    f32 z, y, x;

    mathutil_mtxA_push();
    mathutil_mtxA_from_mtx(obj->body_mtx);
    mathutil_mtxA_set_translate(&obj->pos);
    mathutil_mtxA_rigid_inv_tf_point(src, &out->dir);
    mathutil_mtxA_rigid_inv_tf_vec(&obj->ground_normal, &local);
    psvec_sub(&out->dir, &local, &out->dir);
    if (vec3_len(&out->dir) > FLT_EPSILON) {
        mathutil_vec_normalize_len(&out->dir);
    } else {
        vec_set_xyz(&out->dir, 0.0f, 0.0f, -1.0f);
    }

    ax = PPC_FABS(out->dir.x);
    ay = 0.05000000074505806 * PPC_FABS(out->dir.y);
    az = PPC_FABS(out->dir.z);
    out->axis_z = 0.0f;
    if (ax > ay) {
        if (ax > az) {
            largest = ax;
            vec_set_xyz(&out->axis, out->dir.x, 0.0f, 0.0f);
        } else {
            largest = az;
            vec_set_xyz(&out->axis, 0.0f, 0.0f, out->dir.z);
            out->axis_z = out->dir.z;
        }
    } else {
        if (ay > az) {
            largest = ay;
            vec_set_xyz(&out->axis, 0.0f, out->dir.y, 0.0f);
        } else {
            largest = az;
            vec_set_xyz(&out->axis, 0.0f, 0.0f, out->dir.z);
            out->axis_z = out->dir.z;
        }
    }
    mathutil_vec_normalize_len(&out->axis);

    x = obj->momentum.x;
    if (float_is_nonfinite(x) || float_is_nonfinite(y = obj->momentum.y) || float_is_nonfinite(z = obj->momentum.z)) {
        out->speed = 0.0f;
    } else {
        out->speed = mathutil_sqrt(mathutil_sum_of_sq_3(x, y, z)) / obj->mass;
    }
    mathutil_mtxA_tf_vec(&out->axis, &out->axis);
    mathutil_mtxA_pop();
    return PPC_FABS(largest);
}

/* fzgx:end car_phys_calc_contact_axis */

/* fzgx:begin car_phys_update_restart */
#include "mathutil_lc.h"

s32 car_phys_update_restart(CarBody *body) {
    u32 timer;
    Vec3 restart_pos;
    s32 i;

    if (body->collision_ignore_timer != 0) {
        body->collision_ignore_mask = -1;
        body->collision_ignore_timer--;
    }
    if (body->restart_timer != 0) {
        body->collision_ignore_mask = -1;
        body->collision_ignore_timer = 60;
        body->restart_timer--;
        if (body->restart_timer == 179 && body->camera_slot != -1) {
            if ((body->flags & (BODY_CPU | BODY_CPU_CONTROL)) == 0) {
                sound_se_play(SE_RESTART_1);
            }
        }
        if (body->restart_timer == 170 && body->camera_slot != -1) {
            if ((body->flags & (BODY_CPU | BODY_CPU_CONTROL)) == 0) {
                sound_se_play(SE_RESTART_2);
            }
        }
        if (body->restart_timer == 20 && body->camera_slot != -1) {
            if ((body->flags & (BODY_CPU | BODY_CPU_CONTROL)) == 0) {
                sound_se_play(SE_RESTART_4);
            }
        }
        if (body->restart_timer == 0) {
            if (body->camera_slot != -1) {
                if ((body->flags & (BODY_CPU | BODY_CPU_CONTROL)) == 0) {
                    sound_se_play(SE_RESTART_5);
                }
            }
            if (body->camera_slot != -1) {
                if ((body->flags & (BODY_CPU | BODY_CPU_CONTROL)) == 0) {
                    sound_se_play(SE_RESTART_3);
                }
            }
            if (body->camera_slot != -1) {
                if ((body->flags & (BODY_CPU | BODY_CPU_CONTROL)) == 0) {
                    sound_se_play(SE_CALL_RESTART);
                }
            }
        }
        if ((body->flags & BODY_TIME_UP) != 0) {
            body->restart_timer = 0;
            mathutil_mtxA_push();
            mathutil_mtxA_from_mtx(body->mtx);
            psvec_set(&body->pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
            psvec_set(&body->prev_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
            mathutil_mtxA_set_translate_at(&mathutilData->mtxA[0][0], 0.0f, 0.0f, 0.0f);
            mathutil_mtxA_to_mtx(body->body_mtx);
            mathutil_mtxA_to_mtx(body->prev_body_mtx);
            mathutil_mtxA_pop();
            if (body->camera_slot != -1) {
                if ((body->flags & (BODY_CPU | BODY_CPU_CONTROL)) == 0) {
                    sound_se_play(SE_RESTART_3);
                }
            }
        }
        timer = body->restart_timer;
        if (body->restart_timer == 0) {
            body->flags &= ~BODY_START_HOLD;
            return 0;
        } else {
            if (timer < 20) {
                body->flags |= BODY_START_HOLD;
                return 0;
            } else {
                if (timer < 150.0) {
                    if (timer == 149.0 && body->camera_slot != -1) {
                        if ((body->flags & (BODY_CPU | BODY_CPU_CONTROL)) == 0) {
                            sound_se_play(SE_MACHINE_LOST);
                        }
                    }
                    timer = body->restart_timer;
                    if (timer - 60 < 45.0f) {
                        body->restart_blend_speed -= 0.00049382716f;
                    } else {
                        body->restart_blend_speed += 0.00049382716f;
                    }
                    body->restart_blend += body->restart_blend_speed;
                    body->restart_blend = CLAMP_LOW_FIRST(body->restart_blend, 0.0f, 1.0f);
                    game_scene_work->scratchVec.x = body->restart_body_mtx[0][3];
                    game_scene_work->scratchVec.y = body->restart_body_mtx[1][3];
                    game_scene_work->scratchVec.z = body->restart_body_mtx[2][3];
                    restart_pos.x = body->restart_target_mtx[0][3];
                    restart_pos.y = body->restart_target_mtx[1][3];
                    restart_pos.z = body->restart_target_mtx[2][3];
                    mathutil_vec_lerp(&game_scene_work->scratchVec, &restart_pos, &body->pos, body->restart_blend);
                    mathutil_mtx_quat_slerp(&body->restart_body_mtx, body->restart_blend, &body->restart_target_mtx, &body->body_mtx);
                    body->body_mtx[0][3] = body->body_mtx[1][3] = body->body_mtx[2][3] = 0.0f;
                    mathutil_mtx_quat_slerp(&body->restart_mtx, body->restart_blend, &body->restart_target_mtx, &body->mtx);
                    body->mtx[0][3] = body->pos.x;
                    body->mtx[1][3] = body->pos.y;
                    body->mtx[2][3] = body->pos.z;
                    if (body->restart_timer == 20) {
                        body->pos.x = body->restart_target_mtx[0][3];
                        body->pos.y = body->restart_target_mtx[1][3];
                        body->pos.z = body->restart_target_mtx[2][3];
                        mathutil_mtx_copy_3x3(body->restart_body_mtx, body->body_mtx);
                        body->body_mtx[0][3] = body->body_mtx[1][3] = body->body_mtx[2][3] = 0.0f;
                        mathutil_mtx_copy(body->restart_mtx, body->mtx);
                        body->mtx[0][3] = body->pos.x;
                        body->mtx[1][3] = body->pos.y;
                        body->mtx[2][3] = body->pos.z;
                        car_phys_restart(body);
                        body->flags |= BODY_START_HOLD;
                        mathutil_mtxA_push();
                        mathutil_mtxA_translate_xyz(0.0f, 1.0f, 0.0f);
                        for (i = 0; i < 4; i++) {
                            psvec_set(&body->body_points[i].sweep_start, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                        }
                        car_phys_calc_course_push(body);
                        mathutil_mtxA_pop();
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    if (timer < 180) {
                        if (timer == 150.0) {
                            body->restart_blend_speed = body->restart_blend = 0.0f;
                            mathutil_mtx_copy_3x3(body->body_mtx, body->restart_body_mtx);
                            body->restart_body_mtx[0][3] = body->pos.x;
                            body->restart_body_mtx[1][3] = body->pos.y;
                            body->restart_body_mtx[2][3] = body->pos.z;
                            mathutil_mtx_copy(body->mtx, body->restart_mtx);
                            mathutil_mtxA_push();
                            car_calc_mtxA_from_restart_pos(body);
                            mathutil_mtxA_to_mtx(body->restart_target_mtx);
                            mathutil_mtxA_pop();
#if VERSION != VERSION_JPN
                            return 1;
#endif
                        }
#if VERSION == VERSION_JPN
                        return 0;
#endif
                    } else {
                        body->mtx[0][3] = body->pos.x;
                        body->mtx[1][3] = body->pos.y;
                        body->mtx[2][3] = body->pos.z;
                    }
                }
            }
        }
    }
    return 0;
}

/* fzgx:end car_phys_update_restart */

/* fzgx:begin car_phys_clear_course_state */
/* Clears a machine's track queries, curve cache and progress. */
void car_phys_clear_course_state(CarBody *car) {
    s32 i;
    TrackQuery *query;
    CarProgress *progress;

    for (i = 0; i < 4; i++) {
        query = car->track_queries[i];
        if (query != NULL) {
            memset(query, 0, sizeof(TrackQuery));
            query->cur = &query->results[0];
            query->prev = &query->results[1];
        }
    }
    if (car->curve_cache != NULL) {
        memset(car->curve_cache, 0, sizeof(CurveCache));
    }
    progress = car->progress;
    if (progress != NULL) {
        memset(progress, 0, offsetof(CarProgress, best_lap_index));
        progress->needs_sect_search = 0;
        progress->sects = progress->followed_sects;
        progress->sect_ratios = progress->followed_ratios;
        progress->in_sect[0] = -1;
        progress->followed_sects[0] = -1;
        progress->nearest_sects[0] = -1;
    }
}
/* fzgx:end car_phys_clear_course_state */
