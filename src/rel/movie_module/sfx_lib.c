#include "dolphin/os_address.h"
#include "types.h"
#include "sofdec/sfx.h"

#include "msl/string.h"
SFXZObject *SFXZ_Create(void);
void SFXZ_Destroy(SFXZObject *object);
void SFXZ_Finish(void);
void SFXZ_Init(void);
SFXAObject *SFXA_Create(void);
void SFXA_Destroy(SFXAObject *object);
void SFXA_Finish(void);
void SFXA_Init(void);
void CFT_Ycc420plnToArgb8888Init(void);

const char sfx_version_string[] = "\nCRI SFX/GC Ver.1.24 Build:May  9 2003 15:19:50\n";

s32 sfx_init_cnt = 0;
s32 sfx_status = 0;
const char *sfx_version_pointer;
SFXLibraryWork sfx_library_work;

void SFX_Init(void) {
    if (sfx_init_cnt < 1) {
        sfx_version_pointer = sfx_version_string;
        memset(&sfx_library_work, 0, sizeof(sfx_library_work));
        sfx_library_work.handle_count = 8;
        sfx_library_work.ccir_fx = 1;
        CFT_Ycc420plnToArgb8888Init();
        SFX_SUD_Init();
        SFXZ_Init();
        SFXA_Init();
        sfx_status = 0;
        sfx_init_cnt++;
    }
}

void SFX_Finish(void) {
    if (sfx_init_cnt > 0) {
        SFXZ_Finish();
        SFXA_Finish();
        SFX_SUD_Finish();
        sfx_init_cnt--;
    }
}

void SFX_SetErrFn(SFXErrorCallback callback, void *object) {
    sfx_library_work.error_callback = callback;
    sfx_library_work.error_object = object;
}

static inline SFXHandle *sfx_FindFreeHandle(void) {
    SFXHandle *handle = sfx_library_work.handles;
    s32 i;

    for (i = 0; i < sfx_library_work.handle_count; i++) {
        if (handle->active == 0) {
            return handle;
        }
        handle++;
    }
    return 0;
}

static inline s32 sfx_IsEnoughWork(s32 size) {
    return size >= 0x301f;
}

SFXHandle *SFX_Create(void *buffer, s32 buffer_size) {
    SFXHandle *handle = sfx_FindFreeHandle();
    SFXZObject *depth;
    SFXAObject *alpha;

    if (handle == 0) {
        return handle;
    }
    if (sfx_IsEnoughWork(buffer_size) != 1) {
        SFX_ReportError(0, 0, "E201194: sfx_InitHn: work size is short.");
        return 0;
    }
    memset(handle, 0, sizeof(*handle));
    handle->composition_mode = 0;
    handle->output_pitch = 0;
    handle->output_height = 0;
    handle->depth_enabled = 1;
    handle->cleared_word = 0;
    handle->table_type = 0;
    handle->work_buffers[0] = (u8 *)OSRoundUp32B(buffer);
    handle->work_buffers[1] = handle->work_buffers[0] + 0x400;
    handle->work_buffers[2] = handle->work_buffers[1] + 0x400;
    handle->work_buffers[3] = handle->work_buffers[2] + 0x400;
    handle->work = buffer;
    handle->work_size = buffer_size;
    handle->split_fields = -1;
    handle->active = 1;
    depth = SFXZ_Create();
    if (depth == 0) {
        SFX_ReportError(0, 0, "E201281: SfxZHn: can't create.");
        SFX_Destroy(handle);
        return 0;
    }
    handle->depth = depth;
    alpha = SFXA_Create();
    if (alpha == 0) {
        SFX_ReportError(0, 0, "E202011: SfxAHn: can't create.");
        SFX_Destroy(handle);
        return 0;
    }
    handle->alpha = alpha;
    sfx_library_work.active_count++;
    return handle;
}

void SFX_Destroy(SFXHandle *handle) {
    if (handle != 0) {
        SFXZObject *depth = handle->depth;
        SFXAObject *alpha = handle->alpha;

        handle->active = 0;
        SFXZ_Destroy(depth);
        SFXA_Destroy(alpha);
        sfx_library_work.active_count--;
    }
}

void SFX_ReportError(void *handle, void *frame, const char *message) {
    SFXErrorCallback callback = sfx_library_work.error_callback;
    void *object = sfx_library_work.error_object;

    sfx_library_work.error_count++;
    if (callback != 0) {
        callback(object, message);
    }
}

s32 SFX_GetCcirFx(void) {
    return sfx_library_work.ccir_fx;
}

s32 SFX_GetStatus(void) {
    return sfx_status;
}
