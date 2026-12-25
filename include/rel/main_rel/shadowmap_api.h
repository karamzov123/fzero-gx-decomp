#ifndef REL_MAIN_REL_SHADOWMAP_API_H
#define REL_MAIN_REL_SHADOWMAP_API_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "game/main_rel/car_types.h"
#include "game/main_rel/shadow_map.h"

/* rel/main_rel/shadowmap.c */
void shadowmap_init(ShadowMap *maps, int count);
void shadowmap_free(ShadowMap *maps, u32 count);
void shadowmap_set_target(ShadowMap *map, CarBody *target, Car *model);
void shadowmap_queue_quad(ShadowMap *src, GXColor *color);

void shadowmap_render(ShadowMap *map);
void shadowmap_update(ShadowMap *entry);

#endif
