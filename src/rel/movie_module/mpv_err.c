#include "sofdec/mwply.h"
#include "types.h"
#include "sofdec/mpv_context.h"

s32 mpv_err_unused_s32;
MPVErrorInfo mpv_error_info __attribute__((aligned(32)));

void MPV_ResetGlobalErrInfo(void) {
    mpv_error_info.callback = 0;
    mpv_error_info.callback_object = 0;
    mpv_error_info.last_error = 0;
    mpv_error_info.error_count = 0;
    mpv_error_info.recovered_count = 0;
}

void MPV_InitErrInfo(MPVErrorInfo *info) {
    info->callback = 0;
    info->callback_object = 0;
    info->last_error = 0;
    info->error_count = 0;
    info->recovered_count = 0;
}

int MPV_SetErrCallback(MPVContext *handle, MPVErrorCallback callback, SfdHandle *object) {
    if (MPV_CheckHandle(handle) != 0) {
        return MPV_ReportError(0, 0xFF030203);
    }
    handle->error_info.callback = callback;
    handle->error_info.callback_object = object;
    return 0;
}

s32 MPV_ReportError(MPVContext *handle, s32 error) {
    if (handle == 0) {
        mpv_error_info.last_error = error;
        if (error != 0 && mpv_error_info.callback != 0) {
            mpv_error_info.callback(mpv_error_info.callback_object, error);
        }
    } else {
        handle->error_info.last_error = error;
        if (error != 0 && handle->error_info.callback != 0) {
            handle->error_info.callback(handle->error_info.callback_object, error);
        }
    }
    return error;
}
