#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H

// The machine records shared by car_test.c and car.c (both carried identical copies of the model
// and texture types). car_bodies points to an array of CarBody, one per machine
// (car_init_bodies allocates car_body_count * 0x620 bytes); car_records points to an array of
// Car (car_init_models allocates count * 0x440 bytes), whose body member points into the CarBody
// array. car.c's functions used to view the two records (and the progress record a body's
// progress points to) through some sixty private layouts; these are their union. Hand-owned
// (librarian).

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"

/* Car::lod, named by the car test screen (lod_names). */
enum {
    CARLOD_HI,
    CARLOD_MHI,
    CARLOD_MLOW,
    CARLOD_LOW,
    CARLOD_CRASH,
    CARLOD_NODISP,
};

typedef struct CarModelItem {
    u32 flags;
    u8 pad_4[0x1C];
} CarModelItem;

/* one model of a machine */
typedef struct CarModel {
    u8 pad_0[8];
    Vec3 center;
    f32 radius;
    u16 ntex;
    u8 pad_1A[0x26];
    CarModelItem items[1];
} CarModel;

typedef struct CarModelEntry {
    CarModel *model;
    char *name;
} CarModelEntry;

typedef struct CarModelInfo {
    s32 count;
    CarModel *model;
    CarModelEntry *entries;
} CarModelInfo;

/* one level of detail of a machine */
typedef struct CarLod {
    CarModel **models;
    CarModelInfo *info;
    s16 min_screen_size;
    u8 pad_A[0x2];
} CarLod;

typedef struct CarTex {
    u32 flags;
    u32 data_offset;
    u16 width;
    u16 height;
    u16 max_lod;
    u16 pad_e;
} CarTex;

typedef struct CarTexList {
    u32 count;
    CarTex *items;
    u32 file;
} CarTexList;

#include "game/main_rel/parts.h"

#include "game/main_rel/car_progress.h"

/* the last two answers of a track query: cur and prev point at results[0] and results[1] and trade places */
typedef struct TrackResult {
    s32 count;
    u32 flags;
    s32 any;
    Vec3 center_push;
    u32 wall_side_flags;
    void *segments[4];      /* a track segment of any shape */
    f32 widths[4];
    u32 masks[4];
    s32 ids[4];
} TrackResult;

CHECK_SIZE(TrackResult, 0x5C);

typedef struct TrackQuery {
    TrackResult *cur;
    TrackResult *prev;
    TrackResult results[2];
} TrackQuery;

/* key positions of the last ten track nodes whose curves were evaluated (coli_apply_node_curves) */
typedef struct CurveCache {
    u32 count;
    void *nodes[10];
    s32 cursors[10][9];
} CurveCache;

/* one of the four corners of a body (0x5C bytes) */
typedef struct CarCorner {
    u32 flags;      /* 2: in contact with the ground */
    f32 cleared_float;
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 contact;    /* position in the world */
    Vec3 normal;    /* two normals of the track */
    Vec3 hit_normal;
    f32 compression;     /* compression and length of the suspension */
    f32 rest_length;
    Vec3 force;    /* its force, and the magnitude */
    f32 normal_force;
} CarCorner;

/* one of four 0x30-byte records at CarBody+0x3B4 */
typedef struct BodyPoint {
    Vec3 pos;
    Vec3 sweep_start;
    Vec3 world_pos;
    Vec3 push;
} BodyPoint;

