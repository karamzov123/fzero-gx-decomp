#include "types.h"

typedef void (*SfdErrorCallback)(void *object, s32 error);

typedef struct SfdErrorInfo {
    SfdErrorCallback callback;
    void *callback_object;
    s32 first_error;
    s32 field_0C;
    s32 field_10;
} SfdErrorInfo;

typedef struct SfdTransportRegistry {
    u32 entries[15];
} SfdTransportRegistry;

typedef struct SfdTimerLibraryWork {
    s32 fields[3];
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
    s32 timer_source;
} SfdLibraryConfig;

typedef struct SfdLibraryWork {
    s32 default_conditions[100];
    const SfdTransportRegistry *transport_registry_source;
    s32 timer_source;
    s32 field_0198;
    SfdErrorInfo error_info;
    SfdTimerLibraryWork timer_work;
    s32 buffer_work;
    SfdTransportRegistry transport_registry;
    s32 reset_in_progress;
    void *retained_adxt;
    SfdHandle *handles[8];
} SfdLibraryWork;

extern const u32 lbl_12_rodata_C78[102];

void fn_8004EBB4(void);
void fn_8004EBD4(void);
void SJRBF_Finish(void);
void SJRBF_Init(void);
void SFBUF_Finish(s32 *work);
void SFBUF_Init(s32 *work);
void sfhds_InitDecoderPool(void);
void sfhds_SetupWorkArea(void);
s32 SFD_Destroy(SfdHandle *handle);
void SFPLY_Init(void);
void SFTIM_Finish(SfdTimerLibraryWork *work);
void SFTIM_Init(SfdTimerLibraryWork *work, s32 source);
s32 SFTRN_Finish(SfdTransportRegistry *registry);
s32 SFTRN_Init(SfdTransportRegistry *registry, const SfdTransportRegistry *source);
void UTY_MemsetD(void *destination, u32 value, u32 count);
void *MEM_Copy(void *destination, const void *source, u32 size);

const char lbl_12_rodata_B00[] = "\nCRI SFD/GC Ver.1.852 Build:May  9 2003 15:19:20\n\0"
                                 "Append: MW2407 GC05Sep2002Patch3\n";

s32 lbl_12_bss_7C58 = 0;
SfdHandle *lbl_12_bss_7C5C = 0;
const char *lbl_12_bss_7C60 = 0;
SfdLibraryWork lbl_12_bss_7C64;

void sflib_Lock(int *token) {
    fn_8004EBB4();
}

void sflib_Unlock(int *token) {
    fn_8004EBD4();
}

s32 sflib_CheckHandle(SfdHandle *handle) {
    lbl_12_bss_7C5C = handle;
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

s32 sflib_SetErrorCallback(SfdHandle *handle, SfdErrorCallback callback, void *object) {
    if (handle == 0) {
        lbl_12_bss_7C64.error_info.callback = callback;
        lbl_12_bss_7C64.error_info.callback_object = object;
    } else {
        if (sflib_CheckHandle(handle) != 0) {
            if (lbl_12_bss_7C64.error_info.first_error == 0) {
                lbl_12_bss_7C64.error_info.first_error = 0xFF000101;
            }
            sflib_CallErrFn(&lbl_12_bss_7C64.error_info, 0xFF000101);
            return 0xFF000101;
        }
        handle->error_info.callback = callback;
        handle->error_info.callback_object = object;
    }
    return 0;
}

s32 sflib_RecordError(SfdHandle *handle, s32 error) {
    if (error == 0) {
        return 0;
    }
    if (handle == 0) {
        if (lbl_12_bss_7C64.error_info.first_error == 0) {
            lbl_12_bss_7C64.error_info.first_error = error;
        }
        sflib_CallErrFn(&lbl_12_bss_7C64.error_info, error);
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

void sflib_ClearErrorInfo(SfdErrorInfo *info) {
    info->callback = 0;
    info->callback_object = 0;
    info->first_error = 0;
    info->field_0C = 0;
    info->field_10 = 0;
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

    slot = lbl_12_bss_7C64.handles;
    destroy_error = 0;
    i = 0;
    do {
        if (*slot != 0) {
            destroy_error = SFD_Destroy(*slot);
        }
        i++;
        slot++;
    } while (i < 8);
    SFTIM_Finish(&lbl_12_bss_7C64.timer_work);
    SFBUF_Finish(&lbl_12_bss_7C64.buffer_work);
    transport_error = SFTRN_Finish(&lbl_12_bss_7C64.transport_registry);
    sfhds_InitDecoderPool();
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
    s32 timer_source;
    const SfdTransportRegistry *registry_source;
    s32 error;
    s32 i;

    lbl_12_bss_7C58 = sizeof(SfdHandle);
    lbl_12_bss_7C60 = lbl_12_rodata_B00;
    SJRBF_Init();
    UTY_MemsetD(&lbl_12_bss_7C64, 0, sizeof(lbl_12_bss_7C64) / sizeof(u32));
    MEM_Copy(lbl_12_bss_7C64.default_conditions, lbl_12_rodata_C78, sizeof(lbl_12_bss_7C64.default_conditions));
    timer_source = config->timer_source;
    registry_source = config->transport_registry;
    lbl_12_bss_7C64.transport_registry_source = registry_source;
    lbl_12_bss_7C64.timer_source = timer_source;
    lbl_12_bss_7C64.field_0198 = 0;
    sflib_ClearErrorInfo(&lbl_12_bss_7C64.error_info);
    SFTIM_Init(&lbl_12_bss_7C64.timer_work, timer_source);
    SFBUF_Init(&lbl_12_bss_7C64.buffer_work);
    lbl_12_bss_7C64.reset_in_progress = 0;
    lbl_12_bss_7C64.retained_adxt = NULL;
    for (i = 0; i < 8; i++) {
        lbl_12_bss_7C64.handles[i] = 0;
    }
    error = sflib_CheckResult(SFTRN_Init(&lbl_12_bss_7C64.transport_registry, config->transport_registry));
    if (error != 0) {
        return error;
    }
    SFPLY_Init();
    sfhds_SetupWorkArea();
    return 0;
}

s32 sflib_CheckHandleSize(const char *version, s32 handle_size) {
    return handle_size == sizeof(SfdHandle);
}
