#ifndef GAME_MACHINE_PARAMETERS_H
#define GAME_MACHINE_PARAMETERS_H

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"

/* MachineParameters.body_flags */
#define MACHINE_NO_DRIFT_CAMERA 0x1
#define MACHINE_PART_FLAG_2 0x2  /* nothing reads it */

/* A machine's handling parameters. Custom parts use the same record; parts_calc_car_parameters combines three of them into one. */
typedef struct MachineParameterRecord {
    const char *name;
    f32 weight;          /* 0x04: kg */
    f32 accel_power;
    f32 top_speed_factor;
    f32 grip_limit;
    f32 drift_grip_limit;
    f32 grip_factor;
    f32 slip_scale;
    f32 steer_torque;
    f32 slide_steer_torque;
    f32 slide_yaw_scale;
    f32 steer_yaw_scale;
    f32 drift_torque_scale;
    f32 boost_power;
    f32 boost_duration;
    f32 side_speed_drag;
    f32 engine_speed_loss;
    f32 damage_scale;
    u8 grip_frames;
    u8 body_flags;
    u8 pad_4A[2];
    f32 camera_follow_rate;
    f32 camera_up_rate;
    Vec3 corner_pos[4];   /* 0x54 */
    Vec3 point_pos[4];   /* 0x84 */
} MachineParameterRecord; /* 0xB4 */

typedef struct MachineParameterTable {
    MachineParameterRecord entries[41];
    u8 unused_zero_tail[0x38C]; /* Measured zero-filled storage, not compiler padding. */
} MachineParameterTable;

extern MachineParameterTable machine_parameters;

/* game/cardata.lz. main_load_car_data maps it at a fixed address; on another platform CAR_DATA is the loaded block. */
typedef struct CarData {
    MachineParameterRecord machines[41]; /* the names below start with the last one */
    u8 unk_1CD4[0xC];
    char machine_names[0x224];                /* 0x1CE0: one string after the other */
    MachineParameterRecord bodies[25];        /* 0x1F04 */
    MachineParameterRecord cockpits[25];      /* 0x3098 */
    MachineParameterRecord boosters[25];      /* 0x422C */
    char parts_name[0xC40];                   /* 0x53C0: one name for all of them */
} CarData;
CHECK_SIZE(CarData, 0x6000);

#ifndef CAR_DATA /* a platform can have an object of its own */
#define CAR_DATA ((CarData *)0x23800000) /* fzgx-allow: A2 fixed address of mmu_map_range */
#endif

#endif
