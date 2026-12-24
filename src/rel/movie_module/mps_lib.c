#include "types.h"

typedef void (*MpsHandleErrCallback)(u32);

typedef struct MpsErrorHandleView {
    MpsHandleErrCallback callback0;
    union {
        u32 callback_arg0;
        MpsHandleErrCallback callback1;
    };
    u32 error_or_callback_arg1;
    s32 error;
} MpsErrorHandleView;

typedef void (*MpsLibraryErrCallback)(u32);

typedef struct MpsHandleStateView {
    s32 state;
    u8 pad_04[0xBC];
} MpsHandleStateView;

typedef struct MpsLibraryWorkView {
    MpsLibraryErrCallback callback0;
    union {
        u32 callback_arg0;
        MpsLibraryErrCallback callback1;
    };
    u32 error;
    s32 count;
    MpsHandleStateView items[];
} MpsLibraryWorkView;
extern void UTY_MemsetDword(u32 *dst, u32 value, u32 count);
extern void mps_dec_finish_noop(void);
extern void mps_get_finish_noop(void);




uintptr_t mps_last_handle = 0;
const char *mps_version_pointer = 0;
void *mps_library_work[2];

/* --- rel/movie_module/MPS_Destroy.c --- */
typedef struct MpsDestroyHandle {
    s32 state;
} MpsDestroyHandle;

typedef struct MpsDestroyErrorWork {
    void (*callback)(void *, s32);
    void *argument;
    s32 error;
} MpsDestroyErrorWork;


static inline s32 mps_report_destroy_error(s32 unused, s32 error) {
    MpsDestroyErrorWork *handler = mps_library_work[0];
    handler->error = error;
    if (handler->callback != 0) {
        handler->callback(handler->argument, error);
    }
    return error;
}

s32 MPS_Destroy(MpsDestroyHandle *handle) {
    s32 invalid;
    mps_last_handle = (uintptr_t)handle;
    if (handle == 0) {
        invalid = -1;
    } else if (handle->state == 1) {
        invalid = -1;
    } else {
        invalid = 0;
    }
    if (invalid != 0) {
        return mps_report_destroy_error(0, 0xff020103);
    }
    handle->state = 1;
    return 0;
}

/* --- rel/movie_module/MPS_Create.c --- */
/* --- rel/movie_module/MPS_Create.c --- */
typedef struct MpsHandleWords {
    s32 state;
    s32 error_callback;
    s32 error_object;
    s32 error;
    s32 packet_length_bytes;
    s32 pack_is_mpeg1;
    s32 pack_scr;
    s32 pack_mux_rate;
    s32 last_header_length;
    s32 last_rate_bound;
    s32 last_audio_bound;
    s32 last_video_bound;
    s32 last_fixed_flag;
    s32 last_csps_flag;
    s32 last_audio_lock_flag;
    s32 last_video_lock_flag;
    s32 system0_header_length;
    s32 system0_rate_bound;
    s32 system0_audio_bound;
    s32 system0_video_bound;
    s32 system0_fixed_flag;
    s32 system0_csps_flag;
    s32 system0_audio_lock_flag;
    s32 system0_video_lock_flag;
    s32 system1_header_length;
    s32 system1_rate_bound;
    s32 system1_audio_bound;
    s32 system1_video_bound;
    s32 system1_fixed_flag;
    s32 system1_csps_flag;
    s32 system1_audio_lock_flag;
    s32 system1_video_lock_flag;
    s32 system2_header_length;
    s32 system2_rate_bound;
    s32 system2_audio_bound;
    s32 system2_video_bound;
    s32 system2_fixed_flag;
    s32 system2_csps_flag;
    s32 system2_audio_lock_flag;
    s32 system2_video_lock_flag;
    s32 packet_stream_id;
    s32 packet_stream_type;
    s32 packet_stream_index;
    s32 packet_length;
    s32 packet_std_buffer_size;
    s32 packet_pts;
    s32 packet_dts;
    s32 packet_payload_length;
} MpsHandleWords;

typedef struct MpsLibWorkView {
    u32 callback_words[3];
    s32 count;
    MpsHandleWords entries[];
} MpsLibWorkView;

static inline MpsHandleWords *mps_find_free_handle(MpsLibWorkView *lib_work) {
    MpsHandleWords *entry;
    s32 i;

    entry = lib_work->entries;
    for (i = 0; i < lib_work->count; i++) {
        if (entry->state == 1) {
            return entry;
        }
        entry++;
    }
    return NULL;
}


MpsHandleWords *MPS_Create(void) {
    s32 i;
    MpsLibWorkView *module;
    MpsHandleWords *entry;

    module = mps_library_work[0];
    entry = mps_find_free_handle(module);
    if (NULL == entry) {
        return NULL;
    }
    UTY_MemsetDword( (u32 *)(void *)(entry), 0, 0x30);
    entry->state = 2;
    entry->error_callback = 0;
    entry->error_object = 0;
    entry->error = 0;
    entry->packet_length_bytes = 2;
    entry->pack_is_mpeg1 = -1;
    entry->pack_scr = -1;
    entry->pack_mux_rate = -1;
    entry->last_header_length = -1;
    entry->last_rate_bound = -1;
    entry->last_audio_bound = -1;
    entry->last_video_bound = -1;
    entry->last_fixed_flag = -1;
    entry->last_csps_flag = -1;
    entry->last_audio_lock_flag = -1;
    entry->last_video_lock_flag = -1;
    entry->system0_header_length = -1;
    entry->system0_rate_bound = -1;
    entry->system0_audio_bound = -1;
    entry->system0_video_bound = -1;
    entry->system0_fixed_flag = -1;
    entry->system0_csps_flag = -1;
    entry->system0_audio_lock_flag = -1;
    entry->system0_video_lock_flag = -1;
    entry->system1_header_length = -1;
    entry->system1_rate_bound = -1;
    entry->system1_audio_bound = -1;
    entry->system1_video_bound = -1;
    entry->system1_fixed_flag = -1;
    entry->system1_csps_flag = -1;
    entry->system1_audio_lock_flag = -1;
    entry->system1_video_lock_flag = -1;
    entry->system2_header_length = -1;
    entry->system2_rate_bound = -1;
    entry->system2_audio_bound = -1;
    entry->system2_video_bound = -1;
    entry->system2_fixed_flag = -1;
    entry->system2_csps_flag = -1;
    entry->system2_audio_lock_flag = -1;
    entry->system2_video_lock_flag = -1;
    entry->packet_stream_id = -1;
    entry->packet_stream_type = -1;
    entry->packet_stream_index = -1;
    entry->packet_length = -1;
    entry->packet_std_buffer_size = -1;
    entry->packet_pts = -1;
    entry->packet_dts = -1;
    entry->packet_payload_length = -1;
    return entry;
}

