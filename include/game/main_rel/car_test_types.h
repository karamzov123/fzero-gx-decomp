#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H

#include "types.h"
#include "game/main_rel/car_types.h"

/* one light of the test scene (0xC bytes) */
typedef struct CarTestLight {
    u8 *color;
    f32 distance;
    s16 rot_y;
    s16 rot_z;
} CarTestLight;

/* the state of the test scene (0x2C bytes) */
typedef struct CarTest {
    Car *cars;
    s8 sel;
    s8 channel;
    s8 mode;
    s8 car;
    s8 model;
    u8 pad_9[3];
    u32 *disp_masks;
    char **mode_names;
    char **mode_help;
    u8 *bg_color;
    CarTestLight *lights;
    u32 flags;
    s8 lod;
    s8 tex_index[5];
} CarTest;

#endif
