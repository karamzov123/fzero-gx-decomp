#ifndef GAME_MAIN_REL_CPU_DRIVER_H
#define GAME_MAIN_REL_CPU_DRIVER_H

#include "types.h"
#include "layout_check.h"

/* CpuDriver.flags; car.c takes the requests for buttons */
#define CPU_SCRIPTED 0x1  /* CpuDriver.mode decides */
#define CPU_IN_FORMATION 0x2  /* the winning run */
#define CPU_NO_ATTACKS 0x4
#define CPU_SCRIPT_13 0x8  /* modes 13 and 14 set it; nothing reads it */
#define CPU_NO_BOOST 0x10
#define CPU_SLOWER 0x4000  /* from its parameters */
#define CPU_FASTER 0x8000  /* from its parameters */
#define CPU_ON_OTHER_BRANCH 0x10000
#define CPU_BOOST_AGAIN 0x20000  /* when the boost that runs is over */
#define CPU_FAR_OFF_LINE 0x40000
#define CPU_SHARP_TURN 0x80000
#define CPU_SPIN_REQUEST 0x100000
#define CPU_STRONG_BOOST 0x200000  /* its machine, like the next three */
#define CPU_TIGHT_SLIDE 0x400000
#define CPU_VERY_SLIPPERY 0x800000
#define CPU_SLIPPERY 0x1000000
#define CPU_CHOOSE_STATE 0x2000000
#define CPU_TO_RECHARGE 0x4000000
#define CPU_WAITS_FOR_START 0x8000000
#define CPU_IN_ZONE 0x10000000
#define CPU_NEW_RACE 0x20000000
#define CPU_COMBO_REQUEST 0x40000000
#define CPU_BOOST_REQUEST 0x80000000

/* CpuDriver.state, next_state */
#define CPU_STATE_AHEAD 0  /* ahead of every player: holds back */
#define CPU_STATE_NORMAL 1
#define CPU_STATE_BEHIND 2  /* behind every player: catches up */
#define CPU_STATE_TURN_BACK 3  /* stands across the road */
#define CPU_STATE_HIT_WALL 4
#define CPU_STATE_PASS 5  /* goes round target_car */
#define CPU_STATE_ATTACK 6  /* spins into target_car */

/* The state of the CPU driver of one machine (CarBody.cpu_driver, NULL for a player's machine). car.c allocates it;
 * enemy_ctrl.c and enemy_ctrl_d.c write the controls that car.c then reads as if they came from a pad. */
typedef struct CpuDriver {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 steer;
    /* 0x08 */ f32 pitch;
    /* 0x0C */ f32 accel;
    /* 0x10 */ f32 brake;
    /* 0x14 */ f32 slide;
    /* 0x18 */ f32 target;
    /* 0x1C */ f32 lateral; /* position across the road */
    /* 0x20 */ f32 prev_lateral;
    /* 0x24 */ f32 line_slack;
    /* 0x28 */ u8 state;
    /* 0x29 */ u8 next_state;
    /* 0x2A */ u8 target_car;
    /* 0x2B */ u8 zone;
    /* 0x2C */ u8 state_timer;
    /* 0x2D */ u8 wall_hit_frames;
    /* 0x2E */ u8 start_hold_timer;
    /* 0x2F */ u8 timer;
    /* 0x30 */ u8 blink;
    /* 0x31 */ u8 lane;
    /* 0x32 */ u8 mode;
    /* 0x33 */ u8 saved_lane; /* 0xFF: none */
    /* 0x34 */ u8 next_lane;
    /* 0x35 */ u8 recover_timer;
    /* 0x36 */ u8 zone_type;
    /* 0x37 */ u8 start_delay;
    /* 0x38 */ u8 param; /* index into the CPU parameter table */
    /* 0x39 */ u8 cooldown;
    /* 0x3A */ u8 boost_wait_timer;
    /* 0x3C */ u32 sect_index;
    /* 0x40 */ s32 heap; /* the heap this block came from */
    /* 0x44 */ f32 last_pos;
    /* 0x48 */ u8 pad_48[0x40];
} CpuDriver; /* 0x88 */

CHECK_SIZE(CpuDriver, 0x88);

#endif
