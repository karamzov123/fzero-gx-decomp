#ifndef SOFDEC_SFD_HEADER_INF_H
#define SOFDEC_SFD_HEADER_INF_H

#include "types.h"

struct SfdTransportInterface;

/* SFD_GetHdrInf: what the start of a file says. The transports are the ones that can play the streams. */
typedef struct SfdHeaderInf {
    s8 is_sofdec;
    s8 is_valid;
    u8 unused_after_is_valid[2];
    const struct SfdTransportInterface *system;
    const struct SfdTransportInterface *video;
    const struct SfdTransportInterface *audio;
    int pack_size;
    int width;
    int height;
    int byte_rate;
    int frame_rate;
    int vbv_size;
    s8 channel_count;
    u8 unused_after_channel_count[3];
    int sample_rate;
    u8 unused_tail[0x10];
} SfdHeaderInf;

#endif
