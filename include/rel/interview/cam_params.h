#ifndef REL_INTERVIEW_CAM_PARAMS_H
#define REL_INTERVIEW_CAM_PARAMS_H

#include "types.h"
#include "game/vec3.h"

/* one interview camera preset: mode word, eye and target positions, a scalar, and a sub-state halfword (0x24 bytes) */
typedef struct CamParams {
    u32 unk_0;
    Vec3f eye;
    Vec3f target;
    f32 unk_1C;
    s16 unk_20;
    u8 pad_22[2];
} CamParams;

#endif
