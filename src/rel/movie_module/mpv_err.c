#include "types.h"
#include "sofdec/mpv_context.h"

MPVErrorInfo lbl_12_bss_4E60 __attribute__((aligned(32)));
s32 lbl_12_bss_4E74;

s32 fn_12_A660(MPVContext *movie, s32 state) {
    if (movie == 0) {
        lbl_12_bss_4E60.first_error = state;
        if (state != 0 && lbl_12_bss_4E60.callback != 0) {
            lbl_12_bss_4E60.callback(lbl_12_bss_4E60.callback_object, state);
        }
    } else {
        movie->error_info.first_error = state;
        if (state != 0 && movie->error_info.callback != 0) {
            movie->error_info.callback(movie->error_info.callback_object, state);
        }
    }
    return state;
}

int fn_12_A6E8(MPVContext *handle, MPVErrorCallback callback, void *object) {
    if (fn_12_CAB4(handle) != 0) {
        return fn_12_A660(0, 0xFF030203);
    }
    handle->error_info.callback = callback;
    handle->error_info.callback_object = object;
    return 0;
}

void fn_12_A774(MPVErrorInfo *info) {
    info->callback = 0;
    info->callback_object = 0;
    info->first_error = 0;
    info->decoded_count = 0;
    info->skipped_count = 0;
}

void fn_12_A790(void) {
    lbl_12_bss_4E60.callback = 0;
    lbl_12_bss_4E60.callback_object = 0;
    lbl_12_bss_4E60.first_error = 0;
    lbl_12_bss_4E60.decoded_count = 0;
    lbl_12_bss_4E60.skipped_count = 0;
}
