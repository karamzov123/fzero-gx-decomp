#include "types.h"

typedef struct MpsHeaderWords {
    u32 copied_word_0;
    u32 copied_word_1;
    u32 copied_word_2;
    u32 copied_word_3;
    u32 copied_word_4;
    u32 copied_word_5;
    u32 copied_word_6;
    u32 copied_word_7;
} MpsHeaderWords;

typedef struct MpsLastSysHdHandle {
    u8 _pad00[0x20];
    MpsHeaderWords values;
} MpsLastSysHdHandle;

typedef struct MpsSystemHeaderView {
    u32 header_length;
    u32 rate_bound;
    u32 audio_bound;
    u32 video_bound;
    u32 fixed_flag;
    u32 csps_flag;
    u32 audio_lock_flag;
    u32 video_lock_flag;
} MpsSystemHeaderView;

typedef struct MpsSysHdsHandle {
    u8 _pad00[0x40];
    MpsSystemHeaderView values[1];
} MpsSysHdsHandle;

typedef struct MpsPackHeaderView {
    u32 is_mpeg1;
    u32 scr;
    u32 mux_rate;
} MpsPackHeaderView;

typedef struct MpsPackHdHandle {
    u8 pad[0x14];
    MpsPackHeaderView values;
} MpsPackHdHandle;
extern intptr_t mps_check_handle_invalid(uintptr_t handle);
extern s32 mps_set_error(void *movie, s32 value);

typedef struct {
    u8 pad_00[0xa0];
    MpsHeaderWords values;
} MpsPketHdHandle;

int MPS_GetPketHd(MpsPketHdHandle *handle, MpsHeaderWords *result) {
    if (mps_check_handle_invalid((uintptr_t)handle)) {
        return mps_set_error(0, 0xff020203);
    }
    *result = handle->values;
    return 0;
}


int MPS_GetLastSysHd(MpsLastSysHdHandle *handle, MpsHeaderWords *result) {
    if (mps_check_handle_invalid( (uintptr_t)(MpsLastSysHdHandle *)(handle))) {
        return mps_set_error(0, 0xff020202);
    }
    *result = handle->values;
    return 0;
}




int MPS_GetSysHd(MpsSysHdsHandle *handle, MpsSystemHeaderView *result, int index) {
    if (mps_check_handle_invalid( (uintptr_t)(MpsSysHdsHandle *)(handle))) {
        return mps_set_error(0, 0xff020202);
    }
    *result = handle->values[index];
    return 0;
}

/* --- rel/movie_module/MPS_GetPackHd.c --- */
/* --- rel/movie_module/MPS_GetPackHd.c --- */



int MPS_GetPackHd(MpsPackHdHandle *handle, MpsPackHeaderView *result) {
    if (mps_check_handle_invalid( (uintptr_t)(MpsPackHdHandle *)(handle))) {
        return mps_set_error(0, 0xff020201);
    }
    *result = handle->values;
    return 0;
}

/* --- rel/movie_module/mps_get_finish_noop.c --- */
// mps_get_finish_noop: empty in retail (single blr).
void mps_get_finish_noop(void) {
}

/* --- rel/movie_module/mps_get_init_noop.c --- */
// mps_get_init_noop: empty in retail (single blr).
void mps_get_init_noop(void) {
}
