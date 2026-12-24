#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "game/vec3.h"

/* An effect (0xE8 bytes). Spawners clear one on the stack, fill it and pass it to effect_spawn, effect_spawn_for_car or effect_spawn_for_car_pool2,
 * which copy it into one of effect.c's two arrays; the handlers of its type then update and draw it. Members without a
 * name are used differently by different handlers. */
typedef struct EffectObject {
    s8 state;         /* 0x00 */
    u8 pad_1;
    s16 index;
    s16 serial;
    u8 pad_6[2];
    u32 flags;        /* 0x08 */
    s16 type;         /* 0x0C */
    s16 cleared_halfword;
    s32 timer;        /* 0x10 */
    s32 per_type_int;
    s16 car_index;           /* 0x18: number of the car it belongs to */
    u16 view_count_mask;    /* 0x1A: bit n-1 = drawn when n views are on screen */
    Vec3 color;       /* 0x1C */
    f32 scale;        /* 0x28 */
    f32 scale_target; /* 0x2C */
    f32 roll_factor;
    void *model;      /* 0x34 */
    void *user_data;
    Vec3 pos;         /* 0x3C */
    Vec3 vel;         /* 0x48 */
    S16Vec3 rot;      /* 0x54 */
    S16Vec3 rot_vel;  /* 0x5A */
    Vec3 prev_pos;    /* 0x60 */
    u8 pad_6C[4];
    Vec3 dir;         /* 0x70 */
    u8 pad_7C[0xC];
    union {           /* 0x88 */
        struct {
            f32 drag;
            f32 drag_target;
        };
        Vec3 end;     /* of a beam that starts at pos */
    };
    Vec3 per_type_vec_a;      /* 0x94 */
    Vec3 per_type_vec_b;      /* 0xA0 */
    s16 per_type_short_a;
    s16 per_type_short_b;
    s16 per_type_short_c;
    u16 per_type_state;
    f32 intensity;
    f32 mtx[3][4];    /* 0xB8 */
} EffectObject;

s16 effect_spawn(const EffectObject *source);

/* An entry of the init, update and exit tables: one function per effect id. */
typedef void (*EffectHandler)(EffectObject *);

/* A queued draw of one effect. */
typedef struct EffectNode {
    OrdTblNode node;
    EffectObject *effect;
} EffectNode;

#endif
