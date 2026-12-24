#include "sofdec/sfx.h"
#include "sofdec/sj.h"

/* sfx_set.c (CRI SFX): the settings of a handle. */

/* The two SFX tag strings share this TU's read-only pool. */
const char sfx_str_sfxz_tag[] __attribute__((aligned(8))) = "SFXZ";
const char sfx_str_sfxinfe_tag[] __attribute__((aligned(8))) = "SFXINFE";

unsigned char *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator, SJCK *result);

void SFX_SetCompoMode(SFXHandle *handle, s32 mode) {
    handle->composition_mode = mode;
}

s32 SFX_GetCompoMode(SFXHandle *handle) {
    return handle->composition_mode;
}

void SFX_SetOutBufSize(SFXHandle *handle, s32 pitch, s32 height) {
    handle->output_pitch = pitch;
    handle->output_height = height;
}

void SFX_GetOutBufSize(SFXHandle *handle, s32 *pitch, s32 *height) {
    *pitch = handle->output_pitch;
    *height = handle->output_height;
}

void SFX_SetTagInf(SFXHandle *handle, void *data, s32 size) {
    SFXZObject *depth = handle->depth;
    SJCK source;
    SJCK found;

    handle->tag_data = data;
    handle->tag_size = size;
    source.data = data;
    source.len = size;
    if (SJ_SearchTag(&source, sfx_str_sfxz_tag, sfx_str_sfxinfe_tag, &found) == 0) {
        SFXZ_ParseTagInfo(depth, 0, 0);
    } else {
        SFXZ_ParseTagInfo(depth, found.data, found.len);
    }
    handle->tag_info_set = 1;
}

void SFX_GetTagInf(SFXHandle *handle, void **data, s32 *size) {
    if (handle->tag_info_set != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    *data = handle->tag_data;
    *size = handle->tag_size;
}

void SFX_SetZclip(SFXHandle *handle, f32 near_clip, f32 far_clip) {
    SFXZ_SetZclip(handle->depth, near_clip, far_clip);
}

void SFX_GetZclip(SFXHandle *handle, f32 *near_clip, f32 *far_clip) {
    SFXZ_GetZclip(handle->depth, near_clip, far_clip);
}

void SFX_SetLuminance(SFXHandle *handle, s32 low, s32 high, s32 reverse) {
    SFXA_SetLuminance(handle->alpha, low, high, reverse);
}

void SFX_GetLuminance(SFXHandle *handle, s32 *low, s32 *high, s32 *reverse) {
    SFXA_GetLuminance(handle->alpha, low, high, reverse);
}

void SFX_SetColAdj(SFXHandle *handle, s32 adjustment) {
    handle->color_adjustment = adjustment;
}

s32 SFX_GetColAdj(SFXHandle *handle) {
    return handle->color_adjustment;
}

s32 SFX_GetFieldMode(SFXHandle *handle) {
    return handle->split_fields;
}

s32 SFX_GetDivFieldDisabled(SFXHandle *handle) {
    return handle->div_field_disabled;
}

static inline void sfx_SkipLines(SFXPlaneBuffer *plane, s32 lines) {
    u8 *pixels = plane->pixels;
    s32 width = plane->width;
    s32 height = plane->height;

    plane->pixels = pixels + lines * width;
    plane->height = height - lines;
}

void SFX_SkipPlaneLines(SFXFrameInfo *frame, s32 height) {
    s32 lines = height / 2 * 2;

    sfx_SkipLines(&frame->y, lines);
    sfx_SkipLines(&frame->cb, lines / 2);
    sfx_SkipLines(&frame->cr, lines / 2);
}

void SFX_SetPlaneHeights(SFXFrameInfo *frame, s32 height) {
    s32 lines = height / 2 * 2;
    s32 chroma_lines = lines / 2;

    frame->y.height = lines;
    frame->cb.height = chroma_lines;
    frame->cr.height = chroma_lines;
}
