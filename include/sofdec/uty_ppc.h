#ifndef SOFDEC_UTY_PPC_H
#define SOFDEC_UTY_PPC_H

#include "types.h"

typedef struct MwsHeaderInf {
    int is_playable;
    int file_type;
    int width;
    int height;
    int field_10;
    int field_14;
    int field_18;
    int field_1C;
} MwsHeaderInf;

/* Platform boundary: save/restore slots 2 through 7 of the GQR image. */
void fn_12_33664(const u32 saved[8]);
void fn_12_33698(u32 saved[8]);
void UTY_GetHeaderInfo(const void *data, u32 size, MwsHeaderInf *inf);

#endif
