#ifndef GAME_CHARACTER_PART_H
#define GAME_CHARACTER_PART_H

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"

/* One model of a character, on foot (rob.c) or in the machine (driver.c). */
typedef struct CharacterPart {
    /* 0x00 */ u16 unused_halfword;
    /* 0x02 */ u16 joint;           /* the joint a rigid model hangs from */
    /* 0x04 */ char *model_name;
    /* 0x08 */ const u8 *joints;    /* the joints its skin follows, one per matrix; NULL when it is rigid */
    /* 0x0C */ f32 rot_x;           /* degrees */
    /* 0x10 */ f32 rot_y;
    /* 0x14 */ f32 rot_z;
    /* 0x18 */ Vec3 pos;
} CharacterPart;
CHECK_SIZE(CharacterPart, 0x24);

#endif  // GAME_CHARACTER_PART_H
