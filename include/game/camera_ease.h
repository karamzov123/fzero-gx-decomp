#ifndef GAME_CAMERA_EASE_H
#define GAME_CAMERA_EASE_H

#include "types.h"

/* ease-in-out playback */
typedef struct {
    f32 t;
    f32 end;
    f32 remaining;
    f32 total;
    f32 speed;
    f32 accel;
} CamEase;

/* how a camera moves from key to key; the names are those of the free camera editor */
enum {
    CAMERA_EASE_NONE = 0, /* constant speed */
    CAMERA_EASE_OUT = 2, /* a share of the rest in each frame */
    CAMERA_EASE_IN_OUT = 3,
};

#endif
