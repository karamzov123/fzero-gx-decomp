#ifndef SOFDEC_SFD_MPV_H
#define SOFDEC_SFD_MPV_H

#include "sofdec/sfd_handle.h"

/* The frame pool of the video transport (sfd_mpv.c, sfd_mpvf.c): the context of transport 2. Only the
 * fields that sfd_mpvf.c uses are named. */

typedef struct SfdMpvFrame {
    int state; /* 0 free, 1 decoding, 2 ready, 3 drawn, 4 referenced and ready */
    int field_04;
    int time_value;
    int time_scale;
    u8 unknown_10[0x68];
} SfdMpvFrame;

typedef struct SfdMpvFrameWork {
    u8 unknown_00[0x7C];
    int decoder_terminated;
    int gop_state;
    u8 unknown_84[0xB0];
    int frame_count;
    SfdMpvFrame frames[16];
} SfdMpvFrameWork;

#endif
