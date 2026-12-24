#ifndef GAME_MAIN_REL_CUSTOM_MEMCARD_TYPES_H
#define GAME_MAIN_REL_CUSTOM_MEMCARD_TYPES_H

#include "types.h"

typedef struct {
    void *buffer;
    u8 pad_4[0x40];
} CustomMemcardAsync;

#endif