/* the body state of a machine (0x620 bytes) */
typedef struct CarBody {
    u32 flags;
    s16 index;
    s16 kind;
    f32 mass;
    f32 grip_limit;
    f32 grip_factor;
    f32 steer_torque;
    f32 slide_steer_torque;
    f32 slide_yaw_scale;
    f32 steer_yaw_scale;
    f32 drift_torque_scale;
    f32 drift_grip_limit;
    f32 slip_scale;
    f32 damage_scale;
    f32 camera_follow_rate;
    f32 camera_up_rate;
    char name[0x20];
    u8 pad_5C[0x20];
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 momentum;
    Vec3 angular_momentum;
    f32 inertia_x;
    f32 inertia_y;
    f32 inertia_z;
    f32 local_momentum_x;
    f32 local_momentum_y;
    f32 local_momentum_z;
    f32 tilt_impulse_x;
    f32 tilt_impulse_z;
    f32 steer_momentum_x;
    f32 steer_momentum_y;
    f32 steer_momentum_z;
    f32 max_speed;
    f32 start_charge;
    f32 cleared_float_a;
    f32 cleared_float_b;
    f32 cleared_float_c;
    f32 body_mtx[3][4];
    f32 prev_body_mtx[3][4];
    f32 mtx[3][4];
    f32 speed;
    f32 air_pitch;
    f32 energy;
    s16 camera_road_up_flag;
    u8 boost_timer;
    u8 boost_drain_timer;
    f32 boost_lift;
    u32 spin_angle;
    u16 spin_speed;
    u8 spin_dir;
    u8 brake_frames;
    Vec3 push_max;
    Vec3 push_min;
    Vec3 course_push;
    Vec3 ground_normal;
    f32 ground_proximity;
    s32 ground_sect;
    f32 ground_ratio;
    Vec3 ground_point;
    Vec3 unread_pos_copy;
    f32 slide_roll_sum;
    f32 slide_roll;
    f32 pitch;
    f32 slide;
    f32 steer;
    f32 accel;
    f32 brake;
    f32 unread_reset_float;
    f32 prev_steer;
    u16 points;
    u8 attack_destroy_count;
    u8 wall_hit_frames;
    u16 restart_timer;
    u8 wall_hit_timer;
    u8 boost_count;
    u32 surface_flags;
    u32 ground_search;
    f32 accel_power;
    f32 engine_speed;
    f32 boost_thrust;
    f32 top_speed_factor;
    f32 boost_power;
    f32 boost_duration;
    f32 side_speed_drag;
    f32 engine_speed_loss;
    u8 thrust_cut_timer;
    u8 thrust_cut_frames;
    u8 pad_242[0x2];
    CarCorner corners[4];
    BodyPoint body_points[4];
    s8 port;
    s8 camera_slot;             /* the player who drives it, -1 for the CPU */
    u8 grip_timer;
    u8 grip_frames;
    f32 drag;
    u32 frame_count;
    u8 side_attack_timer;
    u8 run_frames;
    u8 destroy_count;
    u8 air_frames;
    void *cpu_driver;  /* the CPU driver's state */
    TrackQuery *track_queries[4];  /* one per corner */
    CurveCache *curve_cache;
    CarProgress *progress;
    Vec3 effect_pos_x;
    f32 damage;
    s16 slide_roll_angle;
    u8 dash_plate_count;
    u8 out_se_played;
    Vec3 car_ahead_dir;
    u8 car_ahead_timer;
    u8 car_ahead_index;
    u8 restart_count;
    u8 side_attack_tap;
    u8 countdown_timer;
    u8 collide_damage_timer;
    u16 boost_lock_timer;
    Vec3 frame_start_pos;
    f32 draw_yaw_target;
    f32 draw_yaw;
    f32 boost_drain_scale;
    u16 wreck_timer;
    u8 pad_4E2[0x2];
    Vec3 wreck_angular_momentum_sum;
    Vec3 wreck_angular_momentum;
    u32 ground_surface_flags;
    Vec3 unread_push;
    u8 branch;
    u8 wreck_frames;
    u8 cpu_takeover;
    u8 corner_override_latch;
    f32 collision_radius;
    u32 collision_ignore_mask;
    f32 restart_blend;
    f32 restart_blend_speed;
    f32 restart_body_mtx[3][4];
    f32 restart_mtx[3][4];
    f32 lateral_force;
    f32 bound_radius;
    f32 half_width;
    u32 flags2;
    u8 controller_kind;
    u8 cleared_byte;
    u8 destroy_reward_timer;
    u8 no_damage_timer;
    f32 restart_target_mtx[3][4];
    f32 draw_quat[4];
    f32 idle_sway;
    u8 collision_ignore_timer;
    u8 retired_rumble_timer;
    u16 max_energy;
    u8 pad_5DC[0x4];
    f32 tilt_mtx[3][4];
    f32 side_attack_kick;
    s8 side_attack_dir;
    u8 pad_615[0x7];
    u32 ground_flags;
} CarBody;

CHECK_SIZE(CarBody, 0x620);

/* run on each machine as it is set up (CarCalc) */
typedef void (*CarHook)(CarBody *car);

/* a 0x14-byte record of a machine; the first 12 bytes are copied out as a vector */
typedef struct CarJoint {
    Vec3 pos;
    u8 pad_C[0x8];
} CarJoint;

/* one machine (0x440 bytes) */
typedef struct Car {
    u8 pad_0[2];
    s8 part_count;
    u8 pad_3[0x205];
    CarJoint joints[14];
    s16 index;
    u8 pad_322[0x2];
    s32 archive_id;
    s8 kind;
    u8 pad_329[3];
    CarBody *body;
    u8 *part_mtxs;
    CarLod lods[6];
    CarTexList *tex[4];
    u8 lod_mask;
    u8 pad_38D[0x3];
    u32 flags;
    struct Driver *drivers[3];  /* the driver who sits in it comes first (game/driver.h) */
    CarPart *parts;
    void *emblem_models;
    u32 tex_size;
    f32 tex_percent;
    u32 vtx_num;
    f32 vtx_percent;
    s16 cv;
    s16 lod;
    s32 override_color;
    void *tex_copies[8];
    u32 tex_copy_sizes[8];
    void *gma_copies[5];
    u32 gma_copy_sizes[5];
    /* Some member needs 8-byte alignment: the Japanese executable pads the array game_customize_car_models (game.c) to an
       8-byte boundary. Which member it is is not known. */
    u64 pad_428[3];
} Car;

#endif  // GAME_MAIN_REL_CAR_TYPES_H
