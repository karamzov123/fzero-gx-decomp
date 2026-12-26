#ifndef REL_MAIN_REL_ACCESSORY_API_H
#define REL_MAIN_REL_ACCESSORY_API_H

#include "types.h"

/* rel/main_rel/accessory.c */
void ax_get_random_parts_and_car(
    u8 *body0, u8 *body1, u8 *body2, u8 *cockpit0, u8 *cockpit1, u8 *cockpit2, u8 *booster0, u8 *booster1, u8 *booster2, u8 *car);
u8 ax_get_course_index(u8 value);
u8 ax_get_car_number(u8 value);

#endif
