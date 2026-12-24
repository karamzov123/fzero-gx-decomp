#ifndef REL_CUSTOMIZE_CUSTOMIZE_STATE_H
#define REL_CUSTOMIZE_CUSTOMIZE_STATE_H

#include "types.h"
#include "game/main_rel/parts.h"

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

/* an entry record */
typedef struct CustomizeEntry {
    u8 pad_0[0x324];
    s32 archive_id;
    u8 pad_328[0x68];
    u32 flags;
    u8 pad_394[0xC];
    CarPart *parts;
    void *emblem_models;
    u8 pad_3A8[0x12];
    s16 lod;
    u8 pad_3BC[0x84];
} CustomizeEntry;

/* a machine model being shown */
typedef struct CustomizeModel {
    CustomizeEntry *entry;
    u8 part_count;
    u8 pad_5[7];
    u32 flags;
    u8 pad_10[0x10420 - 0x10];
    u32 should_skip;
    int (*can_draw)(void *);
    void (*render)(void *, void *, f32);
    void (*draw)(void *, void *);
    u8 pad_10430[0x10];
} CustomizeModel;

/* a part record of the shop, filled by parts_get_info */
typedef struct CustomizeItem {
    s16 id;
    s16 kind;
    f32 weight;
    s16 grade;
    s16 cost;
    u8 pad_C[4];
} CustomizeItem;

extern CustomizeState customize_state;
extern CustomizeEntry *customize_car_models;
extern CustomizeEntry customize_garage_car_models[4];
extern CustomizeModel customize_garage_projections[4];
extern CustomizeItem customize_part_infos[75];
extern CustomizeItem customize_shop_parts[75];

#endif
