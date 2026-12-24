#ifndef REL_CUSTOMIZE_CUSTOMIZE_STATE_H
#define REL_CUSTOMIZE_CUSTOMIZE_STATE_H

#include "types.h"
#include "game/main_rel/parts.h"
#include "game/emb_projection.h"
#include "game/part_info.h"

/* The customize scene's shared state, defined in customize.c. */
typedef struct CustomizeState {
    u32 flags;
    s16 top_menu_item;
    s16 controller;
    s16 garage_slot;
    s16 language; /* 5 is Japanese, 0 English */
    s16 menu_level;
    s16 choice[11]; /* indexed by menu_level */
    u32 status;     /* 0x80000000 while a transition runs, the lower bits say which */
    s16 anim_step;
    s16 anim_pos; /* of the transition, out of duration; negative for one that moves back */
    s16 anim_end;
    u8 pad_2E[2];
} CustomizeState;

extern CustomizeState customize_state;
extern Car *customize_car_models;
extern Car customize_garage_car_models[4];
extern EmbProjection customize_garage_projections[4];
extern PartInfo customize_part_infos[75];
extern PartInfo customize_shop_parts[75];

#endif
