#ifndef GAME_MAIN_REL_ENEMY_CTRL_TYPES_H
#define GAME_MAIN_REL_ENEMY_CTRL_TYPES_H

#include "types.h"
#include "game/vec3.h"
#include "game/vec3.h"

typedef struct {
    u32 zone;
    Vec3 pos;
    u32 mask;
} CpuSlot;

#endif
