#ifndef REL_MAIN_REL_EFFECT_API_H
#define REL_MAIN_REL_EFFECT_API_H

#include "game/effect.h"
#include "types.h"

u16 effect_rand15(void);
void effect_init(void);
void Effect(void *context);
void effect_exit(void);
void EffectDisp(void *context);
void EffectDispBefore(void *context);
void EffectDispAfter(void *context);
s16 effect_spawn_for_car(const EffectObject *source);
void effect_free_type(s32 type);
void effect_reset(void);
void effect_car_draw(EffectObject *effect);
void effect_car_spawn_car_hit(s8 car_a, s8 car_b);
s16 effect_car_spawn_hboard_plane(EffectObject *car_arg, Vec3 *offset_arg, u8 mode, f32 unused);
void effect_car_spawn_story_explosion(EffectObject *car, Vec3 *ground_normal);
void effect_car_spawn_break_ptcl(EffectObject *car, void *dir, s32 count, u8 use_pool2);
void effect_car_spawn_ufo_effects(EffectObject *car, Vec3 *ground_normal, u16 restart_timer);
s16 effect_spawn_for_car_pool2(EffectObject *source);

#endif
