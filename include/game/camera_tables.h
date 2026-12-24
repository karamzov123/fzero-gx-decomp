#ifndef GAME_CAMERA_TABLES_H
#define GAME_CAMERA_TABLES_H

#include "types.h"
#include "game/vec3.h"

/* Constant tables of main_rel's camera_b.c. */

/* One end of a transition. */
typedef struct TransitionKey {
    u32 flags;
    Vec3 position;
    Vec3 target;
    f32 value;
    s16 roll;
    s16 pad;
} TransitionKey;  /* 0x24 */

/* A camera transition: frames it takes, fraction used by mode 2, both ends, and how to blend them. */
typedef struct TransitionPreset {
    s32 frames;
    f32 fraction;
    TransitionKey from;
    TransitionKey to;
    s16 duration;
} TransitionPreset;  /* 0x54 */

/* A fixed camera relative to the car (camera_b.c, view kind 1). */
typedef struct GameCameraPose {
    Vec3 position;
    Vec3 target;
    s16 roll;
    s16 unread_half;
    u32 unread_word;
} GameCameraPose;  /* 0x20 */

/* Three views: height, distance and pitch (binary angle) each. */
typedef struct CameraView {
    f32 y;
    f32 z;
    s16 pitch;
} CameraView;

typedef struct CameraViewSet {
    CameraView view[3];
} CameraViewSet;  /* 0x24 */

#endif
