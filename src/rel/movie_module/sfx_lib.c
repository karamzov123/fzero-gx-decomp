#include "types.h"
#include "sofdec/sfx.h"

void *memset(void *dst, int value, u32 size);
SFXZObject *fn_12_48C4(void);
void fn_12_48A0(SFXZObject *object);
void fn_12_4934(void);
void fn_12_4938(void);
SFXAObject *fn_12_3570(void);
void fn_12_354C(SFXAObject *object);
void fn_12_35EC(void);
void fn_12_35F0(void);
void fn_12_49F8(void);
void fn_12_4A18(void);
void fn_12_3D624(SFXLibraryWork *work);

const char lbl_12_rodata_448[] = "\nCRI SFX/GC Ver.1.24 Build:May  9 2003 15:19:50\n";

s32 lbl_12_bss_8 = 0;
s32 lbl_12_bss_C = 0;
SFXLibraryWork lbl_12_bss_10;
const char *lbl_12_bss_4B8;

/* fzgx:begin fn_12_307C */
s32 fn_12_307C(void) {
    return lbl_12_bss_C;
}
/* fzgx:end fn_12_307C */

/* fzgx:begin fn_12_308C */
s32 fn_12_308C(void) {
    return lbl_12_bss_10.ccir_fx;
}
/* fzgx:end fn_12_308C */

/* fzgx:begin fn_12_309C */
void fn_12_309C(SFXHandle *handle, void *frame, const char *message) {
    SFXErrorCallback callback = lbl_12_bss_10.error_callback;
    void *object = lbl_12_bss_10.error_object;

    lbl_12_bss_10.error_count++;
    if (callback != 0) {
        callback(object, message);
    }
}
/* fzgx:end fn_12_309C */

/* fzgx:begin fn_12_30E8 */
void fn_12_30E8(SFXHandle *handle) {
    if (handle != 0) {
        SFXZObject *depth = handle->depth;
        SFXAObject *alpha = handle->alpha;

        handle->active = 0;
        fn_12_48A0(depth);
        fn_12_354C(alpha);
        lbl_12_bss_10.active_count--;
    }
}
/* fzgx:end fn_12_30E8 */

/* fzgx:begin fn_12_3148 */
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

SFXHandle *fn_12_3148(void *buffer, s32 buffer_size) {
    SFXHandle *handle = sfx_FindFreeHandle();
    SFXZObject *depth;
    SFXAObject *alpha;

    if (handle == 0) {
        return handle;
    }
    if (sfx_IsEnoughWork(buffer_size) != 1) {
        fn_12_309C(0, 0, "E201194: sfx_InitHn: work size is short.");
        return 0;
    }
    memset(handle, 0, sizeof(*handle));
    handle->composition_mode = 0;
    handle->effect_type = 0;
    handle->output_width = 0;
    handle->depth_enabled = 1;
    handle->field_28 = 0;
    handle->table_type = 0;
    handle->work_buffers[0] = (u8 *)(((u32)buffer + 31) & ~31);
    handle->work_buffers[1] = handle->work_buffers[0] + 0x400;
    handle->work_buffers[2] = handle->work_buffers[1] + 0x400;
    handle->work_buffers[3] = handle->work_buffers[2] + 0x400;
    handle->work = buffer;
    handle->work_size = buffer_size;
    handle->frame_number = -1;
    handle->active = 1;
    depth = fn_12_48C4();
    if (depth == 0) {
        fn_12_309C(0, 0, "E201281: SfxZHn: can't create.");
        fn_12_30E8(handle);
        return 0;
    }
    handle->depth = depth;
    alpha = fn_12_3570();
    if (alpha == 0) {
        fn_12_309C(0, 0, "E202011: SfxAHn: can't create.");
        fn_12_30E8(handle);
        return 0;
    }
    handle->alpha = alpha;
    lbl_12_bss_10.active_count++;
    return handle;
}
/* fzgx:end fn_12_3148 */

/* fzgx:begin fn_12_33BC */
void fn_12_33BC(SFXErrorCallback callback, void *object) {
    lbl_12_bss_10.error_callback = callback;
    lbl_12_bss_10.error_object = object;
}
/* fzgx:end fn_12_33BC */

/* fzgx:begin fn_12_33D0 */
void fn_12_33D0(void) {
    if (lbl_12_bss_8 > 0) {
        fn_12_4934();
        fn_12_35EC();
        fn_12_49F8();
        lbl_12_bss_8--;
    }
}
/* fzgx:end fn_12_33D0 */

/* fzgx:begin fn_12_341C */
void fn_12_341C(void) {
    if (lbl_12_bss_8 < 1) {
        lbl_12_bss_4B8 = lbl_12_rodata_448;
        memset(&lbl_12_bss_10, 0, sizeof(lbl_12_bss_10));
        lbl_12_bss_10.handle_count = 8;
        lbl_12_bss_10.ccir_fx = 1;
        fn_12_3D624(&lbl_12_bss_10);
        fn_12_4A18();
        fn_12_4938();
        fn_12_35F0();
        lbl_12_bss_C = 0;
        lbl_12_bss_8++;
    }
}
/* fzgx:end fn_12_341C */
