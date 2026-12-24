#include "types.h"
#include "sofdec/mpv.h"
#include "sofdec/mpv_context.h"

s32 MPV_GetPictureAttrs(MPVContext *movie, MPVPictureAttributes *picture) {
    if (MPV_CheckHandle(movie) != 0) {
        return MPV_ReportError(0, 0xFF03020C);
    }
    *picture = movie->condition_state.picture;
    return 0;
}

s32 MPV_GetBitRate(MPVContext *movie, s32 *bit_rate) {
    if (MPV_CheckHandle(movie)) {
        return MPV_ReportError(0, 0xff03020d);
    }
    *bit_rate = movie->bit_rate;
    return 0;
}

int MPV_GetVbvInfo(MPVContext *movie, s32 *buffer_size, s32 *delay, s32 *buffer_fill) {
    s32 rate;

    if (MPV_CheckHandle(movie)) {
        return MPV_ReportError(0, 0xff03020f);
    }

    *buffer_size = movie->vbv_buffer_units << 11;
    *delay = movie->vbv_delay;
    rate = movie->bit_rate;

    if (rate == 0x3FFFF) {
        *buffer_fill = -1;
    } else {
        *buffer_fill = (movie->vbv_delay * rate) / 1800;
    }

    return 0;
}

int MPV_GetLinkFlags(MPVContext *movie, s32 *first, s32 *second) {
    if (MPV_CheckHandle(movie)) {
        return MPV_ReportError(0, 0xff03020e);
    }

    *first = movie->link_flag_0;
    *second = movie->link_flag_1;
    return 0;
}
