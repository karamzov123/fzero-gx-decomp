#ifndef GAME_MAIN_REL_BURNER_TYPES_H
#define GAME_MAIN_REL_BURNER_TYPES_H

#include "game/main_rel/car_types.h"
#include "types.h"
#include "game/vec3.h"

typedef struct BurnerObj {
    struct BurnerObj *prev;
    struct BurnerObj *next;
    s32 type;
    Vec3 pos;           /* 0x0C: local position */
    Vec3 dir;           /* 0x18: local direction */
    f32 size;
    Vec3 color;         /* 0x28: normal colour */
    Vec3 boostColor;    /* 0x34: boost colour */
    u32 state;          /* 0x40: 0 normal, 1 boost, 2 burst */
    s32 frame;
    CarBody *owner;        /* 0x48 */
    Vec3 worldDir;
    Vec3 worldPos;
    Vec3 vel;
    s16 angle;
    f32 strength;          /* 0x74 */
    Vec3 trail[4][21];
    Vec3 curColor;      /* 0x468 */
    f32 mtx[3][4];      /* 0x474 */
    f32 brightness;
    s32 burstTimer;     /* 0x4A8 */
} BurnerObj;

typedef struct {
    BurnerObj *prev;
    BurnerObj *next;
    s8 used[120];
    BurnerObj objs[120];
} BurnerPool;

typedef struct BurnerType {
    void (*init)(BurnerObj *obj);
    void (*remove)(BurnerObj *obj, struct BurnerType *type);
    void (*update)(BurnerObj *obj, struct BurnerType *type);
    void (*queue)(BurnerObj *obj, struct BurnerType *type);
    void (*f10)(void);
} BurnerType;

#endif
