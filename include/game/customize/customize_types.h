#ifndef GAME_CUSTOMIZE_CUSTOMIZE_TYPES_H
#define GAME_CUSTOMIZE_CUSTOMIZE_TYPES_H

#include "types.h"
#include "game/shop_item.h"
#include "game/machine_record.h"

typedef struct {
    s16 count;
    s16 items[26];
} CustomizeChoices;

/* the part selection panel */
typedef struct {
    MachinePart parts[3];
    s16 category;
    s16 variants[3];
    CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    s16 sel[3];
    s16 channel;
    s16 car;
} CustomizePanel;

#endif
