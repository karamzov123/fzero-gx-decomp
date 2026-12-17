#ifndef GAME_PAD_STATE_H
#define GAME_PAD_STATE_H

/* The frame's button state main_rel's _prolog_b.c rebuilds (defined there). Hand-owned. */
#include "dolphin/pad.h"
#include "game/pad.h"

/* The stick, trigger and analog button bytes of a PADStatus. */
typedef struct PadAxes {
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
} PadAxes;

/* One port's clamped axes, this frame and last. */
typedef struct PadPortAxes {
    PadAxes held;
    PadAxes prev;
} PadPortAxes;

/* The axes after the port's calibration, divided by 100. */
typedef struct PadAxisValues {
    f32 stickX;
    f32 stickY;
    f32 substickX;
    f32 substickY;
    f32 triggerLeft;
    f32 triggerRight;
    f32 analogA;
    f32 analogB;
} PadAxisValues;

/* One port's driving input after the player's button configuration; the analog values are 0..100, signed for steer,
 * accel and brake (rel/main_rel/pad_analog.h has them divided by 100). */
typedef struct PadControl {
    u8 requests; /* 0x02/0x01 next/previous camera view, 0x04 pitch and 0x08 side past 0.97, the others are configured buttons */
    s8 steer;
    s8 accel;
    s8 brake;
    u8 pitch;
    u8 side;
} PadControl;

extern PADStatus lbl_1_bss_9C8[4];     /* per port, as PADRead returned it */
extern GamePad lbl_1_bss_9F8[4]; /* one per controller port */
extern PadPortAxes lbl_1_bss_A48[4];
extern PadControl lbl_1_bss_A88[4];
extern PadAxisValues lbl_1_bss_BF0[4];
extern u8 lbl_1_bss_CC0[4];             /* request bits that are new this frame */
extern u8 lbl_1_bss_D70[8];             /* lbl_1_data_2B60 as the race uses it (a replay brings its own) */
extern GamePad lbl_1_bss_D58;    /* every connected port's words ORed: "any pad" */

#endif
