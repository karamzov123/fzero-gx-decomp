#include "sofdec/mps.h"

extern void UTY_MemsetDword(u32 *dst, u32 value, u32 count);
extern void mps_dec_init_noop(void);
extern void mps_get_init_noop(void);
extern void mps_dec_finish_noop(void);
extern void mps_get_finish_noop(void);
extern const char mps_version_string[];

MpsHandle *mps_last_handle = 0;
const char *mps_version_pointer = 0;
MpsLibWork *mps_library_work[2];

static inline int mps_report_error(int unused, int error) {
    MpsLibWork *work = mps_library_work[0];
    work->error = error;
    if (work->error_callback != 0) {
        work->error_callback(work->error_object, error);
    }
    return error;
}

int MPS_Destroy(MpsHandle *handle) {
    s32 invalid;
    mps_last_handle = handle;
    if (handle == 0) {
        invalid = -1;
    } else if (handle->state == 1) {
        invalid = -1;
    } else {
        invalid = 0;
    }
    if (invalid != 0) {
        return mps_report_error(0, 0xff020103);
    }
    handle->state = 1;
    return 0;
}

static inline MpsHandle *mps_find_free_handle(MpsLibWork *work) {
    MpsHandle *entry;
    s32 i;

    entry = work->handles;
    for (i = 0; i < work->handle_count; i++) {
        if (entry->state == 1) {
            return entry;
        }
        entry++;
    }
    return NULL;
}

MpsHandle *MPS_Create(void) {
    s32 i;
    MpsLibWork *work;
    MpsHandle *entry;

    work = mps_library_work[0];
    entry = mps_find_free_handle(work);
    if (NULL == entry) {
        return NULL;
    }
    UTY_MemsetDword((u32 *)entry, 0, sizeof(MpsHandle) / sizeof(u32));
    entry->state = 2;
    entry->error_callback = 0;
    entry->error_object = 0;
    entry->error = 0;
    entry->packet_length_bytes = 2;
    entry->pack_header.is_mpeg1 = -1;
    entry->pack_header.scr = -1;
    entry->pack_header.mux_rate = -1;
    entry->last_system_header.header_length = -1;
    entry->last_system_header.rate_bound = -1;
    entry->last_system_header.audio_bound = -1;
    entry->last_system_header.video_bound = -1;
    entry->last_system_header.fixed_flag = -1;
    entry->last_system_header.csps_flag = -1;
    entry->last_system_header.audio_lock_flag = -1;
    entry->last_system_header.video_lock_flag = -1;
    entry->system_headers[0].header_length = -1;
    entry->system_headers[0].rate_bound = -1;
    entry->system_headers[0].audio_bound = -1;
    entry->system_headers[0].video_bound = -1;
    entry->system_headers[0].fixed_flag = -1;
    entry->system_headers[0].csps_flag = -1;
    entry->system_headers[0].audio_lock_flag = -1;
    entry->system_headers[0].video_lock_flag = -1;
    entry->system_headers[1].header_length = -1;
    entry->system_headers[1].rate_bound = -1;
    entry->system_headers[1].audio_bound = -1;
    entry->system_headers[1].video_bound = -1;
    entry->system_headers[1].fixed_flag = -1;
    entry->system_headers[1].csps_flag = -1;
    entry->system_headers[1].audio_lock_flag = -1;
    entry->system_headers[1].video_lock_flag = -1;
    entry->system_headers[2].header_length = -1;
    entry->system_headers[2].rate_bound = -1;
    entry->system_headers[2].audio_bound = -1;
    entry->system_headers[2].video_bound = -1;
    entry->system_headers[2].fixed_flag = -1;
    entry->system_headers[2].csps_flag = -1;
    entry->system_headers[2].audio_lock_flag = -1;
    entry->system_headers[2].video_lock_flag = -1;
    entry->packet_header.stream_id = -1;
    entry->packet_header.stream_type = -1;
    entry->packet_header.stream_index = -1;
    entry->packet_header.packet_length = -1;
    entry->packet_header.std_buffer_size = -1;
    entry->packet_header.pts = -1;
    entry->packet_header.dts = -1;
    entry->packet_header.payload_length = -1;
    return entry;
}

intptr_t mps_check_handle_invalid(MpsHandle *handle) {
    mps_last_handle = handle;
    if (handle == 0) {
        return -1;
    }
    return handle->state == 1 ? -1 : 0;
}

static inline s32 mps_check_err_fn_handle(MpsHandle *handle) {
    s32 invalid;
    invalid = -1;
    if (handle == NULL) {
        invalid = -1;
    } else if (handle->state == 1) {
        invalid = -1;
    } else {
        invalid = 0;
    }
    return invalid;
}

int MPS_SetErrFn(MpsHandle *handle, MpsErrorFn callback, void *object) {
    s32 invalid;

    if (handle == 0) {
        MpsLibWork *work = mps_library_work[0];
        work->error_callback = callback;
        work->error_object = object;
    } else {
        mps_last_handle = handle;

        invalid = mps_check_err_fn_handle(handle);
        if (invalid != 0) {
            return mps_report_error(0, 0xFF020101);
        }

        handle->error_callback = callback;
        handle->error_object = object;
    }
    return 0;
}

int mps_set_error(MpsHandle *handle, int error) {
    if (handle == 0) {
        MpsLibWork *work = mps_library_work[0];
        work->error = error;
        if (error != 0) {
            if (work->error_callback != 0) {
                work->error_callback(work->error_object, error);
            }
        }
    } else {
        handle->error = error;
        if (error != 0) {
            if (handle->error_callback != 0) {
                handle->error_callback(handle->error_object, error);
            }
        }
    }
    return error;
}

static inline s32 mps_check_finish_handle(MpsHandle *handle) {
    mps_last_handle = handle;
    if (handle == NULL) {
        return -1;
    }
    if (handle->state == 1) {
        return -1;
    }
    return 0;
}

void MPS_Finish(void) {
    MpsHandle *handle;
    s32 i;
    s32 count;
    count = mps_library_work[0]->handle_count;
    handle = mps_library_work[0]->handles;
    for (i = 0; i < count; handle++, i++) {
        if (handle->state != 1) {
            if (mps_check_finish_handle(handle) != 0) {
                mps_report_error(0, 0xFF020103);
            } else {
                handle->state = 1;
            }
        }
    }
    mps_dec_finish_noop();
    mps_get_finish_noop();
}

static inline void initialize_entry_range(MpsHandle *entries, s32 count, s32 first) {
    for (; first < count; first++) {
        entries[first].state = 1;
    }
}

static inline s32 initialize_entries(s32 count, void *memory) {
    MpsLibWork *work;
    u32 word_count;

    mps_version_pointer = mps_version_string;
    mps_library_work[0] = memory;
    word_count = (u32)((count - 1) * sizeof(MpsHandle) + sizeof(MpsLibWork)) >> 2;
    UTY_MemsetDword((u32 *)memory, 0, word_count);
    work = mps_library_work[0];
    work->error_callback = 0;
    work->error_object = 0;
    work->error = 0;
    mps_library_work[0]->handle_count = count;
    initialize_entry_range(mps_library_work[0]->handles, count, 0);
    return 0;
}

int MPS_Init(int count, void *memory) {
    s32 result = initialize_entries(count, memory);
    if (result != 0) {
        return result;
    }
    mps_dec_init_noop();
    mps_get_init_noop();
    return 0;
}

#ifdef __MWERKS__
__declspec(section ".rodata")
#endif
const char mps_version_string[] __attribute__((aligned(8))) =
    "\nCRI MPS/GC Ver.1.669 Build:May  9 2003 15:17:49\n";
