#ifndef REL_MAIN_REL_ENEMY_CTRL_D_API_H
#define REL_MAIN_REL_ENEMY_CTRL_D_API_H

#include "types.h"
#include "game/main_rel/car_types.h"

/* rel/main_rel/enemy_ctrl_d.c */
void enemy_ctrl_update_scripted_mode(CarBody *body);
void enemy_ctrl_update_formation(CarBody *machine);

#endif
