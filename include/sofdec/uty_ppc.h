#ifndef SOFDEC_UTY_PPC_H
#define SOFDEC_UTY_PPC_H

#include "types.h"

typedef struct MwsHeaderInf {
    int is_playable;
    int file_type;
    int width;
    int height;
    int frame_rate;
    int sample_rate;
    int channel_count;
    int max_frame_number;
} MwsHeaderInf;

/* Platform boundary: save/restore slots 2 through 7 of the GQR image. */
void UTY_RestoreGqr(const u32 saved[8]);
void UTY_SaveGqr(u32 saved[8]);
void UTY_GetMaxFrmNum(const void *data, u32 size, MwsHeaderInf *inf);

#endif
