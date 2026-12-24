#ifndef REL_MAIN_REL_EFFECT_CAR_API_H
#define REL_MAIN_REL_EFFECT_CAR_API_H

#include "types.h"
#include "game/effect.h"
#include "game/vec3.h"

/* rel/main_rel/effect_car.c */
void effect_car_init(EffectObject *effect);
void effect_car_exit(EffectObject *effect);
void effect_car_update(EffectObject *effect);
void effect_car_spawn_mine_hit(s32 id, Vec3 *pos, Vec3 *up, f32 scale);
void effect_car_colip_init(EffectObject *effect);
void effect_car_colip_update(EffectObject *effect);

#endif
