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

#endif
