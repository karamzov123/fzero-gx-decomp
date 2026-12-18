#include "types.h"
#include "sofdec/mpv.h"
#include "sofdec/mpv_context.h"

int fn_12_A9C4(MPVContext *movie, s32 *first, s32 *second) {
    if (fn_12_CAB4(movie)) {
        return fn_12_A660(0, 0xff03020e);
    }

    *first = movie->link_flag_0;
    *second = movie->link_flag_1;
    return 0;
}

int fn_12_AA38(MPVContext *movie, s32 *buffer_size, s32 *delay, s32 *byte_rate) {
    s32 rate;

    if (fn_12_CAB4(movie)) {
        return fn_12_A660(0, 0xff03020f);
    }

    *buffer_size = movie->vbv_buffer_units << 11;
    *delay = movie->vbv_delay;
    rate = movie->bit_rate;

    if (rate == 0x3FFFF) {
        *byte_rate = -1;
    } else {
        *byte_rate = (movie->vbv_delay * rate) / 1800;
    }

    return 0;
}

s32 fn_12_AB00(MPVContext *movie, s32 *bit_rate) {
    if (fn_12_CAB4(movie)) {
        return fn_12_A660(0, 0xff03020d);
    }
    *bit_rate = movie->bit_rate;
    return 0;
}

s32 fn_12_AB60(MPVContext *movie, MPVPictureAttributes *picture) {
    if (fn_12_CAB4(movie) != 0) {
        return fn_12_A660(0, 0xFF03020C);
    }
    *picture = movie->condition_state.picture;
    return 0;
}
