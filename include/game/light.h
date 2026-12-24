#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

/* A light definition, as light.c keeps them in .data and CalcSingleLight loads them. Hand-owned. */
#include "types.h"

typedef struct LightDef {
    /* +0x00 */ f32 pos[3];
    /* +0x0C */ f32 dir[3];
    /* +0x18 */ u8 ambient[4];
    /* +0x1C */ u8 color[4];
    /* +0x20 */ u8 kind;
    /* +0x24 */ f32 distance;
    /* +0x28 */ f32 brightness;
    /* +0x2C */ f32 spot_fn;
    /* +0x30 */ f32 cutoff;
} LightDef;

/* A light definition with the definition it is used with. */
typedef struct LightPair {
    LightDef *light;
    LightDef *base;
    u32 end;
} LightPair;

extern LightPair *background_course_lights[21]; /* the courses' scene lights */
extern LightPair *background_car_lights[21]; /* the courses' machine lights */
extern LightDef light_menu_def; /* the menus' scene light; several screens turn a copy of it by 45 degrees */

#endif
