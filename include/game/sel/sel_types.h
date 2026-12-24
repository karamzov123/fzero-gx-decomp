#ifndef GAME_SEL_SEL_TYPES_H
#define GAME_SEL_SEL_TYPES_H

#include "types.h"

typedef struct SelScene {
    char name[32];
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} SelScene;

#endif