/* --- rel/movie_module/mps_check_handle_invalid.c --- */

intptr_t mps_check_handle_invalid(uintptr_t handle) {
    uintptr_t result;
    u32 state;
    mps_last_handle = handle;
    result = handle;
    if (handle == 0) {
    result = -1;
    return result;
    }
    state = *(u32 *)result;
    result = (state - 1);
    result = ((s32)(~(result | (1 - state))) >> 31);
    return result;
}

/* --- rel/movie_module/MPS_SetErrFn.c --- */
typedef void (*MpsErrCallback)(void *, s32);

typedef struct MpsErrFnHandle {
    s32 state;
    MpsErrCallback callback;
    void *argument;
} MpsErrFnHandle;

typedef struct MpsErrFnWork {
    MpsErrCallback callback;
    void *argument;
    s32 error;
} MpsErrFnWork;


static inline s32 mps_check_err_fn_handle(MpsErrFnHandle *handle) {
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

static inline s32 mps_report_set_err_fn_error(s32 unused, s32 error) {
    MpsErrFnWork *handler = mps_library_work[0];
    handler->error = error;
    if (handler->callback != 0) {
        handler->callback(handler->argument, error);
    }
    return error;
}

s32 MPS_SetErrFn(MpsErrFnHandle *handle, MpsErrCallback callback, void *argument) {
    s32 invalid;

    if (handle == 0) {
        MpsErrFnWork *handler = mps_library_work[0];
        handler->callback = callback;
        handler->argument = argument;
    } else {
        mps_last_handle = (uintptr_t)handle;

        invalid = mps_check_err_fn_handle(handle);
        if (invalid != 0) {
            return mps_report_set_err_fn_error(0, 0xFF020101);
        }

        handle->callback = callback;
        handle->argument = argument;
    }
    return 0;
}

s32 mps_set_error(MpsErrorHandleView *handle, s32 error) {
    if (handle == 0) {
        handle = mps_library_work[0];
        handle->error_or_callback_arg1 = error;
        if (error != 0) {
            if (handle->callback0 != 0) {
                handle->callback0(handle->callback_arg0);
            }
        }
    } else {
        handle->error = error;
        if (error != 0) {
            if (handle->callback1 != 0) {
                handle->callback1(handle->error_or_callback_arg1);
            }
        }
    }
    return error;
}

typedef struct MpsFinishErrorWork {
    void (*callback)(void *, s32);
    void *argument;
    s32 error;
} MpsFinishErrorWork;


static inline s32 mps_check_finish_handle(MpsHandleStateView *item) {
    mps_last_handle = (uintptr_t)item;
    if (item == NULL) {
        return -1;
    }
    if (item->state == 1) {
        return -1;
    }
    return 0;
}

static inline void mps_report_finish_error(s32 unused, s32 error) {
    MpsFinishErrorWork *handler = mps_library_work[0];
    handler->error = error;
    if (handler->callback != 0) {
        handler->callback(handler->argument, error);
    }
}

void MPS_Finish(void) {
    MpsHandleStateView *item;
    s32 i;
    s32 count;
    count = ((MpsLibraryWorkView *)mps_library_work[0])->count;
    item = ((MpsLibraryWorkView *)mps_library_work[0])->items;
    for (i = 0; i < count; item++, i++) {
        if (item->state != 1) {
            if (mps_check_finish_handle(item) != 0) {
                mps_report_finish_error(0, 0xFF020103);
            } else {
                item->state = 1;
            }
        }
    }
    mps_dec_finish_noop();
    mps_get_finish_noop();
}

extern const char mps_version_string[];
extern void mps_dec_init_noop(void);
extern void mps_get_init_noop(void);

static inline void initialize_entry_range(MpsHandleWords *entries, s32 count, s32 first) {
    for (; first < count; first++) {
        entries[first].state = 1;
    }
}

static inline s32 initialize_entries(s32 count, void *memory) {
    MpsLibWorkView *workspace;
    u32 word_count;

    mps_version_pointer = mps_version_string;
    mps_library_work[0] = memory;
    word_count = (u32)((count - 1) * 0xc0 + 0xd0) >> 2;
    UTY_MemsetDword((u32 *)memory, 0, word_count);
    workspace = mps_library_work[0];
    workspace->callback_words[0] = 0;
    workspace->callback_words[1] = 0;
    workspace->callback_words[2] = 0;
    ((MpsLibWorkView *)mps_library_work[0])->count = count;
    initialize_entry_range(((MpsLibWorkView *)mps_library_work[0])->entries, count, 0);
    return 0;
}

s32 MPS_Init(s32 count, void *memory) {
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
