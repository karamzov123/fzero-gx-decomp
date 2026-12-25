#ifndef REL_MAIN_REL_LIGHT_API_H
#define REL_MAIN_REL_LIGHT_API_H

#include "game/vec3.h"
#include "dolphin/gx/GXLightObj.h"
#include "game/light.h"
#include "types.h"

/* rel/main_rel/light.c */
u32 light_calc_buf_size(u16 maxLights, u16 maxSpecs, u16 maxSets);
void light_init_buf(u8 *buf);
void LightMain(void *context);
u32 light_set_mask(s32 mask);
u16 light_get_cur_set(void);
void light_apply_set(u16 index);

extern LightPair light_scene_pair_course_05_21;
extern LightPair light_scene_pair_00_null;
extern LightPair light_scene_pair_01_mute_city;
extern LightPair light_scene_pair_02_port_town;
extern LightPair light_scene_pair_03_port_town;
extern LightPair light_scene_pair_04_big_blue;
extern LightPair light_scene_pair_05_big_blue;
extern LightPair light_scene_pair_06_lightning;
extern LightPair light_scene_pair_07_lightning;
extern LightPair light_scene_pair_08_sand_ocean;
extern LightPair light_scene_pair_09_sand_ocean;
extern LightPair light_scene_pair_10_green_plant;
extern LightPair light_scene_pair_11_fire_field;
extern LightPair light_scene_pair_12_fire_field;
extern LightPair light_scene_pair_13_casino_palace;
extern LightPair light_scene_pair_14_outer_space;
extern LightPair light_scene_pair_15_aeropolis;
extern LightPair light_scene_pair_16_cosmo_terminal;
extern LightPair light_scene_pair_17_mute_city;
extern LightPair light_scene_pair_18_mute_city;
extern LightPair light_scene_pair_19_phantom_road;
extern LightPair light_scene_pair_20_mute_city;
extern LightPair light_car_pair_00_null;
extern LightPair light_car_pair_01_mute_city;
extern LightPair light_car_pair_02_port_town;
extern LightPair light_car_pair_03_port_town;
extern LightPair light_car_pair_04_big_blue;
extern LightPair light_car_pair_05_big_blue;
extern LightPair light_car_pair_06_lightning;
extern LightPair light_car_pair_07_lightning;
extern LightPair light_car_pair_08_sand_ocean;
extern LightPair light_car_pair_09_sand_ocean;
extern LightPair light_car_pair_10_green_plant;
extern LightPair light_car_pair_11_fire_field;
extern LightPair light_car_pair_12_fire_field;
extern LightPair light_car_pair_13_casino_palace;
extern LightPair light_car_pair_14_outer_space;
extern LightPair light_car_pair_15_aeropolis;
extern LightPair light_car_pair_16_cosmo_terminal;
extern LightPair light_car_pair_17_mute_city;
extern LightPair light_car_pair_18_mute_city;
extern LightPair light_car_pair_19_phantom_road;
extern LightPair light_car_pair_20_mute_city;

void light_load_obj(GXLightObj *obj, u32 mask);

void light_load_spec(Vec3 *spec);

#endif
