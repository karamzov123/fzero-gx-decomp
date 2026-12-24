#ifndef GAME_MAIN_REL_FORCE_EFFECT_H
#define GAME_MAIN_REL_FORCE_EFFECT_H

#include "types.h"
#include "dol/lg.h"

/* ForceEffectWheel.flags: which effects are playing */
enum {
    FORCE_PLAYING_SPRING = 0x1,
    FORCE_PLAYING_CORNERING = 0x2,
    FORCE_PLAYING_LANDING = 0x4,
    FORCE_PLAYING_BOOST = 0x8,
    FORCE_PLAYING_ENGINE = 0x10,
    FORCE_PLAYING_HIT = 0x20,
    FORCE_PLAYING_DIRT = 0x40,
    FORCE_PLAYING_CRASH = 0x80,
    FORCE_PLAYING_EXPLOSION = 0x100
};

/* ForceEffectCarState.flags: what happened to the car in this frame */
enum {
    FORCE_CAR_FULL_ENGINE = 0x1, /* the engine effect does not fade with the speed */
    FORCE_CAR_EXPLODED = 0x2,
    FORCE_CAR_LANDED = 0x4,
    FORCE_CAR_BOOSTED = 0x8,
    FORCE_CAR_HIT = 0x10,
    FORCE_CAR_ON_DIRT = 0x20,
    FORCE_CAR_CRASHED = 0x40,
    FORCE_CAR_WRECKED = 0x80 /* the driving effects stop */
};

/* What the car that drives the wheel is doing; game.c fills one in every frame. */
typedef struct ForceEffectCarState {
    f32 mass; /* 0: no car */
    f32 lateral_force;
    f32 angular_momentum_y;
    f32 speed;
    f32 engine_speed;
    f32 local_momentum_y;
    u8 flags;             /* FORCE_CAR_ */
    u8 engine_wave_index;
} ForceEffectCarState;

/* One steering wheel with force feedback. The effects are ids of the LG library, LG_INVALID_EFFECT until first used. */
typedef struct ForceEffectWheel {
    u32 flags; /* one bit per playing effect */
    LGHandle device;
    u32 spring_effect;
    u32 cornering_effect;
    u32 landing_effect;
    u32 boost_effect;
    u32 engine_effect;
    u32 hit_effect;
    u32 dirt_effect;
    u32 test_effect;
    u32 crash_effect;
    u32 explosion_effect;
    u8 dirt_level;
    ForceEffectCarState car;
} ForceEffectWheel;

#endif
