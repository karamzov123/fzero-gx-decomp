#ifndef SOFDEC_SFD_FRAME_H
#define SOFDEC_SFD_FRAME_H

#include "types.h"

/* The decoded frames as the CRI SFD library hands them to the player (MWPLY). */

/* Picture user data of one decoded picture. */
typedef struct MwsPictureUserData {
    u8 *data;
    int size;
} MwsPictureUserData;

/* A frame for output: what SFD_GetFrm returns and SFD_RelFrm takes back. */
typedef struct SfdVideoFrameInfo {
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int picture_type;
    int display_time_value;
    int display_time_scale;
    int output_format;
    void *frame_buffer;
    int decoded_dct_count;
    int skipped_dct_count;
    int picture_order;
    int field_30;
    int field_34;
    MwsPictureUserData *picture_user;
    int structure;
    int field_40;
    int field_44;
    int field_48;
    int field_4C;
    int field_50;
    int field_54;
} SfdVideoFrameInfo;

/* One picture time stamp of a ring buffer. */
typedef struct SfdPtsEntry {
    int pts;
    u8 *data;
    int size;
} SfdPtsEntry;

#endif
