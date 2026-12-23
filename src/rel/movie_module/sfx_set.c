#include "sofdec/sfx.h"
#include "sofdec/sj.h"

/* sfx_set.c (CRI SFX): the settings of a handle. */

/* The two SFX tag strings share this TU's read-only pool. */
const char lbl_12_rodata_50[] __attribute__((aligned(8))) = "SFXZ";
const char lbl_12_rodata_58[] __attribute__((aligned(8))) = "SFXINFE";

unsigned char *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator, SJCK *result);

void fn_12_68C(SFXFrameInfo *frame, s32 height) {
    s32 lines = height / 2 * 2;
    s32 chroma_lines = lines / 2;

    frame->y.height = lines;
    frame->cb.height = chroma_lines;
    frame->cr.height = chroma_lines;
}

static inline void sfx_SkipLines(SFXPlaneBuffer *plane, s32 lines) {
    u8 *pixels = plane->pixels;
    s32 width = plane->width;
    s32 height = plane->height;

    plane->pixels = pixels + lines * width;
    plane->height = height - lines;
}

void fn_12_6B8(SFXFrameInfo *frame, s32 height) {
    s32 lines = height / 2 * 2;

    sfx_SkipLines(&frame->y, lines);
    sfx_SkipLines(&frame->cb, lines / 2);
    sfx_SkipLines(&frame->cr, lines / 2);
}

s32 fn_12_738(SFXHandle *handle) {
    return handle->field_64;
}

s32 fn_12_740(SFXHandle *handle) {
    return handle->split_fields;
}

s32 fn_12_748(SFXHandle *handle) {
    return handle->color_adjustment;
}

void fn_12_750(SFXHandle *handle, s32 adjustment) {
    handle->color_adjustment = adjustment;
}

void fn_12_758(SFXHandle *handle, s32 *low, s32 *high, s32 *reverse) {
    SFXA_GetLuminance(handle->alpha, low, high, reverse);
}

void fn_12_77C(SFXHandle *handle, s32 low, s32 high, s32 reverse) {
    SFXA_SetLuminance(handle->alpha, low, high, reverse);
}

void fn_12_7A0(SFXHandle *handle, f32 *near_clip, f32 *far_clip) {
    SFXZ_GetClipRange(handle->depth, near_clip, far_clip);
}

void fn_12_7C4(SFXHandle *handle, f32 near_clip, f32 far_clip) {
    SFXZ_SetClipRange(handle->depth, near_clip, far_clip);
}

void fn_12_7E8(SFXHandle *handle, void **data, s32 *size) {
    if (handle->tag_info_set != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    *data = handle->tag_data;
    *size = handle->tag_size;
}

void fn_12_818(SFXHandle *handle, void *data, s32 size) {
    SFXZObject *depth = handle->depth;
    SJCK source;
    SJCK found;

    handle->tag_data = data;
    handle->tag_size = size;
    source.data = data;
    source.len = size;
    if (SJ_SearchTag(&source, lbl_12_rodata_50, lbl_12_rodata_58, &found) == 0) {
        SFXZ_ParseTagInfo(depth, 0, 0);
    } else {
        SFXZ_ParseTagInfo(depth, found.data, found.len);
    }
    handle->tag_info_set = 1;
}

void fn_12_8B4(SFXHandle *handle, s32 *pitch, s32 *height) {
    *pitch = handle->output_pitch;
    *height = handle->output_height;
}

void fn_12_8C8(SFXHandle *handle, s32 pitch, s32 height) {
    handle->output_pitch = pitch;
    handle->output_height = height;
}

s32 fn_12_8D4(SFXHandle *handle) {
    return handle->composition_mode;
}

void fn_12_8DC(SFXHandle *handle, s32 mode) {
    handle->composition_mode = mode;
}
