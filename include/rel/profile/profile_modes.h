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
    ProfileModeCallback enter;
    ProfileModeCallback update;
    ProfileModeCallback leave;
} ProfileMode;

extern ProfileMode lbl_16_data_82C1C[6];
extern char lbl_16_data_82D24[12];
extern char lbl_16_data_82D30[4];
extern char lbl_16_data_82D34[8];
extern s32 lbl_16_data_82B00;
extern s32 lbl_16_data_82B04;
extern s32 lbl_16_data_82B08[2];
extern u32 lbl_16_data_82B54[41];

#endif
