#include "types.h"
#include "sofdec/sfx.h"

void *memset(void *dst, int value, u32 size);
SFXZObject *SFXZ_Create(void);
void SFXZ_Destroy(SFXZObject *object);
void SFXZ_StubA(void);
void SFXZ_StubB(void);
SFXAObject *SFXA_Create(void);
void SFXA_Destroy(SFXAObject *object);
void SFXA_Finish(void);
void SFXA_Init(void);
void SFX_SUD_Finish(void);
void SFX_SUD_Init(void);
void CFT_Ycc420plnToArgb8888Init(SFXLibraryWork *work);

const char lbl_12_rodata_448[] = "\nCRI SFX/GC Ver.1.24 Build:May  9 2003 15:19:50\n";

s32 lbl_12_bss_8 = 0;
s32 lbl_12_bss_C = 0;
SFXLibraryWork lbl_12_bss_10;
const char *lbl_12_bss_4B8;

s32 SFX_GetStatus(void) {
    return lbl_12_bss_C;
}

s32 SFX_GetCcirFx(void) {
    return lbl_12_bss_10.ccir_fx;
}

void SFX_ReportError(SFXHandle *handle, void *frame, const char *message) {
    SFXErrorCallback callback = lbl_12_bss_10.error_callback;
    void *object = lbl_12_bss_10.error_object;

    lbl_12_bss_10.error_count++;
    if (callback != 0) {
        callback(object, message);
    }
}

void SFX_DestroyHandle(SFXHandle *handle) {
    if (handle != 0) {
        SFXZObject *depth = handle->depth;
        SFXAObject *alpha = handle->alpha;

        handle->active = 0;
        SFXZ_Destroy(depth);
        SFXA_Destroy(alpha);
        lbl_12_bss_10.active_count--;
    }
}

static inline SFXHandle *sfx_FindFreeHandle(void) {
    SFXHandle *handle = lbl_12_bss_10.handles;
    s32 i;

    for (i = 0; i < lbl_12_bss_10.handle_count; i++) {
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

SFXHandle *SFX_CreateHandle(void *buffer, s32 buffer_size) {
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
    handle->output_width = 0;
    handle->depth_enabled = 1;
    handle->field_28 = 0;
    handle->table_type = 0;
    handle->work_buffers[0] = (u8 *)(((uintptr_t)buffer + 31) & ~31);
    handle->work_buffers[1] = handle->work_buffers[0] + 0x400;
    handle->work_buffers[2] = handle->work_buffers[1] + 0x400;
    handle->work_buffers[3] = handle->work_buffers[2] + 0x400;
    handle->work = buffer;
    handle->work_size = buffer_size;
    handle->frame_number = -1;
    handle->active = 1;
    depth = SFXZ_Create();
    if (depth == 0) {
        SFX_ReportError(0, 0, "E201281: SfxZHn: can't create.");
        SFX_DestroyHandle(handle);
        return 0;
    }
    handle->depth = depth;
    alpha = SFXA_Create();
    if (alpha == 0) {
        SFX_ReportError(0, 0, "E202011: SfxAHn: can't create.");
        SFX_DestroyHandle(handle);
        return 0;
    }
    handle->alpha = alpha;
    lbl_12_bss_10.active_count++;
    return handle;
}

void SFX_SetErrorCallback(SFXErrorCallback callback, void *object) {
    lbl_12_bss_10.error_callback = callback;
    lbl_12_bss_10.error_object = object;
}

void SFX_Finish(void) {
    if (lbl_12_bss_8 > 0) {
        SFXZ_StubA();
        SFXA_Finish();
        SFX_SUD_Finish();
        lbl_12_bss_8--;
    }
}

void SFX_Init(void) {
    if (lbl_12_bss_8 < 1) {
        lbl_12_bss_4B8 = lbl_12_rodata_448;
        memset(&lbl_12_bss_10, 0, sizeof(lbl_12_bss_10));
        lbl_12_bss_10.handle_count = 8;
        lbl_12_bss_10.ccir_fx = 1;
        CFT_Ycc420plnToArgb8888Init(&lbl_12_bss_10);
        SFX_SUD_Init();
        SFXZ_StubB();
        SFXA_Init();
        lbl_12_bss_C = 0;
        lbl_12_bss_8++;
    }
}
