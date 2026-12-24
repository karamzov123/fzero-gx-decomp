#ifndef REL_INTERVIEW_CAM_PARAMS_H
#define REL_INTERVIEW_CAM_PARAMS_H

#include "types.h"
#include "game/vec3.h"

/* one interview camera preset: mode word, eye and target positions, the field of view and the roll angle (0x24 bytes) */
typedef struct CamParams {
    u32 frame;
    Vec3 eye;
    Vec3 target;
    f32 fov;
    s16 roll;
    u8 pad_22[2];
} CamParams;

#endif
