#ifndef GAME_MAIN_REL_CAR_FMI_H
#define GAME_MAIN_REL_CAR_FMI_H

#include "types.h"
#include "game/vec3.h"
#include "layout_check.h"

/* a 0x14-byte record of a machine; the first 12 bytes are copied out as a vector */
typedef struct CarJoint {
    Vec3 pos;
    u8 pad_C[0x8];
} CarJoint;

/* one exhaust flame of a machine or of a booster part */
typedef struct CarBurner {
    s8 type;
    u8 pad_1[3];
    Vec3 pos;
    Vec3 dir;
    f32 strength;
    Vec3 color;
    Vec3 boost_color;
} CarBurner;

/* The contents of a machine's or a machine part's .fmi file (0x320 bytes). */
typedef struct CarFmi {
    u8 pad_0[2];
    s8 part_count;
    s8 burner_count;
    u8 pad_4[0x3C];
    CarBurner burners[8];
    u8 pad_200[8];
    CarJoint joints[14];
} CarFmi;

CHECK_SIZE(CarFmi, 0x320);

#endif
