#ifndef GAME_CUSTOMIZE_CUSTOMIZE_TYPES_H
#define GAME_CUSTOMIZE_CUSTOMIZE_TYPES_H

#include "types.h"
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

/* one item shop entry of any kind (10 bytes), filled by game_progress_get_item */
typedef struct {
    s16 id;
    s16 kind;
    s16 cost;
    s16 content_id;
    s16 ghost_course_id;
} CustomizeShopItem;

#endif
