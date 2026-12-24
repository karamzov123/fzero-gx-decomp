#ifndef REL_PROFILE_PROFILE_MODES_H
#define REL_PROFILE_PROFILE_MODES_H

#include "types.h"
#include "version.h"

/* game mode numbers of the profile screens; the PAL release has one more mode ahead of them */
#define PROFILE_MODE_TOP VERSION_SELECT(0xBE, 0xBF, 0xBE)
#define PROFILE_MODE_MENU (PROFILE_MODE_TOP + 1)
#define PROFILE_MODE_DRIVER (PROFILE_MODE_TOP + 2)
#define PROFILE_MODE_MACHINE (PROFILE_MODE_TOP + 3)

typedef void (*ProfileModeCallback)(void);

typedef struct {
    char name[32];
    ProfileModeCallback init;
    ProfileModeCallback update;
    ProfileModeCallback exit;
} ProfileSubmode;

extern ProfileSubmode profile_submodes[6];
extern char profile_str_vehicle_dir[12];
extern char profile_str_parent_dir[4];
extern char profile_str_rob_exec[8];
extern s32 profile_disp_event_id;
extern s32 profile_driver_rob_event;
extern s32 profile_partner_rob_events[2];
extern u32 profile_car_bitmap_ids[41];

#endif
