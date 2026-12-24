#ifndef GAME_MAIN_REL_SPRITE_OBJECT_H
#define GAME_MAIN_REL_SPRITE_OBJECT_H

#include "types.h"
#include "font.h"

/* sprite object, .bss 4C688[64] */
typedef struct Sprite {
    s32 active;
    u8 cleared_byte;
    s16 state;
    FontDrawPacket packet;
    u32 car_index;
    u32 cleared_word_a;
    u32 cleared_word_b;
    f32 cleared_float_a;
    f32 cleared_float_b;
    f32 cleared_float_c;
    void (*update)(struct Sprite *);
    void (*draw)(struct Sprite *);
} Sprite;

#endif
