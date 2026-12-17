#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

/* A light definition, as light.c keeps them in .data and fn_1_F7870 loads them. Hand-owned. */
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

extern LightDef lbl_1_data_1E5C0; /* the menus' scene light; several screens turn a copy of it by 45 degrees */

#endif
