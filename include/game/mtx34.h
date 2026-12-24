#ifndef GAME_MTX34_H
#define GAME_MTX34_H

#include "types.h"

/* The SDK's matrix: three rows, the translation is the last column. */
typedef f32 Mtx[3][4];
typedef f32 (*MtxPtr)[4];

/* The same as something that can be copied by assignment. */
typedef struct Mtx34 {
    Mtx m;
} Mtx34;

#endif
