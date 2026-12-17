#ifndef GAME_BG_FOR_CAMERA_H
#define GAME_BG_FOR_CAMERA_H

#include "game/vec3.h"

/* The fixed camera, which FixCameraExec runs (0xA0 bytes). */
typedef struct BgForCamera {
    Vec3 pos;           /* 0x00 */
    Vec3 prevPos;       /* 0x0C */
    Vec3 target;        /* 0x18 */
    Vec3 up;            /* 0x24 */
    f32 fovy;           /* 0x30 */
    f32 aspect;         /* 0x34 */
    f32 near;           /* 0x38 */
    f32 far;            /* 0x3C */
    f32 projMtx[3][4];  /* 0x40 */
    f32 viewMtx[3][4];  /* 0x70 */
} BgForCamera;

extern BgForCamera lbl_1_bss_7ADE8;

#endif
