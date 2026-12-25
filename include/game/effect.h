#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "dol/av_model.h"
#include "game/scene_work.h"
#include "game/vec3.h"

/* EffectObject::type, named by effect_type_names. */
enum {
    ET_COLI_PARTICLE,
    ET_CAR_EFFECT,
    ET_DRIFT_PTCL,
    ET_CARSTAB_SRIP01,
    ET_CAR_COLIP,
    ET_CAR_THUNDER01,
    ET_ROCKET_START_E3SCN,
    ET_RSTART_E3SCN_PTCL,
    ET_RSTART_E3SCN_PTCLFRAG,
    ET_RSTART_E3SCN_RING,
    ET_CAR_FRONT_THUNDER,
    ET_CAR_FRONT_THUNDER_OUT,
    ET_CAR_BELT,
    ET_CAR_SMOKE,
    ET_CAR_REPAIR,
    ET_CAR_SPARK,
    ET_CAR_THUNDER02,
    ET_CAR_THUNDER03,
    ET_CAR_EMERGENCY,
    ET_BG_THUNDER01,
    ET_CAR_LEAF,
    ET_CAR_HITMARK,
    ET_CAR_HITMARK2,
    ET_CAR_TURBO_END,
    ET_CAR_JUMP_PTCL,
    ET_HBOARD_PLANE,
    ET_CAR_WATER,
    ET_CAR_WATER_SMOKE,
    ET_CAR_SPIN_ATK,
    ET_CAR_BREAK_SMOKE,
    ET_CAR_BREAK_START_PTCL,
    ET_CAR_BREAK_PTCL,
    ET_CAR_BREAK_BALL,
    ET_CAR_BREAK_BALL_BOMB,
    ET_CAR_BOMB_FIRE,
    ET_CAR_BOMB_MISSILE,
    ET_CAR_BOMB_MISSILE_SMOKE,
    ET_CAR_UFO,
    ET_CAR_BOMB_CTRL,
    ET_CAR_DIRT,
    ET_DMY001,
    ET_DMY002,
    ET_DMY003,
    ET_DMY004,
    ET_TMP001,
    ET_TMP002,
    ET_TMP003,
    ET_TMP004,
    ET_TMP005,
    ET_TMP006,
    ET_TMP007,
    ET_TMP008,
    ET_TMP009,
    ET_TMP010,
    ET_TMP011,
    ET_TMP012,
    ET_TMP013,
    ET_TMP014,
    ET_TMP015,
    ET_TMP016,
    ET_TMP017,
    ET_TMP018,
    ET_TMP019,
    ET_TMP020,
    ET_TMP021,
    ET_TMP022,
    ET_TMP023,
    ET_TMP024,
};

/* EffectObject.state */
#define EFFECT_FREE 0
#define EFFECT_NEW 1
#define EFFECT_ACTIVE 2
#define EFFECT_REMOVE 3  /* the next update removes it */

/* EffectObject.view_count_mask */
#define DRAWN_IN_ONE_VIEW 0x1
#define DRAWN_IN_TWO_VIEWS 0x2
#define DRAWN_IN_ANY_VIEWS 0xFFFF

/* EffectObject.flags */
#define EFFECT_NOT_DRAWN 0x80000000
#define EFFECT_HAS_PREV_POS 0x70000000  /* any of the three: after a camera cut prev_pos is set to pos */
#define EFFECT_IS_SPARK 0x40000000  /* one of them */
#define EFFECT_ENDS_ON_CUT 0x8000000  /* nothing sets it */
#define EFFECT_CAR_ENTERED_PIT 0x40000  /* the car was outside a pit area; of a repair effect: still in it */
#define EFFECT_THUNDER_ONE_GLOW 0x10000  /* flickers at one end only */
#define EFFECT_THUNDER_STRONG 0x8000  /* nothing reads it */
#define EFFECT_HALF_SIZE 0x4000
#define EFFECT_CAR_CAN_SPIN 0x2000  /* the spin attack effect can start; of that effect: the attack goes on */
#define EFFECT_NO_GROUND 0x1000  /* sparks fall through; nothing sets it */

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
    AvModel *model;      /* 0x34 */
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

/* an ordering table entry that draws one effect object */
typedef struct EffectDrawNode {
    OrdTblNode node;
    EffectObject *owner;
} EffectDrawNode;

s16 effect_spawn(const EffectObject *source);

/* An entry of the init, update and exit tables: one function per effect id. */
typedef void (*EffectHandler)(EffectObject *);

/* A queued draw of one effect. */
typedef struct EffectNode {
    OrdTblNode node;
    EffectObject *effect;
} EffectNode;

/* A random number from 0 to 1 (effect.c). */
#define EFFECT_RAND01() (effect_rand15() / 32767.0f)

#endif
