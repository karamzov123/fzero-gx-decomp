#ifndef GAME_MAIN_REL_SHADOW_MAP_H
#define GAME_MAIN_REL_SHADOW_MAP_H

#include "types.h"
#include "layout_check.h"
#include "game/main_rel/car_types.h"

/* The shadow of one machine, drawn into its own texture (shadowmap.c). */
typedef struct ShadowMap {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 state;
    /* 0x08 */ f32 alpha;
    /* 0x0C */ f32 mtx[3][4];
    /* 0x3C */ void *texObj;
    /* 0x40 */ void *texBuf;
    /* 0x44 */ Car *model;
    /* 0x48 */ CarBody *target;     /* the machine that casts it */
} ShadowMap;

CHECK_SIZE(ShadowMap, 0x4C);

#endif
