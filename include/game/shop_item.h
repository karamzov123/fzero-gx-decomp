#ifndef GAME_SHOP_ITEM_H
#define GAME_SHOP_ITEM_H

#include "types.h"

/* one item of the shop (10 bytes), read by game_progress_get_item */
typedef struct ShopItem {
    s16 id;
    s16 kind;             /* row of the kind names: story, course, ... */
    s16 cost;
    s16 content_id;       /* the chapter, course, machine or tune it unlocks */
    s16 ghost_course_id;
} ShopItem;

void game_progress_get_item(s16 index, ShopItem *item);

#endif
