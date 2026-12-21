#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

/* A light definition, as light.c keeps them in .data and CalcSingleLight loads them. Hand-owned. */
#include "types.h"

typedef struct LightDef {
    /* +0x00 */ f32 pos[3];
    /* +0x0C */ f32 dir[3];
    /* +0x18 */ u8 color[4];
    /* +0x1C */ u8 ambient[4];
    /* +0x20 */ u8 kind;
    /* +0x24 */ f32 distance;
    /* +0x28 */ f32 brightness;
    /* +0x2C */ f32 unk_2C;
    /* +0x30 */ f32 cutoff;
} LightDef;

/* A light definition with the definition it is used with. */
typedef struct LightPair {
    LightDef *light;
    LightDef *base;
    u32 unk_8;
} LightPair;

extern LightPair *lbl_1_data_2A8D8[21]; /* the courses' scene lights */
extern LightPair *lbl_1_data_2A92C[21]; /* the courses' machine lights */
extern LightDef lbl_1_data_1E5C0; /* the menus' scene light; several screens turn a copy of it by 45 degrees */

#endif
