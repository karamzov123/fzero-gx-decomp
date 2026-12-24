#include "types.h"

typedef void (*SfdErrorCallback)(void *object, s32 error);

typedef struct SfdErrorInfo {
    SfdErrorCallback callback;
    void *callback_object;
    s32 first_error;
    s32 error_count;
    s32 recovered_count;
} SfdErrorInfo;

typedef struct SfdTransportRegistry {
    u32 entries[15];
} SfdTransportRegistry;

typedef struct SfdTimerLibraryWork {
    s32 timer_words[3];
} SfdTimerLibraryWork;

typedef struct SfdHandle {
    u8 pad_0000[0x48];
    s32 playback_state;
    u8 pad_004C[0x940];
    SfdErrorInfo error_info;
    u8 pad_09A0[0x2038];
} SfdHandle;

typedef struct SfdLibraryConfig {
    const SfdTransportRegistry *transport_registry;
    s32 vsync_frequency;
} SfdLibraryConfig;

typedef struct SfdLibraryWork {
    s32 default_conditions[100];
    const SfdTransportRegistry *transport_registry_source;
    s32 vsync_frequency;
    s32 cleared_word;
    SfdErrorInfo error_info;
    SfdTimerLibraryWork timer_work;
    s32 buffer_work;
    SfdTransportRegistry transport_registry;
    s32 reset_in_progress;
    void *retained_adxt;
    SfdHandle *handles[8];
} SfdLibraryWork;

extern const u32 SFPLY_cond_dfl[102];

void ADXM_Unlock(void);
void ADXM_Lock(void);
void SJRBF_Finish(void);
void SJRBF_Init(void);
void SFBUF_Finish(s32 *work);
void SFBUF_Init(s32 *work);
void SFHDS_Finish(void);
void SFHDS_Init(void);
s32 SFD_Destroy(SfdHandle *handle);
void SFPLY_Init(void);
void SFTIM_Finish(SfdTimerLibraryWork *work);
void SFTIM_Init(SfdTimerLibraryWork *work, s32 vsync_frequency);
s32 SFTRN_Finish(SfdTransportRegistry *registry);
s32 SFTRN_Init(SfdTransportRegistry *registry, const SfdTransportRegistry *source);
void UTY_MemsetDword(void *destination, u32 value, u32 count);
void *MEM_Copy(void *destination, const void *source, u32 size);

const char sfd_version_string[] = "\nCRI SFD/GC Ver.1.852 Build:May  9 2003 15:19:20\n\0"
                                 "Append: MW2407 GC05Sep2002Patch3\n";

s32 sflib_handle_size = 0;
SfdHandle *sflib_last_handle = 0;
const char *sfd_version_pointer = 0;
SfdLibraryWork SFLIB_libwork;

void SFLIB_UnlockCs(int *token) {
    ADXM_Unlock();
}

void SFLIB_LockCs(int *token) {
    ADXM_Lock();
}

s32 SFLIB_CheckHn(SfdHandle *handle) {
    sflib_last_handle = handle;
    if (handle == 0) {
        return -1;
    }
    if (handle->playback_state == 0) {
        return -1;
    }
    return 0;
}

static inline void sflib_CallErrFn(SfdErrorInfo *info, s32 error) {
    if (error != 0 && info->callback != 0) {
        info->callback(info->callback_object, error);
    }
}

s32 SFD_SetErrFn(SfdHandle *handle, SfdErrorCallback callback, void *object) {
    if (handle == 0) {
        SFLIB_libwork.error_info.callback = callback;
        SFLIB_libwork.error_info.callback_object = object;
    } else {
        if (SFLIB_CheckHn(handle) != 0) {
            if (SFLIB_libwork.error_info.first_error == 0) {
                SFLIB_libwork.error_info.first_error = 0xFF000101;
            }
            sflib_CallErrFn(&SFLIB_libwork.error_info, 0xFF000101);
            return 0xFF000101;
        }
        handle->error_info.callback = callback;
        handle->error_info.callback_object = object;
    }
    return 0;
}

s32 SFLIB_SetErr(SfdHandle *handle, s32 error) {
    if (error == 0) {
        return 0;
    }
    if (handle == 0) {
        if (SFLIB_libwork.error_info.first_error == 0) {
            SFLIB_libwork.error_info.first_error = error;
        }
        sflib_CallErrFn(&SFLIB_libwork.error_info, error);
    } else {
        if (handle->error_info.first_error == 0) {
            handle->error_info.first_error = error;
        }
        sflib_CallErrFn(&handle->error_info, error);
        if (handle->playback_state > 0) {
            handle->playback_state = -handle->playback_state;
        }
    }
    return error;
}

void SFLIB_InitErrInf(SfdErrorInfo *info) {
    info->callback = 0;
    info->callback_object = 0;
    info->first_error = 0;
    info->error_count = 0;
    info->recovered_count = 0;
}

static inline s32 sflib_CheckResult(s32 result) {
    s32 error = 0;

    if (result != 0) {
        error = result;
    }
    return error;
}

s32 SFD_Finish(void) {
    SfdHandle **slot;
    s32 transport_error;
    s32 destroy_error;
    s32 i;
    s32 error;

    slot = SFLIB_libwork.handles;
    destroy_error = 0;
    i = 0;
    do {
        if (*slot != 0) {
            destroy_error = SFD_Destroy(*slot);
        }
        i++;
        slot++;
    } while (i < 8);
    SFTIM_Finish(&SFLIB_libwork.timer_work);
    SFBUF_Finish(&SFLIB_libwork.buffer_work);
    transport_error = SFTRN_Finish(&SFLIB_libwork.transport_registry);
    SFHDS_Finish();
    SJRBF_Finish();
    if (transport_error != 0) {
        return transport_error;
    }
    error = 0;
    if (destroy_error != 0) {
        error = destroy_error;
    }
    return error;
}

s32 SFD_Init(SfdLibraryConfig *config) {
    s32 vsync_frequency;
    const SfdTransportRegistry *registry_source;
    s32 error;
    s32 i;

    sflib_handle_size = sizeof(SfdHandle);
    sfd_version_pointer = sfd_version_string;
    SJRBF_Init();
    UTY_MemsetDword(&SFLIB_libwork, 0, sizeof(SFLIB_libwork) / sizeof(u32));
    MEM_Copy(SFLIB_libwork.default_conditions, SFPLY_cond_dfl, sizeof(SFLIB_libwork.default_conditions));
    vsync_frequency = config->vsync_frequency;
    registry_source = config->transport_registry;
    SFLIB_libwork.transport_registry_source = registry_source;
    SFLIB_libwork.vsync_frequency = vsync_frequency;
    SFLIB_libwork.cleared_word = 0;
    SFLIB_InitErrInf(&SFLIB_libwork.error_info);
    SFTIM_Init(&SFLIB_libwork.timer_work, vsync_frequency);
    SFBUF_Init(&SFLIB_libwork.buffer_work);
    SFLIB_libwork.reset_in_progress = 0;
    SFLIB_libwork.retained_adxt = NULL;
    for (i = 0; i < 8; i++) {
        SFLIB_libwork.handles[i] = 0;
    }
    error = sflib_CheckResult(SFTRN_Init(&SFLIB_libwork.transport_registry, config->transport_registry));
    if (error != 0) {
        return error;
    }
    SFPLY_Init();
    SFHDS_Init();
    return 0;
}

s32 SFD_IsVersionCompatible(const char *version, s32 handle_size) {
    return handle_size == sizeof(SfdHandle);
}
