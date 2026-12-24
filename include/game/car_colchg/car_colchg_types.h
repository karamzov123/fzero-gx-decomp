#ifndef GAME_CAR_COLCHG_CAR_COLCHG_TYPES_H
#define GAME_CAR_COLCHG_CAR_COLCHG_TYPES_H

#include "types.h"

/* the current selection */
typedef struct ColchgSelect {
    s16 car;
    s16 material_id;
    s16 material_index;
    s16 channel;
    u8 pad_8[0x4];
    s16 lod;
} ColchgSelect;

typedef struct ColchgSubmode {
    char name[0x20];
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} ColchgSubmode;

#endif
