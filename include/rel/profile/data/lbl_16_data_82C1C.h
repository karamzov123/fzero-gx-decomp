#ifndef DATA_LBL_16_DATA_82C1C_H
#define DATA_LBL_16_DATA_82C1C_H

#include "types.h"

typedef void (*ProfileModeCallback)(void);

typedef struct {
    char name[32];
    ProfileModeCallback enter;
    ProfileModeCallback update;
    ProfileModeCallback leave;
} ProfileMode;

typedef struct {
    ProfileMode modes[6];
    char vehiclePath[12];
    char parentPath[4];
    char machineTaskName[8];
} ProfileModeTable;

extern ProfileModeTable lbl_16_data_82C1C;

#endif
