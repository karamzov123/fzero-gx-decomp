#ifndef GAME_MAIN_REL_BG_CAS_B_TYPES_H
#define GAME_MAIN_REL_BG_CAS_B_TYPES_H

#include "types.h"
#include "game/vec3.h"

typedef struct {
    s32 active;      // 0x0
    Vec3 pos;        // 0x4
    Vec3 vel;        // 0x10
    Vec3 scale;      // 0x1C
    f32 mtx[3][4];   // 0x28
    s32 tex;         // 0x58
    s8 off[4];       // 0x5C
} BgBigWaterLayer;

typedef struct {
    s32 active;        // 0x0
    u8 id;             // 0x4
    u8 pad_5[3];
    s32 flags[3];      // 0x8
    BgBigWaterLayer scroll[3]; // 0x14
    BgBigWaterLayer warp[3]; // 0x134
    u8 tex_index[4];         // 0x254
    f32 warp_s[3];         // 0x258
    f32 warp_t[3];         // 0x264
} BgBigWater;

#endif
