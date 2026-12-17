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

extern PADStatus lbl_1_bss_9C8[4];     /* per port, as PADRead returned it */
extern GamePad lbl_1_bss_9F8[4]; /* one per controller port */
extern PadPortAxes lbl_1_bss_A48[4];
extern PadAxisValues lbl_1_bss_BF0[4];
extern GamePad lbl_1_bss_D58;    /* every connected port's words ORed: "any pad" */

#endif
