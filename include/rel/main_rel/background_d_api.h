#ifndef REL_MAIN_REL_BACKGROUND_D_API_H
#define REL_MAIN_REL_BACKGROUND_D_API_H

#include "types.h"
#include "game/main_rel/sprites.h"

/* rel/main_rel/background_d.c */
void bg_draw_sprite_list(s32 count, BgSprite *list);
void bg_draw_sprite(BgSprite *sprite);

#endif
