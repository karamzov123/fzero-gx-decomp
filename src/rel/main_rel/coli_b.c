/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares, dot products and cross products of the math library's inline-asm kernels. */
#include "game/machine_parameters.h"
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

/* stcoli_unload */
typedef struct {
    f32 m[10];
    f64 d;
} Mtx;

/* coli_sweep_road */
typedef struct CarCornerPosView {
    unsigned char pad00[0x08];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    unsigned char pad14[0x30];
    f32 compression;
    f32 rest_length;
} CarCornerPosView;

/* coli_sweep_road */
/* coli_sweep_road */
typedef struct SweepStartDest {
    unsigned char pad00[0xc];
    Vec3 values;
} SweepStartDest;

/* coli_sweep_road */
typedef struct { f32 x, y, z, w; } Quat;


/* car_phys_update */
/* car_phys_collide_cars */
typedef struct ContactAxisOut {
    u8 pad0[0xc]; Vec3 dir; Vec3 axis; u8 pad24[0x30-0x24];
    f32 speed, axis_z;
} ContactAxisOut;

/* car_phys_end_frame */

/* car_phys_apply_steer_torque */
typedef struct {
    u32 flags;                   // 0x0
    u8 cleared_float_to_normal_force[0x5c - 0x4];
} Corner;

/* car_phys_apply_steer_torque */
typedef struct {
    u32 flags;                  // 0x0
    u8 index_to_grip_factor[0x14 - 0x4];
    f32 steer_torque;                    // 0x14
    f32 slide_steer_torque;                    // 0x18
    u8 pad_1c[0xa4 - 0x1c];
    f32 angular_momentum_y;                    // 0xa4
    u8 pad_a8[0x1f8 - 0xa8];
    f32 slide;                   // 0x1f8
    f32 steer;                   // 0x1fc
    u8 accel_brake_and_unread_float[0x20c - 0x200];
    f32 prev_steer;                   // 0x20c
    u8 points_to_thrust_cut_frames[0x244 - 0x210];
    Corner corner[4];           // 0x244
} ColObj;

/* car_phys_apply_angular_momentum */
typedef struct {
    f32 pad[43];
    f32 inertia_x;
    f32 inertia_y;
    f32 inertia_z;
} CarInertiaView;

/* car_phys_calc_draw_mtx */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} DrawMtxQuat;

/* car_phys_calc_draw_mtx */
typedef struct {
    f32 m[3][4];
} Mtx34;

/* car_phys_sweep_point */
struct PointSweepWords { u32 a[3]; };

/* car_phys_update_hover */
typedef struct CornerQuad {
    u8 corners[4];
} CornerQuad;

/* car_phys_update_hover */
typedef struct CornerQuads {
    CornerQuad quads[5];
} CornerQuads;

/* car_phys_update_wreck */
/* car_phys_calc_contact_axis */
typedef struct ContactAxisResult {
    u8 pad0[0xC];
    Vec3 dir;           /* 0x0C */
    Vec3 axis;          /* 0x18 */
    u8 pad24[0x30 - 0x24];
    f32 speed;          /* 0x30 */
    f32 axis_z;          /* 0x34 */
} ContactAxisResult;


extern void effect_car_spawn_mine_hit(s32, Vec3 *, Vec3 *, f32);
extern s16 stage_get_course_id(void);
extern CarProgress *car_get_progress(s32 index);
extern void *car_get_data(s8 index);
extern void car_calc_mtxA_from_restart_pos(void *);
extern void car_update_progress_without_race(CarBody *car, s32 reset);
extern u32 car_get_sect(u32 index);
extern u32 car_get_followed_sect(u32);
extern u32 car_get_nearest_sect(u32);
extern void sound_play_car_hit_se(s32, f32);
extern void RumbleSetUnlessRetired(int port, void *kind, void *frames);
extern void mathutil_mtx_quat_slerp(void *, f32, void *, void *);
extern void mathutil_mtxA_rigid_inv_tf_vec(void *, Vec3 *);
extern void mathutil_mtxA_to_quat(DrawMtxQuat *);
extern void mathutil_quat_from_axis_angle(void *, void *, s32);
extern void mathutil_quat_from_two_vecs(void *, void *, void *);
extern void mathutil_quat_slerp(DrawMtxQuat *, DrawMtxQuat *, DrawMtxQuat *, f32);
#include "game/story_progress.h"
extern const f32 car_enlarged_scales[4];
extern f32 mathutil_sin(s32);
extern void mathutil_sin_cos(s16, f32 *);
extern void mathutil_vec_lerp(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern void mathutil_vec_set_len(void *, void *, f32);
extern void mathutil_mtxA_normalize_axes(void);
extern void * mathutil_mtxA_get_3x3(void *);
extern void * mathutil_mtx_copy_3x3(void *, void *);
extern void mathutil_mtxA_rigid_invert(void);
extern void mathutil_mtxA_tf_point_xyz(Vec3 *, f32, f32, f32);
#include "game/game_main.h"
/* One collision contact (hit or candidate) of the collision work area, 0x48 bytes. */


/* One probe record of the collision work area, 0x80 bytes. */


/* One box volume of the collision work area, 0x40 bytes. */


/* The collision state block of the work area (0x1B0 bytes in); coli_get_state returns its address. */


/* The collision work area that game_scene_work points to. */


#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_from_quat(void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
void stcoli_load(s32 course, s32 load_skeletons);
void coli_test_flat_road(void);
void stcoli_preload(s32 stage, int async);
void *stcoli_get_cpu_zones(void);
void stcoli_patch_sect_joins(s32 index);
ColiState *coli_get_state(void);
s32 coli_sweep_course(Vec3 *end, Vec3 *start, f32 *outT, Vec3 *outNrm, u32 flags, s32 *sects, s32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache, CarBody *racer);
s32 coli_touch_surfaces(Vec3 *end_pos, Vec3 *start_pos, s32 mask, s32 sect);
s32 coli_walk_to_sect(Vec3 *pos, f32 *ratio, s32 idx, s32 *branch, s32 strict);
f32 coli_get_sect_ratio(Vec3 *pos, s32 idx, s32 branch);
u32 coli_sweep_road(Vec3 *end, Vec3 *start, u32 flags, s32 *sects, u32 corrections, TrackQuery *ctx, CurveCache *curve_cache);
void coli_calc_road_frames(s32 index, f32 t, void *curve_cache);
s32 coli_find_nearest_branch(Vec3 *pos);
int coli_is_sect_range_joined_within(int a, int b, int count, f32 threshold);
int coli_is_sect_range_joined(int current, int next, int limit);
int coli_is_sect_range_without_cylinder_change(int a, int b, int c);
int coli_is_branch_count_monotonic(int first, int second, int count, int no_rise);
int coli_is_sect_range_without_split(int a, int b, int c);
int coli_is_sect_range_without_merge(int a, int b, int c);
void coli_test_no_road(Vec3 *end, Vec3 *start, u32 flags, void *node, Vec3 *corrections, void *ctx, void *curve_scratch, s32 sect, f32 curve_cache);
u32 coli_get_trigger_area_flags(void *pos, u32 mask);
u32 coli_get_draw_area_flags(void *pos, u32 mask);
f32 coli_calc_lineseg_lineseg_distance_sq(Vec3 *p1, Vec3 *p2, Vec3 *p3, Vec3 *p4, Vec3 *outA, Vec3 *outB);
int coli_find_sect_near_start(void *pos, f32 *out);
s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio);
s32 coli_find_sect_on_branch(Vec3 *pos, f32 *out_ratio, s32 index, s32 branch, Vec3 *out_pos);
s32 coli_find_sect_at_distance(f32 *out, s32 start, f32 x);
s32 coli_follow_sect_or_keep(void *point, f32 *ratio, s32 index);
s32 coli_follow_sect(Vec3 *pos, f32 *ratio, intptr_t index);
s32 coli_check_in_sect(Vec3 *pos, s32 idx, s32 branch);
void coli_draw_no_road(void *self, void *frame, f32 t);
void coli_draw_road_line(uintptr_t road_scale, f32 left, f32 right);
void coli_draw_surface_strip(void *self, void *frame, f32 t);
void coli_draw_cylinder_road(void *entity, Vec3 *scale, f32 t);
s32 coli_pass_time_extension_gate(Vec3 *start, Vec3 *end, u32 *mask);
void car_phys_init(CarBody *obj, MachineParameterRecord *desc);
void car_phys_sim_accel(MachineParameterRecord *ctrl, f32 *engine_speed, f32 *speed);
void car_phys_apply_balance(MachineParameterRecord *p, f32 balance);
void car_phys_set_params(CarBody *self, MachineParameterRecord *source);
void car_phys_reset(CarBody *self, int keep);
void car_phys_reset_at_speed(CarBody *self, f32 value);
void car_phys_clear_track_query(TrackQuery *self);
void car_phys_clear_curve_cache(void *self);
void car_phys_reset_progress(CarProgress *self, int value);
void car_phys_update(CarBody *b);
s32 car_phys_collide_cars(CarBody *car_a, CarBody *car_b);
int car_phys_check_restart(CarBody *self, int force);
void car_phys_end_frame(CarBody *car);
int car_phys_take_damage(CarBody *self, f32 value);
void car_phys_crash(CarBody *self);
void car_phys_finish_race(CarBody *self);
s32 car_phys_sweep_spheres(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, f32 *out, s32 *flag, f32 p, f32 q);
f32 car_phys_apply_steer_torque(ColObj *p);
void car_phys_apply_drive(CarBody *p, void *momentum, f32 steer_torque);
void car_phys_update_drift_flags(CarBody *self);
s32 car_phys_calc_course_push(CarBody *m);
void car_phys_collide_course(CarBody *obj);
f32 car_phys_calc_drive_force(CarBody *car, f32 forward, f32 side, f32 slip);
f32 car_phys_apply_corner_grip(CarBody *car, CarCorner *corner, f32 yaw_momentum);
void car_phys_move_ground_point(CarBody *obj);
s32 car_phys_probe_ground(CarBody *car);
void car_phys_hit_mine(CarBody *r);
void car_phys_check_surfaces(CarBody *self);
void car_phys_update_attacks(CarBody *self);
void car_phys_begin_frame(CarBody *p, u32 *out, void *normal);
void car_phys_apply_angular_momentum(CarInertiaView *body, Vec3 *src, f32 bias);
void car_phys_apply_torque(CarBody *self, Vec3 *vec, void *force);
void car_phys_apply_gravity_and_align(CarBody *p);
void car_phys_apply_drag(CarBody *p);
void car_phys_update_air_pitch(CarBody *p);
void car_phys_calc_tilt_mtx(CarBody *self);
void car_phys_calc_draw_mtx(CarBody *m);
void car_phys_limit_angular_momentum(CarBody *obj);
void car_phys_align_to_ground(CarBody *self);
void car_phys_reward_destroy(CarBody *self);
void car_phys_reward_boost(CarBody *self);
f32 car_phys_get_hit_power(CarBody *self, int other_is_boosting);
s32 car_phys_sweep_course(void *self, Vec3 *end, Vec3 *start, void *a, u32 b, f32 *outF);
void car_phys_calc_corner_pos(void *car, CarCornerPosView *self);
void car_phys_set_sweep_start(CarBody *self, SweepStartDest *dest);
int car_phys_sweep_center(CarBody *self, void *start, TrackQuery *query, u32 mask, Vec3 *out0, Vec3 *out1);
int car_phys_sweep_point(CarBody *car, u8 *point, TrackQuery *query, u32 flags, Vec3 *corrections, u32 **links, u32 *masks, u32 mask_bit);
void car_phys_update_hover_corner(CarBody *body, CarCorner *wheel);
s32 car_phys_update_hover(CarBody *racer, Vec3 *normal);
f32 car_phys_get_road_heading_cos(void *car);
void car_phys_apply_start_shake(CarBody *self);
void car_phys_throw_wreck(CarBody *obj);
void car_phys_update_wreck(CarBody *p);
void car_phys_update_car_ahead_dir(CarBody *self, CarBody *other, f32 distance);
f32 car_phys_calc_contact_axis(CarBody *obj, ContactAxisResult *out, Vec3 *src);
s32 car_phys_update_restart(CarBody *m);
void car_phys_clear_course_state(CarBody *car);

static inline f32 car_phys_vec_len_sq(const Vec3 *v)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

static inline f32 car_phys_vec_len(const Vec3 *v)
{
    return mathutil_sqrt(car_phys_vec_len_sq(v));
}

static inline f32 car_phys_vec_distance(Vec3 *a, Vec3 *b)
{
    return mathutil_sqrt(mathutil_vec_distance_sq(a, b));
}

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
    car_phys_set_params((void *)obj, desc);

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
        len = car_phys_vec_len(&pt->pos);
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
    car_phys_reset((CarBody *)obj, 1);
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
    bit = obj->flags& 1;
    count = obj->restart_count;
    mathutil_mtxA_push();
    mathutil_mtxA_from_mtx((void *)((uintptr_t)obj + 0x594));
    car_phys_reset((CarBody *)obj, 0);
    obj->restart_timer = timer;
    obj->flags|= 0x400;
    obj->run_frames = 60;
    obj->restart_count = count + 1;
    obj->flags|= bit;
    half = obj->max_energy / 2.0f;
    if (energy <= half) {
        obj->energy = half;
    } else {
        obj->energy = energy;
    }
    car_update_progress_without_race((CarBody *)obj, 1);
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

    *engine_speed = total - ((((f32)((delta)) * ((falloff)))));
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

    *speed = *speed + ((((f32)(1000.0f) * ((delta))))) / ctrl->weight;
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

