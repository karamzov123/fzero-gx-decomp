#include "types.h"
#include "sofdec/mpv_context.h"

MPVErrorInfo lbl_12_bss_4E60 __attribute__((aligned(32)));
s32 lbl_12_bss_4E74;

s32 MPV_ReportError(MPVContext *movie, s32 state) {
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

int MPV_SetErrCallback(MPVContext *handle, MPVErrorCallback callback, void *object) {
    if (MPV_CheckHandle(handle) != 0) {
        return MPV_ReportError(0, 0xFF030203);
    }
    handle->error_info.callback = callback;
    handle->error_info.callback_object = object;
    return 0;
}

void MPV_InitErrInfo(MPVErrorInfo *info) {
    info->callback = 0;
    info->callback_object = 0;
    info->first_error = 0;
    info->decoded_count = 0;
    info->skipped_count = 0;
}

void MPV_ResetGlobalErrInfo(void) {
    lbl_12_bss_4E60.callback = 0;
    lbl_12_bss_4E60.callback_object = 0;
    lbl_12_bss_4E60.first_error = 0;
    lbl_12_bss_4E60.decoded_count = 0;
    lbl_12_bss_4E60.skipped_count = 0;
}
