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
    int error_count;
    int recovered_count;
    int concat_count;
    int movie_time_value;
    int total_time_value;
    MwsPictureUserData *picture_user;
    int structure;
    int chroma_format;
    int progressive_frame;
    int copied_word_48;
    int copied_word_4C;
    int chroma_position_h;
    int chroma_position_v;
} SfdVideoFrameInfo;

/* One picture time stamp of a ring buffer. */
typedef struct SfdPtsEntry {
    int pts;
    u8 *data;
    int size;
} SfdPtsEntry;

#endif
