#ifndef REL_MAIN_REL_BURNER_API_H
#define REL_MAIN_REL_BURNER_API_H

#include "types.h"
#include "game/main_rel/car_types.h"

/* rel/main_rel/burner.c */
void burner_init(void);
void Burner(void *context);
void burner_exit(void);
void BurnerDisp(void *context);
void burner_create_car_burners(CarBody *car, CarFmi *fmi);
void burner_free_car_burners(CarBody *owner);
void burner_reset_all(void);
void burner_reset_car(CarBody *owner);
void burner_set_new_burner_brightness(f32 value);

#endif
