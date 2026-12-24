#ifndef GAME_CPU_DRIVER_H
#define GAME_CPU_DRIVER_H

#include "types.h"
#include "layout_check.h"

/* state of the CPU driver of one car (CarBody.cpu_driver); the first six words are its pad output */
typedef struct CpuDriver {
    u32 flags;
    f32 steer;
    f32 pitch;
    f32 accel;
    f32 brake;
    f32 slide;
    f32 target;
    f32 lateral;
    f32 prev_lateral;
    f32 line_slack;
    u8 state;
    u8 next_state;
    u8 target_car;
    u8 zone;
    u8 state_timer;
    u8 wall_hit_frames;
    u8 start_hold_timer;
    u8 timer;
    u8 blink;
    u8 lane;
    u8 mode;
    u8 saved_lane;
    u8 next_lane;
    u8 recover_timer;
    u8 zone_type;
    u8 start_delay;
    u8 param;
    u8 cooldown;
    u8 boost_wait_timer;
    u8 pad_3B;
    u32 sect_index;
    u32 heap;  /* the heap it was allocated from */
    f32 last_pos;
    u8 pad_48[0x40];
} CpuDriver;

CHECK_OFFSET(CpuDriver, mode, 0x32);
CHECK_OFFSET(CpuDriver, heap, 0x40);
CHECK_SIZE(CpuDriver, 0x88);

#endif
