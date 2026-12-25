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
 * pitch and slide (rel/main_rel/pad_analog.h has them divided by 100). */
typedef struct PadControl {
    u8 requests; /* bits PAD_REQ_x */
    s8 steer;
    s8 pitch;
    s8 slide;
    u8 accel;
    u8 brake;
} PadControl;

/* Bit numbers of PadControl.requests and pad_new_requests. */
#define PAD_REQ_PREV_VIEW 0
#define PAD_REQ_NEXT_VIEW 1
#define PAD_REQ_ACCEL 2       /* pressed past 0.97 */
#define PAD_REQ_BRAKE 3       /* the same */
#define PAD_REQ_SLIDE_BOTH 4  /* both slide directions at once */
#define PAD_REQ_SPIN_ATTACK 5
#define PAD_REQ_BOOST 6
#define PAD_REQ_SIDE_ATTACK 7

extern PADStatus pad_status[4];     /* per port, as PADRead returned it */
extern GamePad pad_buttons[4]; /* one per controller port */
extern PadPortAxes pad_axes[4];
extern PadControl pad_controls[4];
extern PadAxisValues pad_axis_values[4];
extern u8 pad_new_requests[4];             /* request bits that are new this frame */
extern u8 pad_wheel_steering_on[8];             /* pad_wheel_steering_settings as the race uses it (a replay brings its own) */
extern GamePad pad_any_buttons;    /* every connected port's words ORed: "any pad" */

#endif
