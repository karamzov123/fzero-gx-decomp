#ifndef REL_CUSTOMIZE_CUSTOMIZE_STATE_H
#define REL_CUSTOMIZE_CUSTOMIZE_STATE_H

#include "types.h"
#include "game/main_rel/parts.h"
#include "game/emb_projection.h"
#include "game/part_info.h"

/* CustomizeState.flags */
#define CUSTOMIZE_KEEPS_SHOP 0x1000000  /* KEEPS: the data of the scene is freed when the next one begins */
#define CUSTOMIZE_RELOAD_GARAGE 0x2000000
#define CUSTOMIZE_KEEPS_GARAGE 0x4000000
#define CUSTOMIZE_KEEPS_PASTE 0x8000000
#define CUSTOMIZE_KEEPS_FZCAR_SEL 0x10000000
#define CUSTOMIZE_KEEPS_COLCH_MENU 0x20000000
#define CUSTOMIZE_KEEPS_PARTS_CUST 0x40000000
#define CUSTOMIZE_STARTS 0x80000000  /* the scene was entered from another mode */

/* CustomizeState.status, set by customize_start_anim() */
#define CUSTOMIZE_ANIM_TAKES_INPUT 0x1
#define CUSTOMIZE_ANIM_ROWS 0x800000
#define CUSTOMIZE_ANIM_PARTS_OPEN 0x1000000
#define CUSTOMIZE_ANIM_PARTS_ROW 0x2000000
#define CUSTOMIZE_ANIM_PARTS_COLUMN 0x4000000
#define CUSTOMIZE_ANIM_SHOP_ROW 0x8000000
#define CUSTOMIZE_ANIM_MENU_CLOSE 0x10000000
#define CUSTOMIZE_ANIM_MENU_OPEN 0x20000000
#define CUSTOMIZE_ANIM_TURN_GARAGE 0x40000000
#define CUSTOMIZE_ANIM_ACTIVE 0x80000000

/* The customize scene's shared state, defined in customize.c. */
typedef struct CustomizeState {
    u32 flags;
    s16 top_menu_item;
    s16 controller;
    s16 garage_slot;
    s16 language; /* LANGUAGE_x */
    s16 menu_level;
    s16 choice[11]; /* indexed by menu_level */
    u32 status;     /* CUSTOMIZE_ANIM_x */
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
