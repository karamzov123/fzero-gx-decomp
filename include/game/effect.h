#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "game/vec3.h"

/* An effect as effect.c's handlers see it (0xE8 bytes). Members without a name are used differently by different
 * handlers. */
typedef struct EffectObject {
    s8 state;         /* 0x00 */
    u8 pad_1;
    s16 index;
    s16 serial;
    u8 pad_6[2];
    u32 flags;        /* 0x08 */
    s16 type;         /* 0x0C */
    s16 unk_E;
    s32 timer;        /* 0x10 */
    s32 unk_14;
    s16 id;           /* 0x18: the machine it belongs to */
    u16 unk_1A;
    f32 r;            /* 0x1C */
    f32 g;
    f32 b;
    f32 scale;        /* 0x28 */
    f32 scale_target; /* 0x2C */
    f32 unk_30;
    void *model;      /* 0x34 */
    void *unk_38;
    Vec3 pos;         /* 0x3C */
    Vec3 vel;         /* 0x48 */
    S16Vec3 rot;      /* 0x54 */
    S16Vec3 rot_vel;  /* 0x5A */
    Vec3 unk_60;      /* 0x60 */
    u8 pad_6C[4];
    Vec3 unk_70;      /* 0x70 */
    u8 pad_7C[0xC];
    f32 drag;         /* 0x88 */
    f32 drag_target;  /* 0x8C */
    u8 pad_90[4];
    Vec3 unk_94;      /* 0x94 */
    Vec3 unk_A0;      /* 0xA0 */
    s16 unk_AC;
    s16 unk_AE;
    s16 unk_B0;
    u16 unk_B2;
    f32 unk_B4;
    u8 unk_B8[0x30];
} EffectObject;

#endif
