#ifndef GAME_SEL_MACHINE_CONFIG_H
#define GAME_SEL_MACHINE_CONFIG_H

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "game/rob.h"
#include "game/player_wait.h"
#include "game/main_rel/car_types.h"

struct RenderView;

/* what the machine selection screens pass to their rob and car views */
typedef struct SelMachineConfig {
    s16 player;
    u8 pad_2[0x2];
    Rob *robs;
    Rob (*partner_robs)[2];
    Car *cars;
    MachineParts *custom_cars;
    s16 lod;
    s16 first_color;
    u32 rob_lod_mask;
    PlayerWait *player_states;
    struct RenderView *car_views;
    struct RenderView *rob_views;
    u32 rob_level;
    u32 disp_level;
    u32 rob_color_mask;
    u32 use_rob_arc;
    Vec3 cam_pos;
    Vec3 cam_intr;
    u32 unavailable[4];
    u32 unread_one_word;
    s16 link_index;
    u8 pad_66[0x2];
} SelMachineConfig;

CHECK_OFFSET(SelMachineConfig, cam_pos, 0x38);
CHECK_SIZE(SelMachineConfig, 0x68);

#endif
