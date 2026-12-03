#ifndef REL_PROFILE_STARTUP_STORAGE_H
#define REL_PROFILE_STARTUP_STORAGE_H

#include "types.h"

typedef struct {
    u8 *lightBuffer;
    char *biographyText[41];
} ProfileStartupStorage;

extern ProfileStartupStorage lbl_16_bss_0;

#endif