void car_phys_apply_balance(MachineParameterRecord *p, f32 balance) {
    f32 a;
    f32 b;
    f32 d;
    f32 t;
    f32 k;
    f32 r;
    f32 m;
    f32 x;
    s32 flag;
    f32 scale;

    flag = 1;
    d = balance - 0.5f;
    if (d > 0.0f) {
        b = 0.0f;
        a = 1.0f;
        x = p->slip_scale;
        if (x > 1.0f) {
            p->slip_scale = x - 1.8f * (x * d);
        }
    } else {
        x = p->slip_scale;
        a = 0.0f;
        b = 1.4f;
        if (x < 1.0f) {
            p->slip_scale = x - 2.0f * ((2.0f - x) * d);
        } else if (x < 1.5f) {
            p->slip_scale = x - 1.2f * (x * d);
        } else {
            p->slip_scale = x - (1.2f - (x - 1.5f)) * (x * d);
        }
        if (p->slip_scale > 2.3f) {
            p->slip_scale = 2.3f;
        }
    }

    if (d < 0.0f && p->accel_power >= 0.5f && p->top_speed_factor <= 0.2f) {
        flag = 0;
    }

    t = d * PPC_FABS(a - p->top_speed_factor);
    if (d > 0.0f) {
        k = 1.0f;
        if (p->accel_power < 0.4f) {
            k = 3.2f;
        } else if (p->accel_power >= 0.5f) {
            if (p->top_speed_factor < 0.15f) {
                k = 0.0f;
            } else {
                k = -0.25f;
            }
        }
        t *= 0.16f * k;
    } else {
        r = (p->top_speed_factor - 0.12f) / 0.08f;
        if (r > 1.0f) {
            r = 1.0f;
        }
        t *= 0.45f * (0.4f + 0.2f * r);
    }

    x = p->accel_power;
    if (x > 0.6f && d < 0.0f) {
        p->accel_power = x + (2.0f * d) * PPC_FABS(0.7f - x);
    } else {
        p->accel_power += 0.6f * (-d * PPC_FABS(b - x));
    }

    if (p->accel_power < 0.4f) {
        m = 1.0f;
        if (p->accel_power < 0.31f) {
            t *= 1.5f;
            m = 1.5f;
        }
        if (p->side_speed_drag > 0.03f) {
            m *= 1.5f;
        }
        if (d < 0.0f) {
            m *= 2.0f;
        }
        p->side_speed_drag -= PPC_FABS(0.7f * (m * (p->side_speed_drag * d)));
        if (p->side_speed_drag < 0.01f) {
            p->side_speed_drag = 0.01f;
        }
    }

    if (p->weight < 700.0f && p->accel_power > 0.7f) {
        p->accel_power = 0.7f;
    }

    p->top_speed_factor += t;
    if (d > 0.0f) {
        p->steer_torque *= 1.0f - 0.6f * d;
    } else {
        p->steer_torque *= 1.0f - 0.2f * d;
    }

    scale = 1.0f;
    p->grip_limit = p->grip_limit * (scale + 0.25f * d);
    p->drift_grip_limit = p->drift_grip_limit * (scale + 0.25f * d);

    if (flag) {
        p->boost_power *= scale + 0.1f * d;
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
    if (source->body_flags & 1) {
        self->flags |= 0x100;
    } else {
        self->flags &= ~0x100;
    }
    if (source->body_flags & 2) {
        self->flags |= (1u << 31);
    } else {
        self->flags &= 0x7fffffff;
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
    f32 zero;

    self->momentum.x = 0.0f;
    self->momentum.y = 0.0f;
    self->momentum.z = 0.0f;
    self->steer_momentum_x = 0.0f;
    self->steer_momentum_y = 0.0f;
    self->steer_momentum_z = 0.0f;
    self->local_momentum_x = 0.0f;
    self->local_momentum_y = 0.0f;
    self->local_momentum_z = 0.0f;
    self->angular_momentum.x = 0.0f;
    self->angular_momentum.y = 0.0f;
    self->angular_momentum.z = 0.0f;
    self->course_push.x = 0.0f;
    self->course_push.y = 0.0f;
    self->course_push.z = 0.0f;
    self->push_min.x = 0.0f;
    self->push_min.y = 0.0f;
    self->push_min.z = 0.0f;
    self->push_max.x = 0.0f;
    self->push_max.y = 0.0f;
    self->push_max.z = 0.0f;
    self->cleared_float_a = 0.0f;
    self->cleared_float_b = 0.0f;
    self->cleared_float_c = 0.0f;
    self->wreck_angular_momentum_sum.x = 0.0f;
    self->wreck_angular_momentum_sum.y = 0.0f;
    self->wreck_angular_momentum_sum.z = 0.0f;
    self->wreck_angular_momentum.x = 0.0f;
    self->wreck_angular_momentum.y = 0.0f;
    self->wreck_angular_momentum.z = 0.0f;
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
    self->energy = (f32)self->max_energy;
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

        *(Quat *)self->draw_quat = identity;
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
    if (self->kind > 40) {
        mathutil_mtxA_translate_xyz(0.0f, 0.5f, 0.0f);
    }
    mathutil_mtxA_to_mtx(self->mtx);
    mathutil_mtxA_to_mtx(self->restart_mtx);
    mathutil_mtxA_pop();

    self->engine_speed = 0.0f;
    self->boost_thrust = 0.0f;
    self->thrust_cut_timer = 0;
    self->thrust_cut_frames = 0;
    self->effect_pos_x.x = 0.0f;
    self->effect_pos_x.y = 0.0f;
    self->effect_pos_x.z = 0.0f;
    if (keep) {
        self->flags &= 0x24000300;
        self->restart_count = 0;
        self->max_speed = 0.0f;
        self->destroy_count = 0;
        self->wall_hit_frames = 0;
        self->boost_count = 0;
    } else {
        self->flags &= 0x24010300;
        self->flags2 &= 1;
    }
    self->flags2 &= ~0x3B0;

    /* WARNING: compiler-diff device, not original code: `zero = zero` keeps the variable from being replaced by a
     * hoisted constant, which would take f31 instead of retail's f22. */
    zero = 0.0f;
    for (i = 0; i < 4; i++, zero = zero) {
        CarCorner *corner = &self->corners[i];
        BodyPoint *sub = &self->body_points[i];

        corner->flags = 0;
        corner->compression = zero;
        corner->normal_force = zero;
        mathutil_mtxA_tf_point(&corner->pos, &corner->prev_pos);
        mathutil_mtxA_tf_point(&corner->pos, &corner->contact);
        corner->force.x = zero;
        corner->force.y = zero;
        corner->force.z = zero;
        mathutil_mtxA_tf_vec_xyz(&corner->hit_normal, zero, 1.0f, zero);
        mathutil_mtxA_tf_vec_xyz(&corner->normal, 0.0f, 1.0f, 0.0f);
        mathutil_mtxA_tf_point_xyz(&sub->sweep_start, 0.0f, 0.1f, 0.0f);
        mathutil_mtxA_tf_point(&sub->pos, &sub->world_pos);
        sub->push.x = zero;
        sub->push.y = zero;
        sub->push.z = zero;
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

    factor = value / (216.0);
    amount = factor * self->mass;
    car_phys_reset((void *)self, 1);
    if ((0.0f) != value) {
        mathutil_mtxA_tf_vec_xyz(&self->momentum.x, (0.0f), (0.0f), -amount);
        one = (1.0f);
        self->engine_speed = value / (200.0f);
        self->flags |= 0x400;
        self->accel = one;
        self->run_frames = 0x5a;
    }
    car_update_progress_without_race((CarBody *)self, 1);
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
void car_phys_clear_curve_cache(void *self) {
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
            memset(self, 0, (uintptr_t)&((CarProgress *)0)->best_lap_index);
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

#define BODY_VA0(b) (&(b)->angular_momentum)

void car_phys_update(CarBody *b) {
    f32 yaw_momentum;
    f32 steer_torque;
    f32 inv;
    s32 i;
    Vec3 momentum;
    Vec3 hit;
    s32 found;
    u8 n;
    f32 z, y, x;
    f32 zero;

    if (car_phys_update_restart(b) != 0) {
        b->flags2 &= ~0x8;
        return;
    }
    b->flags2 |= 0x8;
    car_phys_begin_frame((void *)b, (void *)&found, (void *)&hit);
    if (car_phys_probe_ground((void *)b) != 0 && found != 0) {
        b->ground_normal = hit;
    }
    momentum = b->momentum;
    steer_torque = car_phys_apply_steer_torque((void *)b);
    car_phys_update_drift_flags((void *)b);
    yaw_momentum = BODY_VA0(b)->y;
    if (b->run_frames != 0) {
        for (i = 0; i < 4; i++) {
            car_phys_apply_corner_grip(b, &b->corners[i], yaw_momentum);
        }
    }
    if (b->flags & 0x4) {
        b->lateral_force *= 0.02f;
    }
    if (PPC_FABS(b->slide) > 0.009999999776482582) {
        b->lateral_force *= 0.04f;
    }
    car_phys_apply_drive((void *)b, &momentum, steer_torque);
    car_phys_limit_angular_momentum((void *)b);
    mathutil_mtxA_from_mtx(b->body_mtx);
    car_phys_update_air_pitch((void *)b);
    car_phys_apply_gravity_and_align((void *)b);
    car_phys_apply_drag((void *)b);
    inv = 1.0f / b->mass;
    psvec_scale_add(&b->pos, &b->momentum, inv, &b->pos);
    car_phys_hit_mine((void *)b);
    mathutil_mtxA_set_translate(&b->pos);
    car_phys_apply_angular_momentum((void *)b, (void *)(BODY_VA0(b)), 0.0f);
    zero = 0.0f;
    car_phys_set_mtxA_translate(zero, zero, zero);
    mathutil_mtxA_to_mtx(b->body_mtx);
    if (b->flags & 0x2000) {
        b->flags |= 0x80000;
    }
    if (b->flags & 0x8000) {
        b->flags &= ~0x180000;
    }
    if (b->flags & 0x400) {
        n = b->run_frames;
        if (n < 30) {
            if (n % 6 == 0) {
                car_phys_apply_start_shake((void *)b);
            }
        } else if (n < 90) {
            zero = 0.0f;
            BODY_VA0(b)->x = zero;
            BODY_VA0(b)->y = zero;
            BODY_VA0(b)->z = zero;
        }
    }
    if (((CarBody *)b)->wall_hit_timer != 0) {
        ((CarBody *)b)->wall_hit_timer--;
    }
    b->flags &= ~0x03803000;
    ((CarBody *)b)->unread_reset_float = 200.0f;
    car_phys_move_ground_point((void *)b);
}
#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
#undef BODY_VA0
/* fzgx:end car_phys_update */

/* fzgx:begin car_phys_collide_cars */
#define CLEAR_PAIR() do { car_a->collision_ignore_mask &= ~(0x80000000U >> car_b->index); car_b->collision_ignore_mask &= ~(0x80000000U >> car_a->index); } while (0)

s32 car_phys_collide_cars(CarBody *car_a, CarBody *car_b) {
    f32 bounce_a, bounce_b, cos_a, cos_b, impulse_scale_a, impulse_scale_b, mass_a, mass_b, power_a, power_b, scratch, other_scratch, scratch_value;
    f32 radius_a, radius_b;
    f32 scale_a, scale_b, offset_a, impulse_ratio;
    int colliding, both_cpu, destroyed_a, destroyed_b, a_takes_damage, b_takes_damage;
    ContactAxisOut contact_a;
    ContactAxisOut contact_b;
    Vec3 hit_pos_a, hit_pos_b, start_a, start_b, momentum_a, momentum_b, normal;
    Vec3 impulse_a, impulse_b, midpoint, hit_axis, scaled_impulse, half_normal, local_impulse;
    f32 hit_time;
    s32 no_motion;

    if ((car_a->flags2 | car_b->flags2) & 0x10) return 0;
    if (car_a->flags & 0x20000000) {
        if (car_a->kind >= 2) scale_a = 1.0f;
        else scale_a = car_enlarged_scales[car_a->kind*2+1];
        radius_a = car_a->collision_radius*scale_a;
        radius_a = 0.800000012f * radius_a;
        mass_a = car_a->mass;
    } else { radius_a = car_a->collision_radius; mass_a = car_a->mass; }
    if (car_b->flags & 0x20000000) {
        if (car_b->kind >= 2) scale_b = 1.0f;
        else scale_b = car_enlarged_scales[car_b->kind*2+1];
        radius_b = car_b->collision_radius*scale_b;
        radius_b = 0.800000012f * radius_b;
        mass_b = car_b->mass;
    } else { radius_b = car_b->collision_radius; mass_b = car_b->mass; }
    scratch_value = car_phys_vec_distance(&car_a->pos, &car_b->pos);
    if (scratch_value > radius_b + (radius_a + (car_a->speed/((f64)(216.0)) + car_b->speed/((f64)(216.0))))) {
        CLEAR_PAIR();
        return 0;
    }
    car_phys_update_car_ahead_dir((void *)(car_a),(void *)(car_b),scratch_value);
    car_phys_update_car_ahead_dir((void *)(car_b),(void *)(car_a),scratch_value);
    scratch_value = car_phys_vec_distance(&car_a->frame_start_pos,&car_a->pos);
    if (scratch_value > ((f64)(13.888888888888889))) {
        psvec_sub(&car_a->pos, &car_a->frame_start_pos, &start_a);
        mathutil_vec_set_len(&start_a,&start_a,13.8888893f);
        psvec_add(&car_a->pos, &start_a, &start_a);
        mathutil_vec_set_len(&car_a->momentum, &momentum_a, (((f64)(13.888888888888889))*mass_a));
    } else { start_a = car_a->frame_start_pos; momentum_a = car_a->momentum; }
    scratch_value = car_phys_vec_distance(&car_b->frame_start_pos,&car_b->pos);
    if (scratch_value > ((f64)(13.888888888888889))) {
        psvec_sub(&car_b->pos, &car_b->frame_start_pos, &start_b);
        mathutil_vec_set_len(&start_b,&start_b,13.8888893f);
        psvec_add(&car_b->pos, &start_b, &start_b);
        mathutil_vec_set_len(&car_b->momentum, &momentum_b, (((f64)(13.888888888888889))*mass_b));
    } else { start_b = car_b->frame_start_pos; momentum_b = car_b->momentum; }
    if (!car_phys_sweep_spheres((void *)&start_a,(void *)&car_a->pos,(void *)&start_b,(void *)&car_b->pos,(void *)&hit_time,(void *)&no_motion,radius_a,radius_b)) {
        if (!no_motion) { CLEAR_PAIR(); }
        return 0;
    }
    other_scratch = radius_a+radius_b;
    hit_time = 1.0f-hit_time;
    mathutil_vec_lerp(&start_a, &car_a->pos, &hit_pos_a, hit_time);
    mathutil_vec_lerp(&start_b, &car_b->pos, &hit_pos_b, hit_time);
    scratch = car_phys_vec_distance(&hit_pos_a,&hit_pos_b);
    colliding = 0;
    if (scratch < other_scratch && scratch > 1.1920929e-07f) colliding = 1;
    if (colliding) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(car_a->collision_ignore_mask, (car_b->index+1)&31, 31, 31) || PPC_RLWNM(car_b->collision_ignore_mask, (car_a->index+1)&31, 31, 31)) colliding = 0;
    } else { CLEAR_PAIR(); }
    if (colliding) {
        psvec_sub(&hit_pos_b,&hit_pos_a,&normal);
        mathutil_vec_normalize_len((void *)&normal);
        {
            f32 offsetB = 0.5f*((0.00999999978f+other_scratch)-scratch);
            offset_a = -offsetB;
            psvec_scale_add(&hit_pos_a,&normal,offset_a,&car_a->pos);
            psvec_scale_add(&hit_pos_b,&normal,offsetB,&car_b->pos);
        }
        psvec_add(&car_a->pos,&car_b->pos,&midpoint);
        psvec_scale(&midpoint,0.5f,&midpoint);
        other_scratch = car_phys_calc_contact_axis((void *)(car_a),(void *)&contact_a,(void *)&midpoint);
        scratch_value = car_phys_calc_contact_axis((void *)(car_b),(void *)&contact_b,(void *)&midpoint);
        if (other_scratch > scratch_value) hit_axis = contact_a.axis;
        else { hit_axis.x = -contact_b.axis.x; hit_axis.y = -contact_b.axis.y; hit_axis.z = -contact_b.axis.z; }
        other_scratch = car_phys_vec_len(&momentum_a);
        if (other_scratch > 1.1920929e-07f) scratch = other_scratch*(mathutil_vec_cos_between_unchecked(&hit_axis,&momentum_a)/mass_a);
        else scratch = 0.0f;
        other_scratch = car_phys_vec_len(&momentum_b);
        if (other_scratch > 1.1920929e-07f) scratch_value = other_scratch*(mathutil_vec_cos_between_unchecked(&hit_axis,&momentum_b)/mass_b);
        else scratch_value = 0.0f;
        impulse_ratio = (2.0f*(scratch-scratch_value))/(mass_a+mass_b);
        car_a->engine_speed += 800.0f*(contact_a.axis_z*impulse_ratio);
        car_b->engine_speed += 800.0f*(contact_b.axis_z*impulse_ratio);
        scratch_value = car_a->engine_speed;
        if (scratch_value < 0.0f) car_a->engine_speed = 0.0f;
        scratch_value = car_b->engine_speed;
        if (scratch_value < 0.0f) car_b->engine_speed = 0.0f;
        {
        scratch = mass_a*impulse_ratio;
        other_scratch = -mass_b*impulse_ratio;
        power_a = car_phys_get_hit_power((void *)(car_a),car_b->flags&0x200);
        power_b = car_phys_get_hit_power((void *)(car_b),car_a->flags&0x200);
        if (car_a->flags&0x80) { power_a *= 1.5f; power_b *= 1.20000005f; }
        if (car_b->flags&0x80) { power_b *= 1.5f; power_a *= 1.20000005f; }
        impulse_scale_a = power_b*(other_scratch*mass_a);
        impulse_scale_b = power_a*(scratch*mass_b);
        }
        psvec_scale(&normal,impulse_scale_a,&impulse_a);
        psvec_scale(&normal,impulse_scale_b,&impulse_b);
        scaled_impulse.x = 0.949999988f*(impulse_a.x*car_a->ground_normal.x);
        scaled_impulse.y = 0.949999988f*(impulse_a.y*car_a->ground_normal.y);
        scaled_impulse.z = 0.949999988f*(impulse_a.z*car_a->ground_normal.z);
        psvec_sub(&impulse_a,&scaled_impulse,&impulse_a);
        scaled_impulse.x = 0.949999988f*(impulse_b.x*car_b->ground_normal.x);
        scaled_impulse.y = 0.949999988f*(impulse_b.y*car_b->ground_normal.y);
        scaled_impulse.z = 0.949999988f*(impulse_b.z*car_b->ground_normal.z);
        psvec_sub(&impulse_b,&scaled_impulse,&impulse_b);
        *(&car_a->unread_push) = impulse_a; *(&car_b->unread_push) = impulse_b;
        if ((car_a->flags|car_b->flags)&0x20008) bounce_a = bounce_b = 1.5f;
        else bounce_a = bounce_b = 2.20000005f;
        if (car_a->flags&0x20000000) bounce_a = 1.0f;
        if (car_b->flags&0x20000000) bounce_b = 1.0f;
        psvec_scale(&impulse_a,bounce_a,&scaled_impulse);
        if (car_phys_vec_len(&car_a->momentum) > 0.100000001f &&
            car_phys_vec_len(&impulse_a) > 0.100000001f) {
            cos_a = mathutil_vec_cos_between_unchecked(&car_a->momentum,&impulse_a);
            if (cos_a > 0.0f) cos_a = 0.0f;
            scratch_value = 0.699999988f*cos_a;
            cos_a = 1.0f + scratch_value;
            psvec_scale(&scaled_impulse,cos_a,&scaled_impulse);
        }
        psvec_add(&scaled_impulse,&momentum_a,&car_a->momentum);
        psvec_scale(&impulse_b,bounce_b,&scaled_impulse);
        if (car_phys_vec_len(&car_b->momentum) > 0.100000001f &&
            car_phys_vec_len(&impulse_b) > 0.100000001f) {
            cos_b = mathutil_vec_cos_between_unchecked(&car_b->momentum,&impulse_b);
            if (cos_b > 0.0f) cos_b = 0.0f;
            scratch_value = 0.699999988f*cos_b;
            cos_b = 1.0f + scratch_value;
            psvec_scale(&scaled_impulse,cos_b,&scaled_impulse);
        }
        psvec_add(&scaled_impulse,&momentum_b,&car_b->momentum);
        mathutil_mtxA_push();
        destroyed_a = 0;
        destroyed_b = 0;
        if ((car_a->flags&0x200) && (car_b->flags&0x200)) both_cpu = 1; else both_cpu = 0;
        a_takes_damage = b_takes_damage = 1;
        if (!(car_a->flags&0x200)) {
            if ((car_b->flags&0x200) && (car_a->flags&0x20008) && !(car_b->flags&0x20008)) a_takes_damage = 0;
        } else {
            if (!(car_b->flags&0x200) && (car_b->flags&0x20008) && !(car_a->flags&0x20008)) b_takes_damage = 0;
        }
        mathutil_mtxA_from_mtx(car_a->body_mtx);
        psvec_scale(&normal,-0.5f,&half_normal);
        mathutil_mtxA_rigid_inv_tf_vec(&half_normal,&half_normal);
        mathutil_mtxA_rigid_inv_tf_vec(&impulse_a,&local_impulse);
        car_a->tilt_impulse_x += local_impulse.x;
        car_a->tilt_impulse_z += local_impulse.z;
{
        f32 damage0;
        damage0 = (power_b*(0.00200000009f*car_phys_vec_len(&impulse_a)))/power_a;
        if (both_cpu) damage0 *= 0.00100000005f;
        if (car_b->flags&0x80) damage0 *= 0.300000012f;
        if (a_takes_damage && !car_a->collide_damage_timer && car_phys_take_damage((void *)(car_a),damage0)) destroyed_a = 1;
        RumbleSetUnlessRetired(car_a->port,(void *)4,(void *)12);
        mathutil_mtxA_from_mtx(car_b->body_mtx);
        psvec_scale(&normal,0.5f,&half_normal);
        mathutil_mtxA_rigid_inv_tf_vec(&half_normal,&half_normal);
        mathutil_mtxA_rigid_inv_tf_vec(&impulse_b,&local_impulse);
        car_b->tilt_impulse_x += local_impulse.x;
        car_b->tilt_impulse_z += local_impulse.z;
        scratch_value = (power_a*(0.00200000009f*car_phys_vec_len(&impulse_b)))/power_b;
        if (both_cpu) scratch_value *= 0.00100000005f;
        if (car_a->flags&0x80) scratch_value *= 0.300000012f;
        if (b_takes_damage && !car_b->collide_damage_timer && car_phys_take_damage((void *)(car_b),scratch_value)) destroyed_b = 1;
        if (destroyed_a) {
            car_phys_reward_destroy((void *)(car_b));
            if (car_b->camera_slot != -1 && !(car_b->flags&0x4000200)) sound_se_play(0xa9092100);
        }
        if (destroyed_b) {
            car_phys_reward_destroy((void *)(car_a));
            if (car_a->camera_slot != -1 && !(car_a->flags&0x4000200)) sound_se_play(0xa9092100);
        }
        RumbleSetUnlessRetired(car_b->port,(void *)4,(void *)12);
        scratch_value = damage0+scratch_value;
        }
        if (scratch_value > ((f64)(0.40000000000000002))) {
            RumbleSetUnlessRetired(car_a->port,(void *)2,(void *)9);
            RumbleSetUnlessRetired(car_b->port,(void *)2,(void *)9);
        } else if (scratch_value > ((f64)(0.10000000000000001))) {
            RumbleSetUnlessRetired(car_a->port,(void *)3,(void *)9);
            RumbleSetUnlessRetired(car_b->port,(void *)3,(void *)9);
        }
        if (car_a->flags&0x80) car_a->energy = 0.0f;
        if (car_b->flags&0x80) car_b->energy = 0.0f;
        mathutil_mtxA_pop();
        car_a->flags |= 0x2000400; car_b->flags |= 0x2000400;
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
    if (self->flags & 0x800) {
        if (self->flags & 1) {
            result = 1;
        } else if (self->flags & 0x10000) {
            result = 1;
        }
        if (!(self->flags & 0x10000) && self->out_se_played == 0) {
#if VERSION != VERSION_JPN
            if (mode_current == 9 && (char)story_progress.chapter == 5) {
            } else if ((char)story_progress.chapter == 6) {
            } else
#else
            if (mode_current == 9 && (char)story_progress.chapter == 6) {
            } else
#endif
            if (self->camera_slot != -1 && !(self->flags & 0x04000200)) {
                sound_se_play(0xA9072100);
            }
            self->out_se_played = 1;
        }
    } else {
        test = self->flags & 0x80;
        if (test && self->out_se_played == 0 && !(self->flags & 0x10000)) {
            if (self->camera_slot != -1 && !(self->flags & 0x04000200)) {
                sound_se_play(0xA9072200);
            }
            self->out_se_played = 1;
        }
        if ((self->flags & 1) && test) {
            if ((self->flags & 0x02810000) || force) {
                result = 1;
            }
        }
    }
    if ((self->flags & 0x40000000) && (self->flags & 1)) {
        result = 1;
    }
    if (self->flags & 0x10000000) {
        result = 0;
    }
    return result;
}
#undef GAME_VEC3_H
#undef CarBody
#undef CLEAR_PAIR
#undef LENGTH
#undef DIST
/* fzgx:end car_phys_check_restart */

/* fzgx:begin car_phys_end_frame */
static void car_phys_update_speed(CarBody *car)
{
    f32 momentum_len;
    s32 below;

    if (car->flags & 0x8000) {
        car->speed = 0.0f;
    } else {
        momentum_len = car_phys_vec_len(&car->momentum);
        car->speed = 216.0 * (momentum_len / car->mass);
        if (car->speed > car->max_speed) {
            below = car->speed < 80.0f + car->max_speed;
            below |= car->speed < 1700.0f;
            below &= !(car->flags & 0x3800000);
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
        if ((car->flags & 0x80) && ((car->flags & 0x2800000) || contact != 0)) {
            car->restart_timer += 90.0;
        }
        if (car->flags & 0x40000000) {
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
    union {
        f64 d;
        u32 w[2];
    } cvt;

    if (!(car->flags2 & 8)) {
        return;
    }
    mathutil_mtxA_from_mtx(car->body_mtx);
    mathutil_mtxA_set_translate(&car->pos);
    if (car->wreck_timer != 0) {
        car_phys_update_wreck((void *)car);
    }
    if ((car->surface_flags >> 25) & 1) {
        car_phys_take_damage((void *)car, 0.33333334f);
        contact = 1;
        if ((car->flags2 & 0x200) && (car->flags & 0x80)) {
            car_phys_crash((void *)car);
        }
    }
    mathutil_mtxA_from_mtx(car->body_mtx);
    mathutil_mtxA_set_translate(&car->pos);
    for (i = 0; i < 4; i++) {
        CarCorner *w = &car->corners[i];
        BodyPoint *s = &car->body_points[i];
        w->prev_pos = w->contact;
        mathutil_mtxA_tf_point_xyz((void *)&w->contact, w->pos.x, w->pos.y + w->compression - w->rest_length, w->pos.z);
        s->sweep_start = s->world_pos;
        mathutil_mtxA_tf_point(s, &s->world_pos);
    }
    if (!(car->flags2 & 0x10)) {
        y = car->pos.y;
        if (y < -5000.0f || ((f32 *)stcoli_data->min_y)[0] - 900.0f > y) {
            car_phys_crash((void *)car);
        }
    }
    if (car->pos.y < -10000.0f) {
        car->pos.y = -10000.0f;
        zero = 0.0f;
        car->momentum.x = zero;
        car->momentum.y = zero;
        car->momentum.z = zero;
    }
    car_phys_calc_draw_mtx((void *)car);
    car_phys_update_speed(car);
    if (car_phys_check_restart((void *)car, 1) != 0) {
        car_phys_start_restart_timer(car, contact);
    } else {
        flags = car->flags;
        if (!(flags & 0x08000201)) {
            if ((flags & 0x80) && car->wreck_timer == 0) {
                car_phys_throw_wreck((void *)car);
            }
        } else if ((flags & 0x280) == 0x280) {
            speed = car->speed;
            if (speed < 10.0f) {
                zero = 0.0f;
                car->momentum.x = zero;
                car->momentum.y = zero;
                car->momentum.z = zero;
                car->pos = car->prev_pos;
                car->flags = car->flags | 0x08000000;
                car_data = ((Car *)car_get_data(car->index));
                if (!(car->flags2 & 0x80)) {
                    car->flags2 = car->flags2 | 0x100;
                    car_data->flags = car_data->flags | 0x200000;
                }
                car->flags2 = car->flags2 | 0x80;
                if (game_total_frame_count + car->index == 0) {
                    sound_se_play(0xA9092E00);
                    if (car->camera_slot != -1 && !(car->flags & 0x04000200)) {
                        sound_se_play(0xA9091200);
                    }
                }
            } else if (speed < 100.0f) {
                psvec_scale(&car->momentum, 0.95f, &car->momentum);
            } else if (speed < 400.0f) {
                psvec_scale(&car->momentum, 0.99f, &car->momentum);
            }
        }
    }
    if (car->car_ahead_timer == 0 && !(car->flags & 0x880)) {
        if (car_phys_vec_len(&car->car_ahead_dir) < 200.0f) {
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
    if ((self->flags & 0x200) == 0 && amount > 20.0f) {
        amount = 20.0f;
    }

    if (amount > 1.01f * self->max_energy) {
        amount = 1.01f * self->max_energy;
    }

    self->damage = amount;
    energy = self->energy - self->damage;
    self->energy = energy;
    if (energy < 0.0f) {
        if ((self->flags & 0x10080) != 0) {
            result = 0;
        } else {
            result = 1;
            self->no_damage_timer = 0x3c;
        }
        self->flags |= 0x80;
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

    result = (Car *)car_get_data(self->index);
    if ((self->flags2 & 0x10) == 0) {
        if ((s8)(u8)self->port != -1) {
            RumbleSetUnlessRetired((s8)(u8)self->port, (void *)(2), (void *)(0x1e));
        }
        zero = (0.0f);
        self->flags |= 0x800;
        self->flags |= 0x80;
        self->flags |= 0x800000;
        self->flags |= 0x40000000;
        self->flags2 |= 0x10;
        self->energy = zero;
        self->engine_speed = zero;
        self->momentum.x = zero;
        self->momentum.y = zero;
        self->momentum.z = zero;
        self->angular_momentum.x = zero;
        self->angular_momentum.y = zero;
        self->angular_momentum.z = zero;
        self->speed = zero;
        self->flags2 &= ~0x80;
        result->flags &= ~0x200000;
        result->flags |= 0x1000000;
    }
}
/* fzgx:end car_phys_crash */

/* fzgx:begin car_phys_finish_race */
void car_phys_finish_race(CarBody *self) {
    u16 value;
    f32 add;
    f32 elapsed;
    u32 delta;

    if ((self->flags & 0x10000) == 0) {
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
        if ((self->flags2 & 1) == 0) {
            self->points += 40;
        }
        if (self->flags & 0x80) {
            self->points += 25;
        }
        if (self->points > delta) {
            self->points -= delta;
        } else {
            self->points = 0;
        }
    }
    self->flags |= 0x10000;
}
/* fzgx:end car_phys_finish_race */

/* fzgx:begin car_phys_sweep_spheres */
s32 car_phys_sweep_spheres(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, f32 *out, s32 *flag, f32 p, f32 q) {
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

    if (1.1920929e-07f > len2) {
        *flag = 1;
        return 0;
    }

    dot = ux * dx + uy * dy + uz * dz;
    cterm = ux * ux + uy * uy + uz * uz - (p + q) * (p + q);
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

f32 car_phys_apply_steer_torque(ColObj *p) {
    f32 torque, v, s;
    u32 flags = p->flags;
    int i;

    if (!(flags & 0x400)) {
        return 0.0f;
    }

    v = 1.0f;
    s = 0.25f;
    for (i = 0; i < 4; i++) {
        if (p->corner[i].flags & 4) {
            v -= s;
        }
    }

    torque = p->slide_steer_torque * (p->slide * p->steer);
    v = v * torque;
    torque = p->steer_torque + v;
    torque = torque * -p->steer;
    if (flags & 0x20000) {
        torque *= 0.3f;
    }

    {
        f32 t = 1.5f * torque;
        p->angular_momentum_y = p->angular_momentum_y + t;
    }
    if (PPC_FABS(p->angular_momentum_y) < 1.0) {
        p->angular_momentum_y = 0.0f;
    }
    p->prev_steer = p->steer;
    return torque;
}
/* fzgx:end car_phys_apply_steer_torque */

/* fzgx:begin car_phys_apply_drive */
void car_phys_apply_drive(CarBody *p, void *momentum, f32 steer_torque)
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

    drive = -p->local_momentum_z;
    side_momentum = PPC_FABS(p->local_momentum_x);
    momentum_len = car_phys_vec_len((Vec3 *)&p->steer_momentum_x);
    if (!(p->flags & 0x03800000) && momentum_len > (10.0f * p->mass) / 216.0) {
        slip = p->steer_momentum_z / momentum_len;
        slip = slip * slip;
        slip = (1.0f - slip) * p->slip_scale;
        if (slip > 1.0f) {
            slip = 1.0f;
        }
    } else {
        slip = 0.0f;
    }
    drive = car_phys_calc_drive_force(p, drive, side_momentum, slip);
    grip = car_phys_get_road_heading_cos((void *)p);
    grip = 0.6f + (f64)(0.55f * PPC_FABS(grip));
    if (grip > 1.0f) {
        grip = 1.0f;
    }
    drive *= grip;
    psvec_scale(&p->momentum, grip, &p->momentum);

    if (p->flags & 0x20) {
        p->tilt_impulse_z += 0.05f * drive;
    } else {
        p->tilt_impulse_z += 0.25f * drive;
    }

    if (p->flags & 0x2) {
        mtx = av_system_mathutil_data->mtxA[0];
        grip = 3.4f * (0.3f + ((mtx[10] * p->ground_normal.z) + ((mtx[2] * p->ground_normal.x) + (mtx[6] * p->ground_normal.y))));
        if (grip > 1.0f) {
            grip = 1.0f;
        } else {
            if (grip < 0.0f) {
                grip = 0.0f;
            }
            grip = grip * grip;
        }
    } else {
        grip = 1.0f;
    }

    mathutil_mtxA_push();
    steer_turn = p->steer * p->steer_yaw_scale;
    turn_deg = -(steer_turn + (p->slide * p->slide_yaw_scale));
    if (p->flags & 0x20000) {
        turn_deg = 0.0f;
    }
    p->draw_yaw_target = 0.75f * -steer_turn;
    mathutil_mtxA_rotate_y((s32)(182.04445f * (turn_deg < -45.0f ? -45.0f : (turn_deg > 45.0f ? 45.0f : turn_deg))));
    mathutil_mtxA_tf_vec_xyz(&push, 0.0f, 0.0f, -drive * grip);
    psvec_add(&push, &p->momentum, &p->momentum);
    mathutil_mtxA_pop();

    momentum_len = car_phys_vec_len(&p->momentum);
    if (momentum_len / p->mass > 0.9259259259259259) {
        if (p->side_attack_timer == 6) {
            f32 limit = momentum_len;
            if (momentum_len > 5.555555555555555 * p->mass) {
                limit = 5.555555555555555 * p->mass;
            }
            mathutil_mtxA_tf_vec_xyz(&kick, p->side_attack_kick * limit, 0.0f, 0.0f);
            psvec_add(&kick, &p->momentum, &p->momentum);
        }
        if ((p->surface_flags >> 26) & 1) {
            mathutil_mtxA_tf_vec_xyz(&kick, 0.0f, 1.13f * momentum_len, 0.0f);
            psvec_add(&kick, &p->momentum, &p->momentum);
            p->flags2 |= 2;
            p->angular_momentum.x = 0.0f;
            p->angular_momentum.z = 0.0f;
        }
    }

    p->slide_roll = p->slide_roll_sum / 20.0f;
    p->slide_roll_sum = p->slide_roll_sum + ((8.0f * p->slide) - (5.0f * p->slide_roll));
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
    if ((flags & 0x2) == 0) {
        if (self->engine_speed > 0.1f) {
            if ((flags & 0x2000) != 0) {
                self->corners[0].flags &= ~4;
                self->corners[1].flags &= ~4;
                self->corners[2].flags &= ~4;
                self->corners[3].flags &= ~4;
                self->grip_timer = self->grip_frames;
            } else {
                trigger = 0;
                if ((flags & 0x1000) != 0 &&
                    PPC_FABS(self->steer) > 0.10000000149011612) {
                    trigger = 1;
                }
                if ((self->flags & 0x8) != 0) {
                    trigger = 1;
                }
                if (trigger != 0) {
                    self->corners[0].flags |= 4;
                    self->corners[1].flags |= 4;
                    self->corners[2].flags |= 4;
                    self->corners[3].flags |= 4;
                }
            }
        }
    } else {
        self->corners[0].flags &= ~4;
        self->corners[1].flags &= ~4;
        self->corners[2].flags &= ~4;
        self->corners[3].flags &= ~4;
    }
    flags = self->flags;
    if ((flags & 0x4000) != 0 &&
        PPC_FABS(self->steer) < 0.10000000149011612) {
        self->flags = flags & ~0x4000;
    }
    if (PPC_FABS(self->slide) > 0.30000001192092896) {
        self->flags |= 0x4000;
    }
    if ((self->flags & 0x4000) == 0) {
        return;
    }
    self->corners[0].flags |= 0x10;
    self->corners[1].flags |= 0x10;
    self->corners[2].flags |= 0x10;
    self->corners[3].flags |= 0x10;
}
#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end car_phys_update_drift_flags */

/* fzgx:begin car_phys_calc_course_push */
/* the track query result a corner's M+0x488[k] pair points at */

/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
#define BIT(word, k) PPC_RLWNM((word), ((k) + 1) & 31, 31, 31)

#define CUR (&game_scene_work->scratchVec)

#define MINMAX(lo, hi, c)         \
    if (CUR->c > (hi).c) {        \
        (hi).c = CUR->c;          \
    } else if (CUR->c < (lo).c) { \
        (lo).c = CUR->c;          \
    }

static inline void car_phys_add_bounds(Vec3 *v, Vec3 *lo, Vec3 *hi)
{
    mathutil_mtxA_tf_vec(v, &game_scene_work->scratchVec);
    MINMAX(*lo, *hi, x)
    MINMAX(*lo, *hi, y)
    MINMAX(*lo, *hi, z)
}

s32 car_phys_calc_course_push(CarBody *m)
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
    u32 *mp;
    u32 v;
    s32 hit;
    s32 k;
    s32 a;
    s32 b;
    s32 i;
    s32 j;
    s32 found;
    f32 len1;
    f32 len0;
    s32 id;
    BodyPoint *c;
    TrackResult *r;
    u32 flags;
    CarCorner *h;
    TrackQuery *pair;
    BodyPoint *point;
    s32 ok;
    SceneWork *p;
    BodyPoint *cc;
    f32 dist;
    u32 *refs[4][4];
    f32 best;
    s32 nearest;

    mask = 0x22800;
    if (m->flags & 2) {
        mask |= 0x1700;
    }
    hit = car_phys_sweep_center((void *)m, (void *)&m->body_points[0].sweep_start, (void *)NULL, mask, (void *)&center_push, (void *)&swept_center);
    a = car_get_nearest_sect(m->index);
    b = car_get_followed_sect(m->index);
    flags = 0x01020005;
    if (a < 0 || a == b) {
        flags |= 0x02000000;
    }
    switch (stage_get_course_id()) {
    case 24:
        if (m->branch < 4) {
            flags |= 0x80000000 >> m->branch;
        }
        break;
    case 16:
        id = *m->progress->sects;
        if (id >= 0x62 && id <= 0x77) {
            flags |= 0x80000000 >> m->branch;
        }
        break;
    case 8:
        id = *m->progress->sects;
        if ((id >= 0x22 && id <= 0x24) || (id >= 0x2D && id <= 0x2F)) {
            flags |= 0x80000000 >> m->branch;
        }
        break;
    case 28:
        id = *m->progress->sects;
        if ((id >= 0x77 && id <= 0x8E) || (id >= 0xAA && id <= 0xC4)) {
            flags |= 0x80000000 >> m->branch;
        }
        break;
    }
    mp = masks;
    masks[0] = 0;
    masks[1] = 0;
    masks[2] = 0;
    masks[3] = 0;
    point = m->body_points;
    for (i = 0; i < 4; i++, point++) {
        pair = m->track_queries[i];
        car_phys_sweep_point((void *)m, (u8 *)point, (void *)pair, flags, vecs[i], refs[i], masks, 1 << (31 - i));
    }
    for (i = 0; i < 4; i++) {
        r = m->track_queries[i]->prev;
        if (hit) {
            r->center_push = center_push;
        } else {
            r->center_push.x = 0.0f;
            r->center_push.y = 0.0f;
            r->center_push.z = 0.0f;
        }
    }
    if (m->ground_proximity <= 1.1920928955078125e-07f) {
        m->corner_override_latch = 0;
    } else if (!(m->ground_flags & 0x01800000) && (m->flags & 2)) {
        m->corner_override_latch = 0;
    }
    found = 0;
    if ((stage_get_course_id() != 29 && stage_get_course_id() != 39) || hit == 0) {
        for (i = 0; i < 4; i++) {
            pair = m->track_queries[i];
            if (m->corner_override_latch != 0 || (pair->prev->flags & 0xF0000000) != 0xF0000000) {
                if (!(m->flags & 2) && m->ground_proximity > 1.1920928955078125e-07f) {
                    m->corner_override_latch = 1;
                }
                found = 1;
                break;
            }
        }
    }
    h = m->corners;
    for (i = 0; i < 4; i++, h++) {
        if (found) {
            h->flags |= 0x20;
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
            h->flags &= ~0x20;
            masks[3] = 0;
            if (refs[i][3] != NULL) {
                *refs[i][3] &= ~4;
            }
        }
    }
    if (hit && masks[0]) {
        for (i = 0; i < 4; i++) {
            if (BIT(masks[0], i) && mathutil_vec_dot_prod(&center_push, &vecs[i][0]) < 0.0f) {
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
    v = 0;
    for (i = 0; i < 4; i++) {
        if (BIT(masks[0], i)) {
            v |= *refs[i][0];
        }
    }
    v &= 0xC000;
    if (v == 0xC000) {
        v = 0;
    }
    for (i = 0; i < 4; i++) {
        m->track_queries[i]->prev->wall_side_flags = v;
    }
    for (i = 0; i < 4; i++) {
        psvec_add(&vecs[i][0], &vecs[i][2], &m->body_points[i].push);
    }
    vec_set_xyz(&m->push_max, 0.0f, 0.0f, 0.0f);
    vec_set_xyz(&m->push_min, 0.0f, 0.0f, 0.0f);
    if (hit || masks[0] || masks[1] || masks[2]) {
        mathutil_mtxA_push();
        mathutil_mtxA_rigid_invert();
        /* retail steps the vecs column (i) after mp, apart from the lo/hi row (j) */
        for (j = 0, i = 0; j < 3; j++, mp++, i++) {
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
                if (BIT(*mp, k)) {
                    car_phys_add_bounds(&vecs[k][i], &lo[j], &hi[j]);
                }
            }
        }
        mathutil_mtxA_pop();
        psvec_add(&hi[0], &hi[1], &m->push_max);
        psvec_add(&hi[2], &m->push_max, &m->push_max);
        psvec_add(&lo[0], &lo[1], &m->push_min);
        psvec_add(&lo[2], &m->push_min, &m->push_min);
        mathutil_mtxA_tf_vec(&m->push_min, &m->push_min);
        mathutil_mtxA_tf_vec(&m->push_max, &m->push_max);
    }
    psvec_add(&m->push_max, &m->push_min, &m->course_push);
    if (hit) {
        psvec_sub(&swept_center, &m->course_push, &game_scene_work->scratchVec);
        p = game_scene_work;
        cc = m->body_points;
        for (i = 0; i < 4; i++, cc++) {
            dist = mathutil_vec_distance_sq(&p->scratchVec, &cc->world_pos);
            if (i == 0 || best > dist) {
                nearest = i;
                best = dist;
            }
        }
        c = &m->body_points[nearest];
        if (c->push.x == 0.0f && c->push.y == 0.0f && c->push.z == 0.0f) {
            c->push = center_push;
        }
    }
    if (masks[3]) {
        m->surface_flags |= 0x02000000;
        m->flags2 |= 0x200;
    }
    ok = hit || (masks[0] && (hi[0].x != 0.0f || hi[0].y != 0.0f || hi[0].z != 0.0f || lo[0].x != 0.0f ||
                              lo[0].y != 0.0f || lo[0].z != 0.0f));
    if (!ok) {
        return 0;
    }
    ok = masks[1] && (hi[1].x != 0.0f || hi[1].y != 0.0f || hi[1].z != 0.0f || lo[1].x != 0.0f ||
                      lo[1].y != 0.0f || lo[1].z != 0.0f);
    if (!ok) {
        return 1;
    }
    psvec_add(&hi[0], &lo[0], &sum0);
    psvec_add(&hi[1], &lo[1], &sum1);
    len1 = car_phys_vec_len_sq(&sum1);
    len0 = car_phys_vec_len_sq(&sum0);
    if (len1 < len0 || (hit && len1 < car_phys_vec_len_sq(&center_push))) {
        return 1;
    }
    return 0;
}
#undef BIT
#undef CUR
#undef MINMAX
/* fzgx:end car_phys_calc_course_push */

/* fzgx:begin car_phys_collide_course */
#define GAME_VEC3_H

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

    if (!(car_phys_vec_len(&obj->momentum) / obj->mass < 0.046296296296296294)) {
        f32 len;
        mathutil_mtxA_tf_vec_xyz((void *)&up, 0.0f, 1.0f, 0.0f);
        k = mathutil_vec_cos_between_unchecked(&up, &obj->ground_normal);
        cos_normal = mathutil_vec_cos_between_unchecked(&obj->momentum, &obj->ground_normal);
        len = car_phys_vec_len(&obj->momentum);
        if (k < 0.0f) {
            k = 0.0f;
        }
        obj->engine_speed *= k;
        dot = len * cos_normal;
        len = car_phys_split_momentum(cos_normal, obj, &projected, &remainder, dot);
        if (len < 0.9f) {
            mathutil_vec_set_len(&remainder, &remainder, 0.9f * ((1.0f - (1.11f * len)) * k));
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

    hit = car_phys_calc_course_push((void *)obj);
    collisionLength = car_phys_vec_len(&obj->course_push);
    speed = car_phys_vec_len(&obj->momentum) / obj->mass;
    if (collisionLength > 0.0023148148148148147) {
        if (hit != 0) {
            obj->flags |= 0x800000;
            if (obj->wall_hit_frames < 180) {
                obj->wall_hit_frames++;
            }
        } else {
            obj->flags |= 0x1000000;
        }
        if ((obj->flags & 0x10) && obj->speed > 0.1) {
            if (collisionLength > 2.0) {
                RumbleSetUnlessRetired(obj->port, (void *)2, (void *)9);
            } else if (collisionLength > 0.5) {
                RumbleSetUnlessRetired(obj->port, (void *)3, (void *)9);
            } else {
                RumbleSetUnlessRetired(obj->port, (void *)4, (void *)9);
            }
        }
    }
    active = 0;
    if (collisionLength > 0.004629629629629629 && speed > 0.004629629629629629) {
        active = 1;
    }
    if (obj->run_frames > 60) {
        active = active && (obj->flags & 0x800000);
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
                normalDot *= car_phys_vec_len(&obj->momentum);
                damage = normalDot;
                if (obj->flags & 0x200) {
                    damage /= 2000.0f;
                } else {
                    damage /= 500.0f;
                    if (obj->wall_hit_timer) {
                        damage *= 0.15f;
                    }
                }
            }
            if (dot < -0.5f) {
                obj->flags &= 0xFF9FFF9F;
                obj->boost_timer = 0;
                obj->boost_drain_timer = 0;
            }
            if (obj->speed > 0.1f) {
                if (damage > 0.4) {
                    RumbleSetUnlessRetired(obj->port, (void *)2, (void *)9);
                } else if (damage > 0.2) {
                    RumbleSetUnlessRetired(obj->port, (void *)3, (void *)9);
                } else {
                    RumbleSetUnlessRetired(obj->port, (void *)4, (void *)9);
                }
            }
            if ((obj->flags & 0x800000) && obj->restart_timer == 0 && obj->no_damage_timer == 0) {
                f32 amount;
                f32 limit;
                amount = damage * obj->damage_scale;
                if (!(obj->flags & 0x200) && amount > 20.0f) {
                    amount = 20.0f;
                }
                limit = 1.01f * obj->max_energy;
                if (amount > limit) {
                    amount = limit;
                }
                obj->damage = amount;
                if ((obj->energy -= obj->damage) < 0.0f) {
                    if (!(obj->flags & 0x10080)) {
                        obj->no_damage_timer = 60;
                    }
                    obj->flags |= 0x80;
                    obj->energy = 0.0f;
                    obj->engine_speed = 0.0f;
                }
            }
        }
        mathutil_vec_set_len(&obj->course_push, &impulse, dot * car_phys_vec_len(&obj->momentum));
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
            if (obj->flags & 0x80) {
                factor = 3.4000000953674316 - (f64)(1.7000000476837158 * PPC_FABS(dot));
            } else if (obj->wall_hit_timer) {
                factor = 2.0 - PPC_FABS(dot);
            } else {
                factor = 3.0 - (f64)(1.5 * PPC_FABS(dot));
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
                obj->corners[0].flags |= 4;
                obj->corners[1].flags |= 4;
                obj->corners[2].flags |= 4;
                obj->corners[3].flags |= 4;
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
        if (obj->flags & 0x400) {
            for (i = 0; i < 4; i++) {
                part = obj->body_points[i].pos;
                part.z += 0.2f;
                car_phys_apply_torque((void *)obj, (void *)&part, (void *)&obj->body_points[i].push);
            }
        }
        if (obj->run_frames > 60) {
            car_phys_align_to_ground((void *)obj);
        }
    } else if (obj->flags & 0x10) {
        car_phys_absorb_landing(obj);
    }
    psvec_add(&obj->pos, &obj->course_push, &obj->pos);
}
#undef GAME_VEC3_H
/* fzgx:end car_phys_collide_course */

/* fzgx:begin car_phys_calc_drive_force */
#define GAME_VEC3_H

#define K_C 0.0f

#define K_14 1.0f

#define K_1C 0.5f

#define K_28 40.0f

#define K_2C 348.0f

#define K_30 36.0f

#define K_34 4.0f

#define K_38 0.6f

#define K_3C 5.0f

#define K_40 0.05f

#define K_44 1000.0f

#define K_68 0.2f

#define K_78 2.0f

#define K_98 0.15f

#define K_A4 0.12f

#define K_C8 0.01f

#define K_104 0.8f

#define K_114 1.1920928955078125e-7f

#define K_11C 0.95f

#define K_130 0.3f

#define K_168 10.0f

#define K_16C 100.0f

#define K_24C 0.0001f

#define K_250 0.014f

#define K_254 9.0f

#define K_258 60.0f

#define K_25C 3.0f

#define K_260 0.16666667f

#define K_264 1200.0f

#define K_268 1600.0f

f32 car_phys_calc_drive_force(CarBody *car, f32 forward, f32 side, f32 slip) {
 u32 flags=car->flags, status_word; s32 boost_pressed;
 f32 accel, boost_ratio, lockout_frames, target_speed, drive_term, two, response, speed_loss, brake_drop, coast_scale, speed_ratio;
 f32 start_charge, charge_left, boost_thrust, prev_boost_thrust;
 s32 boost_frames;
 if ((flags&0x80) && car->wreck_timer<120) {
  status_word=car->brake_frames;
  if(status_word>60) { car->accel=0.0f; car->brake=0.0001f; }
  else car->brake_frames=status_word+1;
  return 0.0f;
 }
 accel=car->accel;
 if(car->flags2&4) {
  if(accel<0.0f || car->brake_frames>=30) accel=0.0f;
 } else {
  if(accel<0.0f || car->brake>0.0f) accel=0.0f;
 }
 if(!(flags&0x400) && accel<0.3f) accel=0.0f;
 if(accel>1.1920928955078125e-7f) {
  if(!(flags&0x400)) { car->flags|=0x400; car->run_frames=1; }
  if(car->flags&0x8000) car->start_charge=(car->start_charge+accel);
  else if(car->start_charge>0.0f) { car->engine_speed=1.0f; car->flags|=0x180000; car->start_charge=0.0f; }
 } else {
  start_charge=car->start_charge;
  if(start_charge>0.0f) {
   charge_left=(start_charge-2.0f);
   car->start_charge=charge_left;
   if(charge_left<0.0f) car->start_charge=0.0f;
   if(!(car->flags&0x8000)) car->engine_speed=0.0f;
  } else if(flags&0x8000) car->engine_speed=0.0f;
 }
 status_word=car->flags;
 if(status_word&0x8000) {
  car->engine_speed=(0.014f*car->start_charge); car->thrust_cut_frames=0; car->thrust_cut_timer=0; return -forward;
 }
 forward=(forward/car->mass);
 if((s8)(u8)car->port!=-1) {
  boost_pressed=(status_word>>6)&1;
  if(car->boost_lock_timer) { car->flags=status_word&~0x40; car->boost_lock_timer--; }
  if(boost_pressed != 0) { if(car->boost_lock_timer) car->boost_lock_timer++; else car->boost_lock_timer=6; }
 }
 status_word=car->flags;
 if(status_word&0x400000) {
  boost_ratio=(1.0f-(car->boost_thrust/(9.0f*car->boost_power)));
  boost_frames=(0.5f*(60.0f*car->boost_duration));
  car_phys_reward_boost((void *)car);
  if((u8)boost_frames>car->boost_timer) car->boost_timer=boost_frames;
  car->flags&=~0x40; car->flags|=0x20;
  if(boost_ratio<0.2f) boost_ratio=0.2f;
  car->boost_thrust=(car->boost_thrust+((2.0f*car->boost_power)*boost_ratio));
  RumbleSetUnlessRetired(car->port,(void *)3,(void *)15);
  if(car->dash_plate_count<100) car->dash_plate_count++;
 } else if(car->boost_timer) {
  car->flags=status_word&~0x40; car->flags|=0x20;
 } else if((status_word&0x40) && car->energy>1.0f && accel>0.0f) {
  boost_ratio=(1.0f-(car->boost_thrust/(9.0f*car->boost_power)));
  car_phys_reward_boost((void *)car);
  boost_frames=(60.0f*car->boost_duration);
  car->boost_timer=boost_frames; car->boost_drain_timer=boost_frames;
  car->flags|=0x20; car->flags&=~0x200000;
  if(boost_ratio<0.2f) boost_ratio=0.2f;
  if(car->boost_count<100) car->boost_count++;
  car->boost_thrust=(car->boost_thrust+(car->boost_power*boost_ratio));
  RumbleSetUnlessRetired(car->port,(void *)1,(void *)15);
 } else {
  car->flags&=0xffdfff9f;
  car->boost_thrust=(car->boost_thrust-((4.0f+(0.5f*car->boost_thrust))/60.0f));
 }
 if(car->flags&8) {
  boost_thrust=car->boost_thrust;
  car->boost_thrust=(boost_thrust-((3.0f+(0.5f*boost_thrust))/60.0f));
  accel *= 0.8f;
 } else {
  prev_boost_thrust=car->boost_thrust;
  car->boost_thrust=(prev_boost_thrust-((2.0f+(0.5f*prev_boost_thrust))/60.0f));
 }
 if(car->boost_thrust<0.0f) car->boost_thrust=0.0f;
 accel *= (40.0f*car->accel_power);
 if(car->flags&0x20) {
  if(car->boost_drain_timer) { car->energy=(car->energy-(0.16666667f*car->boost_drain_scale)); car->boost_drain_timer--; }
  if(--car->boost_timer==0 && car->speed>1200.0f) {
   lockout_frames=((car->speed-1200.0f)/60.0f);
   if(lockout_frames>10.0f) lockout_frames=10.0f;
   if(lockout_frames>car->boost_lock_timer) car->boost_lock_timer=lockout_frames;
  }
  if(car->energy<0.01f) {
   car->energy=0.01f; car->boost_drain_timer=0;
   if(car->flags&0x200000) {
    boost_frames=(0.5f*(60.0f*car->boost_duration));
    if(car->boost_timer>(u8)boost_frames) car->boost_timer=boost_frames;
   } else car->boost_timer=0;
  }
 }
 {
 f32 top_speed_term, mass, zero, response_divisor;
 target_speed=(accel/348.0f);
 drive_term=car->top_speed_factor;
 top_speed_term=(40.0f*drive_term);
 target_speed+=car->engine_speed;
 two=2.0f;
 response_divisor=((36.0f+top_speed_term)+(car->boost_thrust*two));
 mass=car->mass; zero=0.0f;
 side=((side*car->accel_power)/mass);
 drive_term=(target_speed-forward);
 response=(target_speed/response_divisor);
 if(response<zero) response=zero;
 response *= (4.0f*(car->accel_power*(0.6f+car->accel_power)));
 status_word=car->flags;
 if(status_word&0x400040) response=0.0f;
 else if(status_word&0x20) { if(mass>1000.0f) response *= 0.5f; else response *= 0.3f; }
 }
 if(drive_term>0.0f && (forward<0.0f || ((car->surface_flags>>29)&1))) response *= 5.0f;
 speed_loss=((1.0f-slip)*((drive_term*response)+(side*car->side_speed_drag)));
 if(car->accel<1.0f) speed_loss=(speed_loss*(0.05f+(0.95f*car->accel)));
 car->engine_speed=(target_speed-speed_loss);
 if(car->brake>0.05f) { if(car->brake_frames<30) car->brake_frames++; } else car->brake_frames=0;
 if(car->flags2&4) {
  if(car->brake_frames>=15) brake_drop=(car->brake*(0.5f*response)); else brake_drop=0.0f;
 } else brake_drop=(car->brake*(0.5f*response));
 if(brake_drop>0.12f) brake_drop=0.12f;
 if(brake_drop>car->engine_speed) car->engine_speed=0.0f; else car->engine_speed=(car->engine_speed-brake_drop);
 if(car->engine_speed>car->engine_speed_loss) car->engine_speed-=car->engine_speed_loss; else car->engine_speed=0.0f;
 if(!(brake_drop>0.0f)) {
  coast_scale=1.0f; if(!(car->flags&0x2000)) coast_scale=0.3f;
  if(forward<0.0f) drive_term=(drive_term*(0.5f*coast_scale));
  else if(drive_term<0.0f) drive_term=(drive_term*(0.5f*coast_scale));
 }
 if(car->thrust_cut_frames) {
  f32 ratio=car->thrust_cut_timer/(3.0f*car->thrust_cut_frames);
  car->engine_speed=(car->engine_speed*(1.0f-(0.6f*(ratio*ratio))));
  if(car->thrust_cut_timer>car->thrust_cut_frames || car->engine_speed<=0.0f) { car->thrust_cut_timer=0; car->thrust_cut_frames=0; }
  else car->thrust_cut_timer++;
 }
 status_word=car->flags;
 if(status_word&0x80) {
  speed_ratio=(car->speed/100.0f); if(speed_ratio>1.0f) speed_ratio=1.0f;
  drive_term=(drive_term*(0.2f-(0.15f*speed_ratio)));
 }
 if(status_word&0x200020) { if(car->mass>1000.0f) drive_term=1600.0f*drive_term; else drive_term=1200.0f*drive_term; }
 else drive_term=1000.0f*drive_term;
 return drive_term;
}
#undef GAME_VEC3_H
/* fzgx:end car_phys_calc_drive_force */

/* fzgx:begin car_phys_apply_corner_grip */
f32 car_phys_apply_corner_grip(CarBody *car, CarCorner *corner, f32 yaw_momentum) {
    f64 move_len;
    s32 sliding;
    f32 steer_turn, deg_to_angle, turn_deg;
    s16 turn_angle;
    void *move_ptr;
    f32 turn_or_zero, speed_ratio;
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
    void *force_ptr;
    f32 prev_yaw_momentum;
    Vec3 move;
    Vec3 world_force;
    Vec3 side_force;
    Vec3 force;
    f64 speed_kmh;
    sliding = (corner->flags & 4);
    psvec_sub(&corner->prev_pos, &corner->contact, &move);
    mathutil_mtxA_push();
    steer_turn = (car->steer * car->steer_yaw_scale);
    deg_to_angle = 182.04444885253906f;
    turn_deg = -(steer_turn + (car->slide * car->slide_yaw_scale));
    turn_or_zero = turn_deg < -45.0f ? -45.0f : (turn_deg > 45.0f ? 45.0f : turn_deg);
    turn_angle = (deg_to_angle * turn_or_zero);
    mathutil_mtxA_rotate_y((s16)(turn_angle / 2));
    move_ptr = &move;
    mathutil_mtxA_rigid_inv_tf_vec(move_ptr, (Vec3 *)move_ptr);
    move_len = car_phys_vec_len(&move);
    speed_kmh = 216.0 * move_len;
    turn_or_zero = 0.0f;
    side_force.y = turn_or_zero;
    side_force.x = 1.0f;
    side_force.z = turn_or_zero;
    speed_ratio = (speed_kmh / 1000.0);
    side_move = move.x;
    full_grip = 0;
    if (sliding == 0 && (corner->flags & 0x10) != 0) full_grip = 1;
    grip_limit = turn_or_zero;
    if (full_grip != 0 || car->grip_timer != 0) {
        grip_limit = 20.0f;
    } else {
        base_grip = car->grip_limit;
        grip_limit = base_grip;
        if ((car->flags2 & 4) != 0) {
            if (sliding != 0 && car->brake_frames < 30) {
                grip_limit = car->drift_grip_limit;
                if (grip_limit > base_grip) grip_limit = base_grip;
            }
        } else {
            if (sliding != 0 && car->brake_frames == 0)
                grip_limit = car->drift_grip_limit;
        }
    }
    if (PPC_FABS(side_move) < car->drift_grip_limit) corner->flags &= ~0x10;
    may_slide = 1;
    if (sliding == 0 && !(PPC_FABS(car->steer) > (f64)0.7f)) may_slide = 0;
    if (PPC_FABS(side_move) > grip_limit && may_slide != 0) {
        corner->flags |= 4;
        if (side_move < 0.0f) grip_limit = -grip_limit;
        side_move = grip_limit;
    } else {
        if (PPC_FABS(side_move) < 1.1920928955078125e-7) side_move = 0.0f;
        corner->flags &= ~4;
    }
    flags = car->flags;
    if ((flags & 0x03820000) != 0) side_move = 0.0f;
    if ((flags & 0x08000000) != 0) {
        side_move *= 0.2f;
    } else if ((flags & 0x80) != 0) {
        wreck_ratio = 0.01f * ((f32)car->wreck_timer - 4.0f);
        wreck_scale = wreck_ratio < 0.0f ? 0.0f : (wreck_ratio > 0.05f ? 0.05f : wreck_ratio);
        side_move *= wreck_scale;
    }
    if (0.0f != side_move) {
        grip_coef = car->grip_factor;
        side_force_mag = side_move * car->mass;
        if (grip_coef < 0.1f && car->grip_timer == 0) {
            corner_flags = corner->flags;
            if ((corner_flags & 2) == 0 && (flags & 0x40) == 0) {
                speed_min = 0.2f;
                full_ratio = 1.0f;
                recover_ratio = full_ratio - (f32)car->wall_hit_timer / 20.0f;
                speed_clamped = speed_ratio;
                if (speed_ratio < speed_min) speed_clamped = speed_min;
                else {
                    speed_max = 0.8f;
                    if (speed_ratio > speed_max) speed_clamped = speed_max;
                }
                drift_blend = ((speed_clamped - 0.2f) / 0.6f) * (grip_coef - 0.1f);
                if ((corner_flags & 4) != 0) drift_blend = 0.0f;
                else {
                    base_ratio = (f64)0.3f;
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
        if ((corner->flags & 4) != 0) side_force_mag *= 0.6f;
        car->lateral_force += side_force_mag;
    }
    mathutil_mtxA_pop();
    force = corner->force;
    psvec_add(&force, &car->momentum, &car->momentum);
    if (car->wall_hit_timer < 6)
        car_phys_apply_torque((void *)car, (void *)&corner->pos, (void *)&corner->force);
    force_ptr = &force;
    mathutil_mtxA_rigid_inv_tf_vec(force_ptr, (Vec3 *)force_ptr);
    if (sliding != 0 && (car->flags& 0x02000000) == 0) yaw_momentum *= car->drift_torque_scale;
    prev_yaw_momentum = car->angular_momentum.y;
    car->angular_momentum.y = prev_yaw_momentum - (0.125f * yaw_momentum);
    return prev_yaw_momentum;
}
/* fzgx:end car_phys_apply_corner_grip */

/* fzgx:begin car_phys_move_ground_point */
void car_phys_move_ground_point(CarBody *obj)
{
    Vec3 delta;
    if (!(obj->flags & 0x8000)) {
        psvec_sub(&obj->pos, &obj->prev_pos, &delta);
        psvec_add(&obj->ground_point, &delta, &obj->ground_point);
    }
}
#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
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

    mode = 0x04060005;
    a = car_get_nearest_sect(obj->index);
    b = car_get_followed_sect(obj->index);
    if (a < 0 || a == b) {
        mode |= 0x200000;
    }
    obj->ground_surface_flags = 0;
    mgr = coli_get_state();
    mathutil_mtxA_tf_point_xyz(&probe_end, 0.0f, -2000.0f, 0.0f);
    psvec_set(&cur, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    obj->ground_point = probe_end;

    if (stage_get_course_id() == 0x24 || stage_get_course_id() == 0x25) {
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

    if (car_phys_sweep_course((void *)obj, (void *)&obj->ground_point, (void *)&cur, (void *)&out, mode, (void *)&dist)) {
        dist = 20.0f + (dist - 2000.0f);
        if (dist <= 0.0f && !(obj->flags & 0x800)
            && (mgr->hits[3].flags & 0x1C00000) != 0 && (mode & 0x200000) != 0) {
            if (!(mgr->hits[3].flags & 0x800000) || stage_get_course_id() != 15) {
                dist = 1.1920928955078125e-07f;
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
/* The TU's shared literal pool, addressed through one base register. */

void car_phys_hit_mine(CarBody *r) {
    Vec3 pos;
    Vec3 proj;
    Vec3 delta;
    Vec3 b;
    Vec3 a;
    Vec3 d;
    f32 len;
    f32 t;
    f32 sign;
    f32 dist;
    f32 s;
    f32 damage;
    f32 ratio;
    f32 scale;

    pos = r->pos;
    mathutil_mtxA_push();
    if (((int)coli_touch_surfaces((void *)&pos, (void *)&r->prev_pos, 0x4000, car_get_sect(r->index))) != 0) {
        psvec_sub(&r->pos, &r->prev_pos, &a);
        psvec_sub(&pos, &r->prev_pos, &d);
        len = car_phys_vec_len(&a);
        t = mathutil_vec_dot_prod(&a, &d) / (len * len);
        psvec_scale(&a, t, &proj);
        psvec_add(&proj, &r->prev_pos, &proj);
        if (r->speed > (600.0f)) {
            sign = (1.0f);
        } else {
            sign = (-1.0f);
        }
        psvec_sub(&proj, &pos, &d);
        dist = car_phys_vec_len(&d);
        psvec_scale(&r->ground_normal, (dist * mathutil_vec_cos_between_unchecked(&r->ground_normal, &d)), &b);
        psvec_add(&b, &pos, &b);
        psvec_sub(&proj, &b, &d);
        scale = car_phys_vec_len(&d);
        dist = scale / (4.0f);
        s = sign * mathutil_sqrt(1.0f - dist * dist);
        dist = s * s;
        scale = mathutil_sqrt((1.0f) - dist);
        if (scale > (1.1920929e-07f)) {
            mathutil_vec_set_len(&d, &d, scale);
        } else {
            d.x = (0.0f);
            d.y = (0.0f);
            d.z = (0.0f);
        }
        if (s > (1.1920929e-07f)) {
            mathutil_vec_set_len(&a, &a, s);
        } else {
            a.x = (0.0f);
            a.y = (0.0f);
            a.z = (0.0f);
        }
        psvec_add(&d, &a, &a);
        mathutil_vec_set_len(&a, &a, (4.0f));
        psvec_add(&a, &b, &r->pos);
        psvec_sub(&r->pos, &pos, &delta);
        mathutil_mtxA_from_mtx((void *)r->body_mtx);
        mathutil_mtxA_rigid_inv_tf_vec((void *)&delta, &delta);
        ratio = car_phys_vec_len(&delta) / 20.0f;
        sound_play_car_hit_se(r->index, ratio < (0.00999999978f) ? (0.00999999978f)
                          : (ratio > (0.600000024f) ? (0.600000024f) : ratio));
        mathutil_vec_set_len(&delta, &delta, (5.5555555555555554) * r->mass);
        r->tilt_impulse_x = r->tilt_impulse_x + 6.0f * delta.x;
        r->tilt_impulse_z = r->tilt_impulse_z + 2.0f * delta.z;
        mathutil_mtxA_tf_vec((void *)&delta, (void *)&delta);
        psvec_add(&delta, &r->momentum, &r->momentum);
        damage = (20.0f);
        r->surface_flags |= 0x40000000;
        if (r->restart_timer == 0 && r->no_damage_timer == 0) {
            damage *= r->damage_scale;
            if (!(r->flags & 0x200) && damage > (20.0f)) {
                damage = (20.0f);
            }
            scale = (1.00999999f) * r->max_energy;
            if (damage > scale) {
                damage = scale;
            }
            r->damage = damage;
            scale = r->energy - r->damage;
            r->energy = scale;
            if (scale < (0.0f)) {
                if (!(r->flags & 0x10080)) {
                    r->no_damage_timer = 60;
                }
                r->flags |= 0x80;
                r->energy = (0.0f);
                r->engine_speed = (0.0f);
            }
        }
        effect_car_spawn_mine_hit(r->index, &proj, &delta, ratio / (10.0f));
    }
    mathutil_mtxA_pop();
}
#undef GAME_VEC3_H
/* fzgx:end car_phys_hit_mine */

/* fzgx:begin car_phys_check_surfaces */
void car_phys_check_surfaces(CarBody *self) {
    int result;
    int mask;

    mathutil_mtxA_push();

    mask = 0x88;
    if ((self->flags2 & 0x2) == 0) {
        mask |= 0x10;
    }
    if ((self->ground_surface_flags & 0x00100000) == 0) {
        mask |= 0x2;
    }
    if ((self->ground_surface_flags & 0x00080000) == 0) {
        mask |= 0x20;
    }
    if ((self->ground_surface_flags & 0x00040000) == 0) {
        mask |= 0x40;
    }
    if ((self->ground_surface_flags & 0x00020000) == 0) {
        mask |= 0x80;
    }

    if ((self->flags & 0x2) != 0) {
        result = 0;
    } else {
        result = ((int)coli_touch_surfaces(&self->pos, &self->prev_pos,
            mask, car_get_sect(self->index)));
    }

    if ((result & 0x8) != 0) {
        self->flags |= 0x00600000;
        self->surface_flags |= 0x10000000;
    }
    if ((self->ground_surface_flags & 0x00100000) != 0 ||
        (result & 0x2) != 0) {
        if ((self->flags & 0x80) == 0) {
            self->flags2 |= 1;
            self->surface_flags |= 0x08000000;
        }
    }
    if ((self->flags & 0x20) == 0) {
        if ((self->ground_surface_flags & 0x00040000) != 0 ||
            (result & 0x40) != 0) {
            self->surface_flags |= 0x20000000;
        }
    }
    if ((self->ground_surface_flags & 0x00080000) != 0 ||
        (result & 0x20) != 0) {
        self->surface_flags |= 0x80000000u;
    }
    if ((result & 0x10) != 0) {
        self->surface_flags |= 0x04000000;
    }
    if ((self->ground_surface_flags & 0x00020000) != 0 ||
        (result & 0x80) != 0) {
        self->surface_flags |= 0x02000000;
    }

    mathutil_mtxA_pop();
}
/* fzgx:end car_phys_check_surfaces */

/* fzgx:begin car_phys_update_attacks */
void car_phys_update_attacks(CarBody *self) {

    if (self->speed < (300.0f)) {
        if (!self->spin_angle) {
            self->flags &= ~8;
        }
        self->flags &= ~0x20000;
    }

    if (self->side_attack_timer != 0) {
        self->flags &= ~8;
    }

    if ((self->flags & 8) != 0) {
        if (self->spin_angle == 0) {
            self->spin_angle = 0x40000;
            self->spin_speed = 0x1000;
            if (self->steer > (0.0f)) {
                self->spin_dir = 0;
            } else {
                self->spin_dir = 1;
            }
        } else {
            if (self->spin_angle > self->spin_speed) {
                self->spin_angle -= self->spin_speed;
                if (self->spin_angle < 0x20000) {
                    self->spin_speed = self->spin_speed - 0x41;
                    if (self->spin_speed < 0x50) {
                        self->spin_speed = 0x50;
                    }
                }
            } else {
                self->spin_angle = 0;
                self->spin_speed = 0;
                self->flags &= ~8;
            }
        }
        self->flags &= ~0x20000;
    } else {
        self->spin_angle = 0;
    }

    if (self->flags & 0x20000) {
        u8 counter;

        counter = self->side_attack_timer;
        if (counter == 0) {
            self->side_attack_timer = 6;
        } else if (counter == 1) {
            self->flags &= ~0x20000;
        } else {
            self->side_attack_timer = counter - 1;
        }

        if ((self->flags & 0x02800000) != 0 ||
            self->accel < (0.5f)) {
            self->flags &= ~0x20000;
            self->side_attack_timer = 1;
        }
    } else {
        self->side_attack_timer = 0;
    }

    if (self->countdown_timer != 0) {
        self->countdown_timer -= 1;
    }

    if ((self->flags & 0x20008) != 0) {
        return;
    }
    self->attack_destroy_count = 0;
}

/* fzgx:end car_phys_update_attacks */

/* fzgx:begin car_phys_begin_frame */
void car_phys_begin_frame(CarBody *p, u32 *out, void *normal) {
    s32 i;
    s32 pending;
    u8 *base;
    CarCorner *part;
    u8 *base2;
    u8 *q;
    s32 all_airborne;
    s32 j;
    f32 len;
    f32 ang;
    f32 a;
    f32 b;
    u16 limit;
    u32 flags;
    u8 v;

    if (p->flags & 0x8000) {
        p->steer = 0.0f;
        p->pitch = 0.0f;
        p->brake = 0.0f;
        p->slide = 0.0f;
        p->flags &= ~0x00020048;
    }
    pending = (p->surface_flags >> 28) & 1;
    p->flags &= ~0x405C0016;
    p->flags2 &= ~0x300;
    p->surface_flags = 0;
    if (!(p->flags & 0x10000000)) {
        car_phys_check_surfaces( (CarBody *)p);
    }
    if (pending) {
        p->flags &= ~0x400000;
    }

    mathutil_mtxA_from_mtx(p->prev_body_mtx);
    mathutil_mtxA_set_translate(&p->prev_pos);
    mathutil_mtx_copy(p->body_mtx, p->prev_body_mtx);
    p->frame_start_pos = p->pos;
    p->prev_pos = p->frame_start_pos;

    base = (u8 *)p;
    for (i = 0; i < 4; i++) {
        part = (CarCorner *)(base + 0x244);
        car_phys_calc_corner_pos( p, (CarCornerPosView *)part);
        if (part->flags & 4) {
            p->corners[0].flags |= 4;
            p->corners[1].flags |= 4;
            p->corners[2].flags |= 4;
            p->corners[3].flags |= 4;
        }
        base += 0x5c;
    }

    mathutil_mtxA_from_mtx(p->body_mtx);
    mathutil_mtxA_set_translate(&p->pos);

    if (p->flags & 0x400) {
        *out = ((u32)car_phys_update_hover((void *)p, (void *)normal));
    } else {
        *out = 0;
    }

    base2 = (u8 *)p;
    q = (u8 *)p;
    all_airborne = 1;
    for (j = 0; j < 4; j++) {
        if (!(((CarCorner *)(base2 + 0x244))->flags & 2)) {
            all_airborne = 0;
        }
        car_phys_set_sweep_start( (CarBody *)p, (SweepStartDest *)(q + 0x3B4));
        base2 += 0x5c;
        q += 0x30;
    }

    if (all_airborne) {
        p->flags |= 2;
        p->air_frames += (p->air_frames < 180);
        if (p->air_frames > 10) {
            p->flags |= 4;
        }
    } else {
        if (p->air_frames != 0) {
            p->flags |= 0x10;
        }
        p->air_frames = 0;
        p->flags &= ~4;
        p->flags2 &= ~2;
    }

    p->lateral_force = 0.0f;
    p->tilt_impulse_x *= 0.8f;
    p->tilt_impulse_z *= 0.9f;

    if (p->flags & 0x400) {
        p->run_frames += (p->run_frames != 255);
    }

    if ((p->flags & 0x10000) || ((p->surface_flags >> 27) & 1)) {
        p->energy += 1.1111111640930176f;
        limit = p->max_energy;
        if (p->energy > limit) {
            p->energy = limit;
        }
    }

    len = car_phys_vec_len(&p->momentum);
    p->speed = 216.0 * (len / p->mass);

    flags = p->flags;
    if ((flags & 0x8000000) && !(flags & 2)) {
        if (p->speed < 10.0f) {
            p->momentum.x = 0.0f;
            p->momentum.y = 0.0f;
            p->momentum.z = 0.0f;
        } else {
            psvec_scale(&p->momentum.x, 0.8999999761581421f, &p->momentum.x);
        }
    }

    car_phys_update_attacks( (void *)((CarBody *)p));

    if (p->collide_damage_timer != 0) {
        p->collide_damage_timer--;
    } else if (p->flags & 0x2000000) {
        p->collide_damage_timer = 6;
    }
    if (p->no_damage_timer != 0) {
        p->no_damage_timer--;
    }

    mathutil_mtxA_rigid_inv_tf_vec(&p->momentum, (void *)&p->local_momentum_x);
    mathutil_mtxA_push();
    a = p->steer * p->steer_yaw_scale;
    b = p->slide * p->slide_yaw_scale;
    ang = -(a + b);
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (ang < -45.0f ? -45.0f : ang > 45.0f ? 45.0f : ang)));
    mathutil_mtxA_rigid_inv_tf_vec(&p->momentum, (void *)&p->steer_momentum_x);
    p->steer_momentum_y = 0.0f;
    mathutil_mtxA_pop();

    p->unread_pos_copy = p->pos;
    p->frame_count++;

    v = p->side_attack_tap;
    if (v != 0) {
        if ((v & 0xF) - 1 != 0) {
            p->side_attack_tap = (v & 0xF0) | ((v & 0xF) - 1);
        } else {
            p->side_attack_tap = 0;
        }
    }

    vec_set_xyz(&p->car_ahead_dir, 10000.0f, 0.0f, 0.0f);
    if (p->car_ahead_timer != 0) {
        p->car_ahead_timer--;
    }
    v = p->destroy_reward_timer;
    if (v != 0) {
        if (v < 120) {
            p->destroy_reward_timer = v + 1;
        } else {
            p->destroy_reward_timer = 0;
        }
    }
}

#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end car_phys_begin_frame */

/* fzgx:begin car_phys_apply_angular_momentum */
void car_phys_apply_angular_momentum(CarInertiaView *body, Vec3 *src, f32 bias)
{
    Vec3 v;
    Mtx mtx;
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
    len = car_phys_vec_len(&v);

    mathutil_quat_from_axis_angle(&v, &v, (10430.378f * len));
    mathutil_mtxA_push();
    mathutil_mtxA_from_quat(&v);
    mathutil_mtxA_to_mtx((void *)&mtx);
    mathutil_mtxA_pop();
    mathutil_mtxA_mult_right((void *)&mtx);
}
/* fzgx:end car_phys_apply_angular_momentum */

/* fzgx:begin car_phys_apply_torque */


void car_phys_apply_torque(CarBody *self, Vec3 *vec, void *force)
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
#undef GAME_VEC3_H
/* fzgx:end car_phys_apply_torque */

/* fzgx:begin car_phys_apply_gravity_and_align */
/* the machine-state fields this function touches */

/* Both branches of car_phys_apply_gravity_and_align are inline helpers: their locals get the retail stack homes (ground helper's
 * after the no-ground helper's, the nested fallback's last). In the no-ground branch the axis pointer, set
 * inside the cross call, gives retail's order: &axis2 (addi r4) before &q2, and the cross product's inputs
 * loaded around the 182.04 multiply */

static void car_phys_pick_roll_axis(CarBody *p, Vec3 *axis)
{
    Vec3 col;
    Vec3 up;

    mathutil_mtxA_tf_vec_xyz((void *)&up, 0.0f, 1.0f, 0.0f);
    if (!(mathutil_vec_cos_between_unchecked((void *)&up, (void *)&p->ground_normal) > 0.0f)) {
        f32 (*mtx)[4] = (f32 (*)[4])av_system_mathutil_data->mtxA[0];
        col.x = mtx[0][0];
        col.y = mtx[1][0];
        col.z = mtx[2][0];
        axis->x = mtx[0][2];
        axis->y = mtx[1][2];
        axis->z = mtx[2][2];
        if (mathutil_vec_cos_between_unchecked((void *)&p->ground_normal, (void *)&col) > 0.0) {
            axis->x = -axis->x;
            axis->y = -axis->y;
            axis->z = -axis->z;
        }
    }
}

static void car_phys_align_in_air(CarBody *p)
{
    f32 align;
    f32 rate;
    f32 len;
    f32 sc[2];
    Vec3 axis;
    Vec3 dir;
    f32 q[4];
    f32 m[12];

    mathutil_sin_cos(182.04444885253906f * p->air_pitch, sc);
    mathutil_mtxA_tf_vec_xyz((void *)&dir, 0.0f, sc[1], sc[0]);
    align = mathutil_vec_cos_between_unchecked((void *)&dir, (void *)&p->ground_normal);
    if (align < 0.9919999837875366f) {
        align += 0.00800000037997961f;
        if (p->ground_search & 0x1800000) {
            rate = 50.0f;
        } else {
            rate = 15.0f;
        }
        mathutil_vec_cross_prod(&dir, &p->ground_normal, &axis);
        len = car_phys_vec_len(&axis);
        if (len < 0.1f || align < 0.00800000037997961f) {
            car_phys_pick_roll_axis(p, &axis);
        }
        if (align < 0.0) {
            align = 0.0f;
        } else {
            align *= align;
        }
        mathutil_quat_from_axis_angle(q, (void *)&axis, 182.04444885253906f * (rate * (1.0f - align)));
        mathutil_mtxA_to_mtx(m);
        mathutil_mtxA_from_quat(q);
        mathutil_mtxA_mult_right(m);
    }
}

static inline void car_phys_align_on_ground(CarBody *p)
{
    Vec3 up2;
    Vec3 axis2;
    f32 align_quat[4];
    f32 prior_mtx[12];
    f32 dot;
    Vec3 *axis_p;

    mathutil_mtxA_tf_vec_xyz((void *)&up2, 0.0f, 1.0f, 0.0f);
    dot = mathutil_vec_cos_between_unchecked((void *)&up2, (void *)&p->ground_normal);
    if (dot < 0.7f) {
        if (dot < 0.0) {
            dot = 0.0f;
        } else {
            dot = dot / 0.7f;
        }
        dot = 1.0f - dot;
        mathutil_vec_cross_prod(&up2, &p->ground_normal, axis_p = &axis2);
        mathutil_quat_from_axis_angle(align_quat, (void *)axis_p, 182.04444885253906f * (40.0f * dot));
        mathutil_mtxA_to_mtx(prior_mtx);
        mathutil_mtxA_from_quat(align_quat);
        mathutil_mtxA_mult_right(prior_mtx);
    }
}

void car_phys_apply_gravity_and_align(CarBody *p)
{
    f32 mass;
    f32 k;
    Vec3 push;

    mass = p->mass;
    k = 1.5f + mass / 4000.0f;
    if (k < 1.8f) {
        k = 3.6 - k;
    } else if (k > 2.0f) {
        k = 2.0f;
    }
    if (p->flags & 2) {
        if (p->ground_proximity > 0.0f) {
            if (p->flags & 0x200) {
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
    psvec_scale(&p->ground_normal, 10.0f * -(0.009000000543892384f * mass) * k, &push);
    psvec_add(&p->momentum, &push, &p->momentum);

    if (p->flags & 2) {
        car_phys_align_in_air(p);
        mathutil_mtxA_to_mtx(p->body_mtx);
    } else {
        car_phys_align_on_ground(p);
        mathutil_mtxA_to_mtx(p->body_mtx);
    }
}
/* fzgx:end car_phys_apply_gravity_and_align */

/* fzgx:begin car_phys_apply_drag */

/* Shared literal pool primer: retail's TU pool (lbl_1_rodata_840) in address order. */

/* Fields of the machine body this drag step touches. */

void car_phys_apply_drag(CarBody *p) {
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

    speed = car_phys_vec_len(&p->momentum) / p->mass;
    if (216.0 * speed < 2.0) {
        p->momentum.x = 0.0f;
        p->momentum.y = 0.0f;
        p->momentum.z = 0.0f;
        p->drag = 0.0f;
        return;
    }
    if (216.0 * speed > 9990.0) {
        mathutil_vec_set_len((void *)&p->momentum, (void *)&p->momentum, 46.25f);
        return;
    }

    along = mathutil_vec_cos_between_unchecked(&p->ground_normal, &p->momentum);
    mathutil_mtxA_tf_vec_xyz(&dir, 0.0f, 0.0f, -1.0f);
    nose_up = mathutil_vec_cos_between_unchecked(&p->ground_normal, &dir);
    normal_momentum = p->mass * (along * speed);
    speed = speed * (8.0f * speed);
    psvec_scale(&p->ground_normal, normal_momentum, &drag);
    psvec_sub(&p->momentum, &drag, &push);

    if (p->flags & 2) {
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
    mathutil_vec_set_len((void *)&push, (void *)&push, speed);
    p->drag = speed;

    if (p->mass < 1100.0f) {
        t = p->mass / 1100.0f;
        along *= t * t;
    }

    if (!(p->flags & 0x20) && (p->flags & 2)) {
        if (along < 0.0f && nose_up > 0.8f) {
            along *= 0.6f + (4.0f * (nose_up - 0.8f));
        } else {
            along *= 0.6f;
        }
    } else if (p->flags & 0x20) {
        along *= 0.5f;
    } else {
        along *= 0.6f;
    }

    normal_drag = speed * along;
    psvec_scale(&p->ground_normal, normal_drag, &drag);
    psvec_add(&drag, &push, &push);

    if (p->wreck_timer != 0) {
        t = 0.01f * (p->wreck_timer - 4.0f);
        if (t < 0.0f) {
            clamp = 0.0f;
        } else if (t > 1.0f) {
            clamp = 1.0f;
        } else {
            clamp = t;
        }
        psvec_scale(&push, clamp, &push);
    }
    psvec_sub(&p->momentum, &push, &p->momentum);
}
/* fzgx:end car_phys_apply_drag */

/* fzgx:begin car_phys_update_air_pitch */
void car_phys_update_air_pitch(CarBody *p) {
    s32 airborne = 0;
    f32 pitch_delta;
    f32 t;
    if (p->run_frames > 60 && (p->flags & 2) != 0) {
        airborne = 1;
    }
    if (airborne != 0) {
        pitch_delta = 2.0 * PPC_FABS(p->steer);
        if ((p->flags2 & 2) != 0) {
            pitch_delta = 0.0f;
        }
        if (pitch_delta < 0.1f) {
            f32 q = 4.0f * p->pitch;
            pitch_delta = pitch_delta + q;
        } else {
            f32 two = 2.0f;
            f32 m = two * p->pitch;
            f64 pr = m * PPC_FABS(two - pitch_delta);
            pitch_delta = pitch_delta + pr;
            if ((p->flags & 0x20) != 0 && (p->flags & 0x200000) == 0) {
                pitch_delta = pitch_delta * two;
            }
        }
        if (p->air_frames > 60) {
            t = (p->air_frames - 60) / 120.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            pitch_delta = pitch_delta * (1.0f + (t = 0.3f * t));
            pitch_delta = pitch_delta + t;
        }
        if ((p->ground_search & 0x1800000) != 0) {
            f32 k = 0.3f;
            pitch_delta = pitch_delta * k;
        }
        p->air_pitch = p->air_pitch + pitch_delta;
        {
            f32 v = p->air_pitch;
            if (v < -50.0f) {
                p->air_pitch = -50.0f;
            } else if (v > 60.0f) {
                p->air_pitch = 60.0f;
            }
        }
    } else {
        p->air_pitch = 0.0f;
    }
}
#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end car_phys_update_air_pitch */

/* fzgx:begin car_phys_calc_tilt_mtx */
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
void car_phys_calc_tilt_mtx(CarBody *self)
{
    f32 v;

    mathutil_mtxA_push();
    v = self->corners[2].pos.z / -self->corners[0].pos.z;
    v = CLAMP(v - 1.0f, -0.2f, 0.2f);
    mathutil_mtxA_rotate_x((182.04444885253906f * (30.0f * v)));
    mathutil_mtxA_to_mtx((void *)&self->tilt_mtx);
    mathutil_mtxA_pop();
}
#undef CLAMP
/* fzgx:end car_phys_calc_tilt_mtx */

/* fzgx:begin car_phys_calc_draw_mtx */
#define GAME_VEC3_H

#define LC ((f32 *)LC_BASE)

void car_phys_calc_draw_mtx(CarBody *m)
{
    Mtx34 mtx;
    Vec3 pos;
    DrawMtxQuat q;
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

    if (m->engine_speed > 2.0f) {
        sway = 0.0f;
    } else {
        sway = (2.0f - m->engine_speed) / 2.0f;
    }
    if (m->run_frames < 90) {
        sway *= m->run_frames / 90.0f;
    }
    m->idle_sway = m->idle_sway + (0.05f * (sway - m->idle_sway));
    a = m->idle_sway;
    t = (s16)(182.04444885253906f * (0.5f * (a * mathutil_sin((s16)(game_frame_count * 0x109)))));
    bounce = 0.006f * (a * mathutil_sin((s16)(game_frame_count * 0x1A3)));
    if (m->run_frames < 90 && m->kind > 40) {
        bounce = bounce + (0.5f * (1.0f - m->run_frames / 90.0f));
    }
    mathutil_mtxA_tf_vec_xyz((void *)&pos, 0.0f, bounce - (0.2f * a), 0.0f);
    psvec_add(&pos, &m->pos, &pos);
    mathutil_mtxA_normalize_axes();
    LC[3] = 0.0f;
    LC[7] = 0.0f;
    LC[11] = 0.0f;
    mathutil_mtxA_to_mtx(&m->body_mtx);
    car_phys_calc_tilt_mtx(m);
    mathutil_mtxA_rotate_z((10430.3779296875f * (m->wreck_angular_momentum_sum.z / m->inertia_z)));
    mathutil_mtxA_rotate_y((10430.3779296875f * (m->wreck_angular_momentum_sum.y / m->inertia_y)));
    mathutil_mtxA_rotate_x((10430.3779296875f * (m->wreck_angular_momentum_sum.x / m->inertia_x)));
    mathutil_mtxA_push();
    if (m->flags2 & 0x20) {
        mathutil_mtxA_from_mtx(&m->mtx);
    } else {
        mathutil_mtxA_push();
        mathutil_mtxA_from_identity();
        if (m->flags & 0x400) {
            m->draw_yaw = m->draw_yaw + (0.05f * (m->draw_yaw_target - m->draw_yaw));
            mathutil_mtxA_rotate_y((182.04444885253906f * m->draw_yaw));
        }
        speed = car_phys_vec_len(&m->momentum) / m->mass / 4.62962962962963;
        scale = m->slide_yaw_scale / 15.0f;
        m->slide_roll_angle = 182.04444885253906f * (scale * (-5.0f * m->slide_roll * speed));
        angle = (s16)(10430.3779296875f * (speed * (4.5f * (m->angular_momentum.y / m->inertia_y))));
        angle += m->slide_roll_angle;
        grip = 1.0f - PPC_ABS(angle) / 3640.0f;
        if (grip < 0.0f) {
            grip = 0.0f;
        }
        pitch = grip * (0.7f * (m->tilt_impulse_z / m->inertia_x));
        a = 2.5f * (m->tilt_impulse_x / m->inertia_z);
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
        mathutil_mtxA_rotate_x((10430.3779296875f * pitch));
        angle += (s16)(10430.3779296875f * -a);
        if (angle > 0x238E) {
            angle = 0x238E;
        } else if (angle < -0x238E) {
            angle = -0x238E;
        }
        mathutil_mtxA_rotate_z((angle + t));
        mathutil_mtxA_to_quat(&q);
        mathutil_quat_slerp((DrawMtxQuat *)m->draw_quat, (DrawMtxQuat *)m->draw_quat, &q, 0.2f);
        mathutil_mtxA_from_quat(m->draw_quat);
        mathutil_mtxA_to_mtx(&mtx);
        mathutil_mtxA_pop();
        mathutil_mtxA_mult_right(&mtx);
        if (m->spin_angle != 0) {
            if (m->spin_dir != 0) {
                mathutil_mtxA_rotate_y((s16)-m->spin_angle);
            } else {
                mathutil_mtxA_rotate_y((s16)m->spin_angle);
            }
        }
    }
    /* the locked-cache matrix (LC_BASE) gets the position as its translation */
    mathutil_mtxA_set_translate(&pos);
    amp = 5.999999848427251e-05f * m->drag;
    hash = FLOAT_BITS(m->momentum.z) ^ (FLOAT_BITS(m->momentum.x) ^ FLOAT_BITS(m->momentum.y));
    t = amp * ((u16)(hash ^ FLOAT_BITS(m->angular_momentum.x)) / 65536.0f);
    mathutil_mtxA_rotate_z((10430.3779296875f * (amp * ((u16)(hash ^ FLOAT_BITS(m->angular_momentum.y)) / 65536.0f))));
    mathutil_mtxA_rotate_x((10430.3779296875f * t));
    if (m->flags & 0x20) {
        f32 w = m->tilt_impulse_z;
        if (w < 0.0f) {
            w = 0.0f;
        }
        m->boost_lift = m->boost_lift + (0.2f * ((4.5f * (w / m->inertia_x)) - m->boost_lift));
        if (m->boost_lift > 0.3f) {
            m->boost_lift = 0.3f;
        }
    } else {
        m->boost_lift = m->boost_lift - (0.05f * m->boost_lift);
    }
    /* and is raised along its y column by M+0x18C */
    mathutil_mtxA_translate_y(m->boost_lift);
    if ((m->surface_flags >> 29) & 1) {
        t = 0.1f + m->speed / 900.0f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        jitter.x = (u16)(hash ^ FLOAT_BITS(m->angular_momentum.y)) / 65536.0f - 0.5f;
        jitter.y = 0.0f;
        jitter.z = (u16)(hash ^ FLOAT_BITS(m->angular_momentum.z)) / 65536.0f - 0.5f;
        mathutil_mtxA_tf_vec((void *)&jitter, (void *)&jitter);
        psvec_scale(&jitter, 0.15f * t, &jitter);
        mathutil_mtxA_translate(&jitter);
    }
    if (((Car *)car_get_data(m->index))->flags & 0x100000) {
        index = m->kind;
        mathutil_mtxA_scale_uniform(index >= 2 ? 1.0f : car_enlarged_scales[index * 2]);
    }
    mathutil_mtxA_to_mtx(&m->mtx);
    mathutil_mtxA_pop();
}

#undef GAME_VEC3_H
#undef LC
/* fzgx:end car_phys_calc_draw_mtx */

/* fzgx:begin car_phys_limit_angular_momentum */
void car_phys_limit_angular_momentum(CarBody *obj)
{
    float limit;

    if (obj->flags & 2) {
        float damping_x = (0.899999976f);
        float damping_z = (0.99000001f);
        obj->angular_momentum.x = obj->angular_momentum.x * damping_x;
        obj->angular_momentum.z = obj->angular_momentum.z * damping_z;
        limit = obj->inertia_y;
    } else if (obj->flags & 0x10) {
        limit = (0.200000003f) * obj->inertia_y;
    } else {
        limit = (0.0500000007f) * obj->inertia_y;
    }
    if (PPC_FABS(obj->angular_momentum.y) > limit) {
        if (obj->angular_momentum.y < (0.0f)) {
            obj->angular_momentum.y = -limit;
        } else {
            obj->angular_momentum.y = limit;
        }
    }
}
/* fzgx:end car_phys_limit_angular_momentum */

/* fzgx:begin car_phys_align_to_ground */
void car_phys_align_to_ground(CarBody *self) {
    u8 tilt_quat[12];
    u8 up_vec[12];
    f32 zero_xz;
    f32 unit_y;

    zero_xz = 0.0f;
    unit_y = 1.0f;
    mathutil_mtxA_tf_vec_xyz(up_vec, zero_xz, unit_y, zero_xz);
    mathutil_mtxA_push();
    mathutil_quat_from_two_vecs( (void *)((f32 *)(tilt_quat)), (void *)((Vec3 *)(up_vec)), &self->ground_normal);
    mathutil_mtxA_from_quat(tilt_quat);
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
        if (self->flags & 0x00200000) {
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
    if ((flags & 0x20008) != 0) {
        if ((flags & 0x200) != 0) {
            if ((flags & 8) != 0) {
                result *= 3.5f;
            } else {
                result *= 4.0f;
            }
        } else {
            delta = self->spin_speed;
            delta *= 0.000244140625f;
            half = 0.5f;
            scaled = half * delta;
            t = half + scaled;
            if (other_is_boosting != 0) {
                if ((flags & 8) != 0) {
                    result *= 5.0f * t;
                } else {
                    result *= 6.0f;
                }
            } else {
                if ((flags & 8) != 0) {
                    result *= 3.0f * t;
                } else {
                    result *= 2.0f;
                }
            }
        }
    } else {
        if ((flags & 0x200) != 0) {
            result *= 0.8f;
        }
    }
    return result;
}
/* fzgx:end car_phys_get_hit_power */

/* fzgx:begin car_phys_sweep_course */
/* result block passed to the helper; the helper fills scale and vec */

s32 car_phys_sweep_course(void *self, Vec3 *end, Vec3 *start, void *a, u32 b, f32 *outF)
{
    CarBody *s = (CarBody *)self;
    CarProgress *mgr = (CarProgress *)car_get_progress(s->index);
    Vec3 v;
    f32 t;
    s32 result;
    s32 found;
    f32 f;

    mathutil_mtxA_push();

    v = *end;
    found = coli_sweep_course(&v, start, &t, a, b, mgr->in_sect, mgr->sect_branch_count, 0,
                       s->curve_cache, self);

    if (found != 0) {
        f = (1.0f - t) * car_phys_vec_distance(end, start);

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
void car_phys_calc_corner_pos(void *car, CarCornerPosView *self) {
    mathutil_mtxA_tf_point_xyz((void *)((char *)self + 0x14), self->pos_x,
        self->pos_y + self->compression - self->rest_length, self->pos_z);
}
/* fzgx:end car_phys_calc_corner_pos */

/* fzgx:begin car_phys_set_sweep_start */
void car_phys_set_sweep_start(CarBody *self, SweepStartDest *dest) {
    dest->values = self->pos;
}
/* fzgx:end car_phys_set_sweep_start */

/* fzgx:begin car_phys_sweep_center */
int car_phys_sweep_center(CarBody *self, void *start, TrackQuery *query, u32 mask, Vec3 *out0, Vec3 *out1) {
 Vec3 local; f32 work[4]; ColiState *result; int status;
 if ((self->flags&2)==0) mask&=0xfffff8ff;
 { psvec_set(&local.x, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]); } mathutil_mtxA_push();
 status=((int)coli_sweep_course((void *)&local,(void *)start,(void *)&work[0],(void *)&work[1],mask,self->progress->in_sect,self->progress->sect_branch_count,query,self->curve_cache,(void *)self)); mathutil_mtxA_pop();
 if(query!=NULL){TrackResult *t=query->cur;query->cur=query->prev;query->prev=t;}
 if(status!=0){result=coli_get_state(); if(result->hits[4].flags==0x100){self->flags|=0x800;status=0;}else{
  *out0=result->hits[4].correction; *out1=local;
  if((result->hits[4].flags&0x600)!=0){car_phys_crash(self);} if((result->hits[4].flags&0x100)!=0)self->flags|=0x800;}}
 if(status==0){f32 z=0.0f;out0->x=z;out0->y=z;out0->z=z;out1->x=z;out1->y=z;out1->z=z;} return status;
}
/* fzgx:end car_phys_sweep_center */

/* fzgx:begin car_phys_sweep_point */
int car_phys_sweep_point(CarBody *car, u8 *point, TrackQuery *query, u32 flags, Vec3 *corrections, u32 **links, u32 *masks, u32 mask_bit) {
    u32 normal[3];
    struct PointSweepWords end;
    u32 hit_time;
    TrackResult *swap_result;
    u32 hit_flags;
    int hit;
    ColiState *coli_state;
    CarProgress *progress;

    mathutil_mtxA_tf_point(point, point + 24);
    mathutil_mtxA_push();
    end = *(struct PointSweepWords *)(point + 24);
    progress = car->progress;
    hit = ((int)coli_sweep_course((void *)&end, (void *)(point + 12), (void *)&hit_time, (void *)normal, (u32)flags, progress->in_sect, progress->sect_branch_count, query, car->curve_cache, (void *)car));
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
            if (hit_flags & 0x100) {
                car->flags |= 0x800;
                hit = 0;
            } else if (hit_flags & 0x600) {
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

    limit = (0.100000001f) + body->run_frames / (90.0f);
    if (limit > (0.5f)) {
        limit = (0.5f);
    }
    limit *= (2.0f) * wheel->rest_length;

    mathutil_mtxA_tf_point(&wheel->pos, &start);
    mathutil_mtxA_tf_point_xyz((void *)&wheel->contact, wheel->pos.x, wheel->pos.y - (2000.0f), wheel->pos.z);

    flags = wheel->flags;
    if ((flags & 0x20) || (body->ground_proximity <= (0.0f) && (flags & 2))) {
        wheel->flags |= 8;
        len = (0.0f);
    } else {
        node = ((void *)car_get_progress(body->index));
        mathutil_mtxA_push();
        end = wheel->contact;
        if (((int)coli_sweep_course((void *)&end, (void *)&start, (void *)&frac, (void *)&wheel->hit_normal, 0x60005, node->in_sect,
                       node->sect_branch_count, (s32)0, body->curve_cache, (void *)body)) != 0) {
            dist = car_phys_vec_distance(&wheel->contact, &start);
            dist = ((1.0f) - frac) * dist;
            hit = 1;
            wheel->contact = end;
        } else {
            dist = (0.0f);
            hit = 0;
        }
        mathutil_mtxA_pop();
        if (hit) {
            wheel->flags &= ~8;
            len = (dist - (2000.0f)) + limit;
        } else {
            wheel->flags |= 8;
            len = (0.0f);
        }
    }

    if (len <= (0.0f)) {
        wheel->flags |= 2;
        wheel->compression = (0.0f);
        k = 0.0f;
        vec_set_xyz(&wheel->normal, 0.0f, 1.0f, 0.0f);
        if (wheel->flags & 8) {
            vec_set_xyz(&wheel->hit_normal, 0.0f, 1.0f, 0.0f);
        }
    } else {
        wheel->flags &= ~2;
        if (len > limit) {
            excess = (0.5f) * (len - wheel->compression);
            k = excess * body->mass;
            len = limit;
        } else {
            k = (0.0f);
        }
        rate = body->mass / (1200.0f);
        k += 0.00900000054f * (9000.0f * len) * rate;
        k -= rate * (10000.0f * (0.00900000054f * (wheel->compression - len)));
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
    if (stage_get_course_id() != 36 && stage_get_course_id() != 37) {
        modulated = 0;
    }
    return modulated;
}

s32 car_phys_update_hover(CarBody *racer, Vec3 *normal) {
    CornerQuads quads = {{{2, 1, 0, 3}, {2, 3, 1, 3}, {0, 2, 3, 2}, {3, 1, 0, 1}, {1, 0, 2, 0}}};
    u8 entry[4];
    Vec3 up;
    Vec3 edge;
    f32 zero;
    f32 one;
    s32 modulated;
    s32 result;
    s32 i;
    s32 strip_hits;
    CarCorner *c;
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
    strip_hits = 0;
    for (i = 0, c = racer->corners; i < 4; i++, c++) {
        entry[i] = 4;
        /* the pointer the modulated-road shape function reads */
        coli_get_state()->ctx = racer->track_queries[i];
        car_phys_update_hover_corner((void *)racer, (void *)c);
        if (!(c->flags & 2) || (modulated && !(c->flags & 8) && racer->ground_proximity > 0.0f)) {
            area = coli_get_state();
            /* slot 4 of the query area holds no hit: the probe met no static collision */
            if (game_scene_work->coli.hits[4].flags == 0) {
                no_static++;
            }
            flags = area->hits[3].flags;
            if (flags & 0xC00) {
                strip_hits++;
            } else if (flags & 0x3E00000) {
                entry[i] = area->hits[3].branch;
            }
            bit = 1 << i;
            probed |= bit;
            if (!(c->flags & 2)) {
                grounded |= bit;
            }
        }
    }
    /* course 15 (Cylinder Knot): contact is removed when every probe without ground hit static collision */
    if (grounded != 0 && no_static == 0 && stage_get_course_id() == 15) {
        grounded = 0;
        zero = 0.0f;
        one = 1.0f;
        for (i = 0; i < 4; i++) {
            c = &racer->corners[i];
            c->flags |= 0xA;
            c->normal_force = zero;
            c->compression = zero;
            vec_set_xyz(&c->normal, zero, one, zero);
            vec_set_xyz(&c->hit_normal, zero, one, zero);
            vec_set_xyz(&c->force, zero, zero, zero);
        }
    }
    if (entry[0] == entry[1] && entry[1] == entry[2] && entry[2] == entry[3]) {
        racer->branch = entry[0];
    }
    if (grounded == 15) {
        quad = &quads.quads[0];
    } else if (grounded == 14) {
        quad = &quads.quads[1];
    } else if (grounded == 13) {
        quad = &quads.quads[2];
    } else if (grounded == 11) {
        quad = &quads.quads[3];
    } else if (grounded == 7) {
        quad = &quads.quads[4];
    } else if (modulated) {
        if (probed == 15) {
            quad = &quads.quads[0];
        } else if (probed == 14) {
            quad = &quads.quads[1];
        } else if (probed == 13) {
            quad = &quads.quads[2];
        } else if (probed == 11) {
            quad = &quads.quads[3];
        } else if (probed == 7) {
            quad = &quads.quads[4];
        }
    }
    if (quad != NULL) {
        psvec_sub(&racer->corners[quad->corners[0]].contact, &racer->corners[quad->corners[1]].contact, &up);
        psvec_sub(&racer->corners[quad->corners[2]].contact, &racer->corners[quad->corners[3]].contact, &edge);
        mathutil_vec_cross_prod(&up, &edge, &up);
        {
            union { f32 f; u32 u; } len_bits;
            len_bits.f = mathutil_vec_normalize_len(&up);
            if ((len_bits.u & 0x7F800000) != 0x7F800000) {
                for (i = 0, c = racer->corners; i < 4; i++, c++) {
                    result = 1;
                    c->hit_normal = up;
                    *normal = c->hit_normal;
                    if (!(c->flags & 8)) {
                        c->normal = up;
                        psvec_scale(&c->normal, c->normal_force, &c->force);
                    }
                }
            }
        }
        if (strip_hits >= 3) {
            racer->surface_flags |= 0x2000000;
            racer->flags2 |= 0x200;
        }
    }
    return result;
}

/* fzgx:end car_phys_update_hover */

f32 car_phys_get_road_heading_cos(void *car) {
    CarBody *obj = (CarBody *)car;
    CarProgress *progress;

    progress = obj->progress;
    if (!(progress->m_search & 0x01800000) || (obj->ground_proximity <= 0.0f)) {
        return (1.0f);
    }
    game_scene_work->scratchVec.x = -av_system_mathutil_data->mtxA[0][2];
    game_scene_work->scratchVec.y = -av_system_mathutil_data->mtxA[1][2];
    game_scene_work->scratchVec.z = -av_system_mathutil_data->mtxA[2][2];
    return mathutil_vec_cos_between_unchecked(&game_scene_work->scratchVec, &progress->road_forward);
}
/* fzgx:end car_phys_get_road_heading_cos */

/* fzgx:begin car_phys_apply_start_shake */
/* t moved away from zero by `min`, so that it is never smaller than that */
static inline f32 away_from_zero(f32 t, f32 min) {
    return t > 0.0f ? t + min : t - min;
}


void car_phys_apply_start_shake(CarBody *self) {
    u32 h;
    u32 a, b;
    f32 fb, fa;
    f32 push[3];
    Vec3 v;
    Vec3 r;
    Vec3 w;

    a = FLOAT_BITS(self->pos.x) ^ FLOAT_BITS(self->pos.y);
    h = FLOAT_BITS(self->pos.z) ^ a;
    h = h ^ FLOAT_BITS(self->engine_speed);
    a = (h ^ FLOAT_BITS(self->angular_momentum.x)) & 0xFFFF;
    b = (h ^ FLOAT_BITS(self->angular_momentum.y)) & 0xFFFF;
    fa = (2.0f * (a / 65536.0f)) - 1.0f;
    fb = 0.5f + (1.5f * (b / 65536.0f));
    v.x = away_from_zero(fa, 0.5f);
    push[0] = 0.0f;
    push[1] = 0.016203703703703703 * self->mass;
    push[2] = 0.0f;
    v.y = 0.0f;
    v.z = fb;
    mathutil_mtxA_rigid_inv_tf_vec(push, (void *)&w);
    mathutil_vec_cross_prod(&v, &w, &r);
    psvec_add(&self->angular_momentum.x, &r.x, &self->angular_momentum.x);
}
/* fzgx:end car_phys_apply_start_shake */

/* fzgx:begin car_phys_throw_wreck */
#define GAME_MAIN_REL_STCOLI_TYPES_H

#define GAME_VEC3_H

static inline f32 car_phys_clamp01(f32 t) {
    if (t < 0.0f) return 0.0f;
    if (t > 1.0f) return 1.0f;
    return t;
}

static inline f32 car_phys_square_positive(f32 t) {
    if (t < 0.0) {
        t = 0.0f;
    } else {
        t = t * t;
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
    k = car_phys_clamp01(t);
    top = 450.0f;
    scale = k * (top / 216.0);

    mathutil_mtxA_tf_vec_xyz((void *)&push, -dir.x, 0.5f, -dir.z);
    psvec_scale(&push, scale * obj->mass, &push);
    obj->flags2 |= 2;
    mathutil_mtxA_rigid_inv_tf_vec(&push, (void *)&local_push);
    psvec_scale(&local_push, 0.5f, &local_push);
    mathutil_vec_cross_prod(&dir, &local_push, &torque);
    psvec_add(&obj->angular_momentum, &torque, &obj->wreck_angular_momentum);
    mathutil_vec_set_len(&obj->ground_normal, &push, 0.2f * (scale * obj->mass));
    psvec_add(&obj->momentum, &push, &obj->momentum);

    if (obj->wreck_timer > 30) {
        obj->flags2 |= 0x20;
        mathutil_mtxA_push();
        mathutil_mtxA_from_mtx(obj->mtx);
        mathutil_mtxA_tf_vec_xyz((void *)&up, 0.0f, 1.0f, 0.0f);
        dot = mathutil_vec_cos_between_unchecked(&up, &obj->ground_normal);
        if (dot < 0.99f) {
            mathutil_vec_cross_prod(&up, &obj->ground_normal, &axis);
            if (car_phys_vec_len(&axis) > 0.1f) {
                t = 1.0f - car_phys_square_positive(dot);
                t = 1365.0f * t;
                mathutil_quat_from_axis_angle((void *)&q, (void *)&axis, t);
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

#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end car_phys_throw_wreck */

/* fzgx:begin car_phys_update_wreck */
void car_phys_update_wreck(CarBody *p) {
	s32 v = VERSION_SELECT(0x3c, 0x3c, 0xf0);
	Car *g;
	f32 z;
	u32 n;
	Vec3 c;

#if VERSION != VERSION_JPN
	if (mode_current != 9) {
		v = 0xf0;
	}
#endif
	if (!(p->flags & 0x2)) {
		car_phys_throw_wreck((void *)p);
	}
	if (p->wreck_timer < 0x3c) {
		psvec_add(&p->wreck_angular_momentum, &p->wreck_angular_momentum_sum, &p->wreck_angular_momentum_sum);
	}
	n = p->wreck_frames + 1;
	p->wreck_frames = n;
	if ((u8)n >= VERSION_SELECT((u16)v, (u16)v, 0xf0)) {
		if (!(p->flags & 0x2)) {
			z = 0.0f;
			p->momentum.x = z;
			p->momentum.y = z;
			p->momentum.z = z;
			c = p->prev_pos;
			p->pos = c;
			g = (Car *)car_get_data(p->index);
			if (!(p->flags2 & 0x90)) {
				p->flags2 = p->flags2 | 0x80;
				p->flags2 = p->flags2 | 0x100;
				g->flags = g->flags | 0x200000;
				if ((s8)(u8)p->port != -1) {
					RumbleSetUnlessRetired((s8)(u8)p->port, (void *)(2), (void *)(0x1e));
				}
			}
			if (game_total_frame_count + p->index == 0) {
				sound_se_play(0xa9092e00);
				if ((s8)(u8)p->camera_slot != -1 && !(p->flags & 0x4000200)) {
					sound_se_play(0xa9091200);
				}
			}
		}
		p->wreck_frames = v;
	}
}
/* fzgx:end car_phys_update_wreck */

/* fzgx:begin car_phys_update_car_ahead_dir */
void car_phys_update_car_ahead_dir(CarBody *self, CarBody *other, f32 distance) {
    if (self->car_ahead_timer == 0) {
        Vec3 vec;

        if (distance < car_phys_vec_len(&self->car_ahead_dir)) {
            mathutil_mtxA_push();
            mathutil_mtxA_from_mtx((void *)(((0xec) + ((char *)self))));
            mathutil_mtxA_set_translate(&self->pos);
            mathutil_mtxA_rigid_inv_tf_point((void *)&other->pos, (void *)&vec);
            mathutil_vec_normalize_len((void *)&vec);
            if (vec.z < -0.1f) {
                self->car_ahead_dir = vec;
                self->car_ahead_index = other->index;
                mathutil_vec_normalize_len((void *)&self->car_ahead_dir);
            }
            mathutil_mtxA_pop();
        }
    } else if (self->car_ahead_index == other->index) {
        mathutil_mtxA_push();
        mathutil_mtxA_from_mtx(self->body_mtx);
        mathutil_mtxA_set_translate(&self->pos);
        mathutil_mtxA_rigid_inv_tf_point((void *)&other->pos, (void *)&self->car_ahead_dir);
        mathutil_vec_normalize_len((void *)&self->car_ahead_dir);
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


static inline int car_phys_is_nonfinite(f32 x) {
    return (*(u32 *)&x & 0x7F800000) == 0x7F800000;
}


f32 car_phys_calc_contact_axis(CarBody *obj, ContactAxisResult *out, Vec3 *src) {
    Vec3 local;
    f32 m;
    f32 ax, ay, az;
    f32 z, y, x;

    mathutil_mtxA_push();
    mathutil_mtxA_from_mtx(obj->body_mtx);
    mathutil_mtxA_set_translate(&obj->pos);
    mathutil_mtxA_rigid_inv_tf_point((void *)src, (void *)&out->dir);
    mathutil_mtxA_rigid_inv_tf_vec(&obj->ground_normal, &local);
    psvec_sub(&out->dir, &local, &out->dir);
    if (car_phys_vec_len(&out->dir) > 0.00000011920929f) {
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
            m = ax;
            vec_set_xyz(&out->axis, out->dir.x, 0.0f, 0.0f);
        } else {
            m = az;
            vec_set_xyz(&out->axis, 0.0f, 0.0f, out->dir.z);
            out->axis_z = out->dir.z;
        }
    } else {
        if (ay > az) {
            m = ay;
            vec_set_xyz(&out->axis, 0.0f, out->dir.y, 0.0f);
        } else {
            m = az;
            vec_set_xyz(&out->axis, 0.0f, 0.0f, out->dir.z);
            out->axis_z = out->dir.z;
        }
    }
    mathutil_vec_normalize_len(&out->axis);

    x = obj->momentum.x;
    if (car_phys_is_nonfinite(x) || car_phys_is_nonfinite(y = obj->momentum.y) || car_phys_is_nonfinite(z = obj->momentum.z)) {
        out->speed = 0.0f;
    } else {
        out->speed = mathutil_sqrt(mathutil_sum_of_sq_3(x, y, z)) / obj->mass;
    }
    mathutil_mtxA_tf_vec(&out->axis, &out->axis);
    mathutil_mtxA_pop();
    return PPC_FABS(m);
}


#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end car_phys_calc_contact_axis */

/* fzgx:begin car_phys_update_restart */
#include "mathutil_lc.h"

#define RESTART_CLAMP(value, bound) ((value) < (bound) ? (bound) : ((value) > 1.0f ? 1.0f : (value)))

s32 car_phys_update_restart(CarBody *m) {
    u32 timer;
    Vec3 restart_pos;
    s32 i;

    if (m->collision_ignore_timer != 0) {
        m->collision_ignore_mask = -1;
        m->collision_ignore_timer--;
    }
    if (m->restart_timer != 0) {
        m->collision_ignore_mask = -1;
        m->collision_ignore_timer = 60;
        m->restart_timer--;
        if (m->restart_timer == 179 && m->camera_slot != -1) {
            if ((m->flags & 0x4000200) == 0) {
                sound_se_play(0xA9092200);
            }
        }
        if (m->restart_timer == 170 && m->camera_slot != -1) {
            if ((m->flags & 0x4000200) == 0) {
                sound_se_play(0xA9092300);
            }
        }
        if (m->restart_timer == 20 && m->camera_slot != -1) {
            if ((m->flags & 0x4000200) == 0) {
                sound_se_play(0xA9092500);
            }
        }
        if (m->restart_timer == 0) {
            if (m->camera_slot != -1) {
                if ((m->flags & 0x4000200) == 0) {
                    sound_se_play(0xA9092600);
                }
            }
            if (m->camera_slot != -1) {
                if ((m->flags & 0x4000200) == 0) {
                    sound_se_play(0xA9092400);
                }
            }
            if (m->camera_slot != -1) {
                if ((m->flags & 0x4000200) == 0) {
                    sound_se_play(0xA9061C00);
                }
            }
        }
        if ((m->flags & 0x10000000) != 0) {
            m->restart_timer = 0;
            mathutil_mtxA_push();
            mathutil_mtxA_from_mtx(&m->mtx);
            psvec_set(&m->pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
            psvec_set(&m->prev_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
            mathutil_mtxA_set_translate_at(&mathutilData->mtxA[0][0], 0.0f, 0.0f, 0.0f);
            mathutil_mtxA_to_mtx(&m->body_mtx);
            mathutil_mtxA_to_mtx(&m->prev_body_mtx);
            mathutil_mtxA_pop();
            if (m->camera_slot != -1) {
                if ((m->flags & 0x4000200) == 0) {
                    sound_se_play(0xA9092400);
                }
            }
        }
        timer = m->restart_timer;
        if (m->restart_timer == 0) {
            m->flags &= 0xFFFF7FFF;
            return 0;
        } else {
            if (timer < 20) {
                m->flags |= 0x8000;
                return 0;
            } else {
                if (timer < 150.0) {
                    if (timer == 149.0 && m->camera_slot != -1) {
                        if ((m->flags & 0x4000200) == 0) {
                            sound_se_play(0xA9091200);
                        }
                    }
                    timer = m->restart_timer;
                    if (timer - 60 < 45.0f) {
                        m->restart_blend_speed -= 0.00049382716f;
                    } else {
                        m->restart_blend_speed += 0.00049382716f;
                    }
                    m->restart_blend += m->restart_blend_speed;
                    m->restart_blend = RESTART_CLAMP(m->restart_blend, 0.0f);
                    game_scene_work->scratchVec.x = m->restart_body_mtx[0][3];
                    game_scene_work->scratchVec.y = m->restart_body_mtx[1][3];
                    game_scene_work->scratchVec.z = m->restart_body_mtx[2][3];
                    restart_pos.x = m->restart_target_mtx[0][3];
                    restart_pos.y = m->restart_target_mtx[1][3];
                    restart_pos.z = m->restart_target_mtx[2][3];
                    mathutil_vec_lerp(&game_scene_work->scratchVec, &restart_pos, &m->pos, m->restart_blend);
                    mathutil_mtx_quat_slerp(&m->restart_body_mtx, m->restart_blend, &m->restart_target_mtx, &m->body_mtx);
                    m->body_mtx[0][3] = m->body_mtx[1][3] = m->body_mtx[2][3] = 0.0f;
                    mathutil_mtx_quat_slerp(&m->restart_mtx, m->restart_blend, &m->restart_target_mtx, &m->mtx);
                    m->mtx[0][3] = m->pos.x;
                    m->mtx[1][3] = m->pos.y;
                    m->mtx[2][3] = m->pos.z;
                    if (m->restart_timer == 20) {
                        m->pos.x = m->restart_target_mtx[0][3];
                        m->pos.y = m->restart_target_mtx[1][3];
                        m->pos.z = m->restart_target_mtx[2][3];
                        mathutil_mtx_copy_3x3(&m->restart_body_mtx, &m->body_mtx);
                        m->body_mtx[0][3] = m->body_mtx[1][3] = m->body_mtx[2][3] = 0.0f;
                        mathutil_mtx_copy(&m->restart_mtx, &m->mtx);
                        m->mtx[0][3] = m->pos.x;
                        m->mtx[1][3] = m->pos.y;
                        m->mtx[2][3] = m->pos.z;
                        car_phys_restart(m);
                        m->flags |= 0x8000;
                        mathutil_mtxA_push();
                        mathutil_mtxA_translate_xyz(0.0f, 1.0f, 0.0f);
                        for (i = 0; i < 4; i++) {
                            psvec_set(&m->body_points[i].sweep_start, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                        }
                        car_phys_calc_course_push(m);
                        mathutil_mtxA_pop();
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    if (timer < 180) {
                        if (timer == 150.0) {
                            m->restart_blend_speed = m->restart_blend = 0.0f;
                            mathutil_mtx_copy_3x3(&m->body_mtx, &m->restart_body_mtx);
                            m->restart_body_mtx[0][3] = m->pos.x;
                            m->restart_body_mtx[1][3] = m->pos.y;
                            m->restart_body_mtx[2][3] = m->pos.z;
                            mathutil_mtx_copy(&m->mtx, &m->restart_mtx);
                            mathutil_mtxA_push();
                            car_calc_mtxA_from_restart_pos(m);
                            mathutil_mtxA_to_mtx(&m->restart_target_mtx);
                            mathutil_mtxA_pop();
#if VERSION != VERSION_JPN
                            return 1;
#endif
                        }
#if VERSION == VERSION_JPN
                        return 0;
#endif
                    } else {
                        m->mtx[0][3] = m->pos.x;
                        m->mtx[1][3] = m->pos.y;
                        m->mtx[2][3] = m->pos.z;
                    }
                }
            }
        }
    }
    return 0;
}

#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
#undef RESTART_CLAMP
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
        memset(progress, 0, (uintptr_t)&((CarProgress *)0)->best_lap_index);
        progress->needs_sect_search = 0;
        progress->sects = progress->followed_sects;
        progress->sect_ratios = progress->followed_ratios;
        progress->in_sect[0] = -1;
        progress->followed_sects[0] = -1;
        progress->nearest_sects[0] = -1;
    }
}
/* fzgx:end car_phys_clear_course_state */
