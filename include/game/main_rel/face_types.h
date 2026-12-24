#ifndef GAME_MAIN_REL_FACE_TYPES_H
#define GAME_MAIN_REL_FACE_TYPES_H

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"

/* One row of the race display's list of pilot faces (face.c). */
typedef struct FaceListEntry {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 car_index;
    /* 0x08 */ u32 stock_car;
    /* 0x0C */ u8 pad_C[0x4];
    /* 0x10 */ u32 shown_rank;
    /* 0x14 */ u32 rank;
    /* 0x18 */ s32 player;       /* -1: a CPU driver */
    /* 0x1C */ u32 change_delay;
    /* 0x20 */ Vec3 eye_pos;     /* of the camera that films the face */
    /* 0x2C */ Vec3 pos;
    /* 0x38 */ u32 shake_timer;
    /* 0x3C */ u32 hop_timer;
    /* 0x40 */ u8 pad_40[0x20];
    /* 0x60 */ void *texture;    /* the face is drawn into it, 64 x 64 */
} FaceListEntry;

CHECK_OFFSET(FaceListEntry, texture, 0x60);

#endif
