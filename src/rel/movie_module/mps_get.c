#include "sofdec/mps.h"

extern intptr_t mps_check_handle_invalid(MpsHandle *handle);
extern int mps_set_error(MpsHandle *handle, int error);

int MPS_GetPketHd(MpsHandle *handle, MpsPacketHeader *result) {
    if (mps_check_handle_invalid(handle)) {
        return mps_set_error(0, 0xff020203);
    }
    *result = handle->packet_header;
    return 0;
}


int MPS_GetLastSysHd(MpsHandle *handle, MpsSystemHeader *result) {
    if (mps_check_handle_invalid(handle)) {
        return mps_set_error(0, 0xff020202);
    }
    *result = handle->last_system_header;
    return 0;
}

int MPS_GetSysHd(MpsHandle *handle, MpsSystemHeader *result, int index) {
    if (mps_check_handle_invalid(handle)) {
        return mps_set_error(0, 0xff020202);
    }
    *result = handle->system_headers[index];
    return 0;
}

int MPS_GetPackHd(MpsHandle *handle, MpsPackHeader *result) {
    if (mps_check_handle_invalid(handle)) {
        return mps_set_error(0, 0xff020201);
    }
    *result = handle->pack_header;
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
