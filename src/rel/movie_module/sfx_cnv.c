#include "sofdec/sfx.h"
#include "sofdec/cft_ycc.h"

/* sfx_cnv.c (CRI SFX): converts decoded frames for the player. Every converter reads the composition
 * mode of the handle: 0x11 plain, 0x21 alpha in the lower half, 0x31 and 0x41 alpha from the luminance,
 * 0xF1 packed, 0x101 depth in the lower half, 0x1001 full range. */

extern int SFX_GetCompoType(SFXFrameInfo *frame, const char *tag);
void sfxcnv_CnvToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, u32 *output);
void sfxcnv_CnvToArgb8888Fmt1(SFXHandle *handle, SFXFrameInfo *frame, void *output);

static inline s32 sfxcnv_GetZFormat(s32 zbit)
{
    switch (zbit) {
    case 0x10:
        return 1;
    case 0x18:
        return 2;
    case 0x20:
        return 3;
    case 0:
    default:
        SFX_ReportError(0, 0, "E201313: sfxcnv_CnvZbitToCft : zbit is invalid.");
        return 0;
    }
}

static inline s32 sfxcnv_IsCnvUpHalf(SFXHandle *handle)
{
    switch (handle->composition_mode) {
    case 0x11:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x1001:
        return 0;
    case 0x21:
    case 0x101:
        return 1;
    default:
        SFX_ReportError( 0, 0, ("E201312: sfxcnv_IsCnvUpHalf : compo is invalid."));
        return 0;
    }
}

static inline void SFX_MakeTable(SFXHandle *handle, SFXFrameInfo *frame, s32 table_type)
{
    s32 cur = handle->table_type;
    s32 make_table = 1;
    s32 i;
    u8 *table;

    if (cur == 100) {
        make_table = 0;
    } else if (cur == table_type) {
        switch (table_type) {
        case 2:
            if (SFXA_NeedLuminanceUpdate(handle->alpha) != 1) {
                make_table = 0;
            }
            break;
        default:
            make_table = 0;
            break;
        }
    }

    if (make_table != 1) {
        return;
    }

    handle->table_type = table_type;
    switch (table_type) {
    case 2:
        SFXA_UpdateLuminanceTable(handle->alpha, frame->frame_number, (CFTArgbTable *)handle->work_buffers[0]);
        break;
    case 3:
        SFXA_MakeSplitLumaTable(handle->alpha, frame->frame_number, (CFTArgbTable *)handle->work_buffers[0]);
        break;
    case 0x16:
        CFT_MakeYcc422ColAdjTbl(handle->work_buffers[0]);
        break;
    case 0x15:
        CFT_MakeArgb8888ColAdjTbl(handle->work_buffers[0]);
        break;
    case 1:
        table = handle->work_buffers[0];
        for (i = 0; i <= 15; i++) {
            table[i] = 0;
        }
        for (i = 16; i <= 235; i++) {
            table[i] = 1.164f * (i - 16);
        }
        for (i = 236; i <= 255; i++) {
            table[i] = 255;
        }
        break;
    }
}

/* 1 when the fields of the picture are converted one at a time. */
static inline s32 sfxcnv_IsSplitField(SFXHandle *handle)
{
    s32 split;

    switch (SFX_GetFieldMode(handle)) {
    case -1:
        split = 0;
        if (SFX_SUD_IsSet(handle) == 1 && SFX_GetTypeDivField(handle) == 1 && SFX_GetDivFieldDisabled(handle) == 0) {
            split = 1;
        }
        break;
    case 0:
        split = 0;
        break;
    case 1:
        split = 1;
        break;
    default:
        split = 0;
        break;
    }
    return split;
}

/* The luminance and colour planes of a frame stored in macroblock order. */
typedef struct SFXMacroblockFrame {
    void *pixels;
    s32 width;
    s32 height;
} SFXMacroblockFrame;

static inline void sfxcnv_CnvNormalYcc420plnToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output, s32 use_table)
{
    CFTYcc420Planar source;
    CFTArgb8888Output destination;
    const CFTArgbTable *table;
    s32 err;

    source.y = frame->y.pixels;
    source.cb = frame->cb.pixels;
    source.cr = frame->cr.pixels;
    source.y_stride = frame->y.width;
    source.cb_stride = frame->cb.width;
    source.cr_stride = frame->cr.width;

    destination.plane.pixels = output;
    destination.plane.width = frame->frame_width;
    if (sfxcnv_IsCnvUpHalf(handle) == 1) {
        destination.plane.height = frame->frame_height / 2;
    } else {
        destination.plane.height = frame->frame_height;
    }

    if (handle->output_pitch == 0) {
        destination.plane.pitch = frame->y.width * 4;
    } else {
        destination.plane.pitch = handle->output_pitch;
    }

    err = 0;
    if (use_table == 1) {
        table = (const CFTArgbTable *)handle->work_buffers[0];
    } else {
        table = 0;
    }

    if (frame->chroma_position_h == 1) {
        if (table != 0) {
            if (err != 1) {
                CFT_Ycc420plnToArgb8888Tbl(&source, &destination, table);
            }
        } else {
            if (err != 1) {
                CFT_Ycc420plnToArgb8888(&source, &destination);
            }
        }
    } else {
        if (table != 0) {
            if (err != 1) {
                CFT_Ycc420plnToArgb8888Tbl(&source, &destination, table);
            }
        } else {
            if (err != 1) {
                CFT_Ycc420plnToArgb8888(&source, &destination);
            }
        }
    }
}

void SFX_CnvFrmArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output);
void sfxcnv_CnvAlphaYcc420plnToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output);
void sfxcnv_CnvFrmYUV422Field(SFXHandle *handle, SFXFrameInfo *frame, void *output);
void sfxcnv_CnvFrmYUV422(SFXHandle *handle, SFXFrameInfo *frame, void *output);
void sfxcnv_CnvToYuv422(SFXHandle *handle, SFXFrameInfo *frame, void *output);
void sfxcnv_CnvNormalYcc420plnToYuv422(SFXHandle *handle, SFXFrameInfo *frame, void *output, s32 use_table);
void sfxcnv_CnvFrmZcmn(SFXHandle *handle, SFXFrameInfo *frame, s32 zbit, void *output);
void sfxcnv_CnvZbitToCftFmt3(SFXHandle *handle, SFXFrameInfo *frame, s32 zbit, void *output);
void sfxcnv_CnvZbitToCftFmt2(SFXHandle *handle, SFXFrameInfo *frame, s32 zbit, void *output);

void SFX_CnvFrmARGB8888(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    SFX_CnvFrmArgb8888(handle, frame, output);
}

void SFX_CnvFrmArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    CFTArgb8888Output destination;
    CFTTiledFrame source;
    s32 format = frame->format;

    if (handle->composition_mode == 0) {
        handle->composition_mode = SFX_GetCompoType(frame, "COMPO");
    }

    switch (format) {
    case 3:
        sfxcnv_CnvToArgb8888(handle, frame, output);
        break;
    case 1:
        sfxcnv_CnvToArgb8888Fmt1(handle, frame, output);
        break;
    case 2:
        switch (handle->composition_mode) {
        case 0x11:
            break;
        case 0x21:
            source.pixels = frame->y.pixels;
            source.width = frame->frame_width;
            source.height = frame->frame_height;
            destination.plane.pixels = output;
            destination.plane.width = frame->frame_width;
            destination.plane.height = frame->frame_height;
            CFTFX_NoopD(&source, &destination);
            break;
        case 0x31:
        case 0x41:
        case 0xF1:
        case 0x101:
        case 0x1001:
        default:
            SFX_ReportError(handle, frame, "E201182: CnvToArgb8888 : compo is not support.");
            break;
        }
        break;
    default:
        SFX_ReportError(handle, frame, "E201181: SFX_CnvFrmArgb8888 : frmfmt is not support.");
        break;
    }
}

void sfxcnv_CnvToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, u32 *output)
{
    switch (handle->composition_mode) {
    case 0x11:
        if (SFX_GetColAdj( handle) != 1) {
            sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 0);
            break;
        }
        SFX_MakeTable(handle, frame, 0x15);
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 1);
        break;
    case 0x101:
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 0);
        break;
    case 0xF1:
        CFTFX_Ycc420plnToAcbycr8888(frame->y.pixels, output, frame->y.width, frame->y.height);
        break;
    case 0x21:
        SFX_MakeTable(handle, frame, 1);
        sfxcnv_CnvAlphaYcc420plnToArgb8888(handle, frame, output);
        break;
    case 0x31:
        SFX_MakeTable(handle, frame, 2);
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 1);
        break;
    case 0x41:
        SFX_MakeTable(handle, frame, 3);
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 1);
        break;
    case 0x1001:
        SFX_MakeTable(handle, frame, 0x15);
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 1);
        break;
    default:
        SFX_ReportError(handle, frame, "E201182: CnvToArgb8888 : compo is not support.");
        break;
    }
}

// 0x00001F84..0x000023CC

/* The first half is the normal conversion without a table, the second half converts the alpha plane. */
void sfxcnv_CnvAlphaYcc420plnToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    CFTYcc420Planar second_source;
    CFTArgb8888Output second_destination;
    s32 half;
    s32 quarter;

    sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 0);

    half = (frame->y.width * frame->y.height) / 2;
    quarter = half;
    quarter /= 2;
    second_source.y = (const u8 *)frame->y.pixels + half;
    second_source.cb = (const u8 *)frame->cb.pixels + quarter;
    second_source.cr = (const u8 *)frame->cr.pixels + quarter;
    second_source.y_stride = frame->y.width;
    second_source.cb_stride = frame->cb.width;
    second_source.cr_stride = frame->cr.width;

    second_destination.plane.pixels = output;
    second_destination.plane.width = frame->frame_width;
    second_destination.plane.height = frame->frame_height / 2;
    if (!(handle->output_pitch)) {
        second_destination.plane.pitch = frame->y.width * 4;
    }
    else {
        second_destination.plane.pitch = handle->output_pitch;
    }

    if (((s32)SFX_GetCcirFx()) == 1) {
        CFTFX_YToArgb8888AlphaTbl(&second_source, &second_destination, handle->work_buffers[0]);
    }
    else {
        CFTFX_YToArgb8888Alpha(&second_source, &second_destination);
    }
}

static inline void sfxcnv_CnvMbYcc420ToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output, s32 use_table)
{
    SFXMacroblockFrame source;
    CFTArgb8888Output destination;

    source.pixels = frame->y.pixels;
    source.width = frame->frame_width;
    source.height = frame->frame_height;

    destination.plane.pixels = output;
    destination.plane.width = frame->frame_width;
    if (sfxcnv_IsCnvUpHalf(handle) == 1) {
        destination.plane.height = frame->frame_height / 2;
    } else {
        destination.plane.height = frame->frame_height;
    }

    if (handle->output_pitch == 0) {
        destination.plane.pitch = frame->y.width * 4;
    } else {
        destination.plane.pitch = handle->output_pitch;
    }

    if (use_table == 1) {
        CFTFX_NoopC(&source, &destination, handle->work_buffers[0]);
    } else {
        CFTFX_NoopF(&source, &destination);
    }
}

static inline void sfxcnv_CnvMbYcc420FieldToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    SFXMacroblockFrame source;
    CFTArgb8888Output destination;

    source.pixels = frame->y.pixels;
    source.width = frame->frame_width;
    source.height = frame->frame_height;
    destination.plane.pixels = output;
    destination.plane.width = frame->frame_width;
    destination.plane.height = frame->frame_height / 2;
    if (handle->output_pitch == 0) {
        destination.plane.pitch = frame->y.width * 4;
    } else {
        destination.plane.pitch = handle->output_pitch;
    }
    CFTFX_NoopF(&source, &destination);

    source.pixels = frame->y.pixels;
    source.width = frame->frame_width;
    source.height = frame->frame_height;
    destination.plane.pixels = output;
    destination.plane.width = frame->frame_width;
    destination.plane.height = frame->frame_height;
    if (handle->output_pitch == 0) {
        destination.plane.pitch = frame->y.width * 4;
    } else {
        destination.plane.pitch = handle->output_pitch;
    }
    CFTFX_NoopE(&source, &destination, handle->work_buffers[0]);
}

void sfxcnv_CnvToArgb8888Fmt1(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    switch (handle->composition_mode) {
    case 0x11:
        if (SFX_GetColAdj(handle) != 1) {
            sfxcnv_CnvMbYcc420ToArgb8888(handle, frame, output, 0);
            break;
        }
        SFX_MakeTable(handle, frame, 0x15);
        sfxcnv_CnvMbYcc420ToArgb8888(handle, frame, output, 1);
        break;
    case 0x1001:
        SFX_MakeTable(handle, frame, 0x15);
        sfxcnv_CnvMbYcc420ToArgb8888(handle, frame, output, 1);
        break;
    case 0x31:
        SFX_MakeTable(handle, frame, 2);
        sfxcnv_CnvMbYcc420ToArgb8888(handle, frame, output, 1);
        break;
    case 0x41:
        SFX_MakeTable(handle, frame, 3);
        sfxcnv_CnvMbYcc420ToArgb8888(handle, frame, output, 1);
        break;
    case 0x21:
        SFX_MakeTable(handle, frame, 1);
        sfxcnv_CnvMbYcc420FieldToArgb8888(handle, frame, output);
        break;
    case 0xF1:
    case 0x101:
    default:
        SFX_ReportError(handle, frame, "E201182: CnvToArgb8888 : compo is not support.");
        break;
    }
}

void SFX_CnvFrmYUV422(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    if (SFX_GetStatus() == 0 && sfxcnv_IsSplitField(handle) == 1) {
        sfxcnv_CnvFrmYUV422Field(handle, frame, output);
    } else {
        sfxcnv_CnvFrmYUV422(handle, frame, output);
    }
}

/* Converts the upper half of the frame, then the lower half into the output's next line. */
void sfxcnv_CnvFrmYUV422Field(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    s32 pitch;
    s32 output_height;
    s32 half;
    s32 height = frame->frame_height;

    SFX_GetOutBufSize(handle, &pitch, &output_height);
    frame->frame_height /= 2;
    half = height / 2;
    SFX_SetPlaneHeights(frame, half);
    sfxcnv_CnvFrmYUV422(handle, frame, output);
    SFX_SetPlaneHeights(frame, height);
    SFX_SkipPlaneLines(frame, half);
    sfxcnv_CnvFrmYUV422(handle, frame, (u8 *)output + pitch * 2);
}

void SFX_CnvFrmMbARGB8888(void) {
    SFX_ReportError(0, 0, "E212172: SFX_CnvFrmMbARGB8888 : frmfmt is not support.");
}

/* Dead-stripped CRI Sofdec SFX macroblock functions whose literals remain in retail .rodata 0x2F0..0x3E0 */
void SFX_CnvFrmARGB8888Mb(void) {
    SFX_ReportError(0, 0, "E212182: CnvToArgb8888mb : compo is not support.");
    SFX_ReportError(0, 0, "E212173: sfxcnv_CnvFrmYcc420mbToArgb8888mb() : compo is not support.");
    SFX_ReportError(0, 0, "E212171: SFX_CnvFrmARGB8888Mb : function is not support.");
}

void sfxcnv_CnvFrmYUV422(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    s32 format = frame->format;

    if (handle->composition_mode == 0) {
        handle->composition_mode = SFX_GetCompoType(frame, "COMPO");
    }
    switch (format) {
    case 3:
        sfxcnv_CnvToYuv422(handle, frame, output);
        break;
    case 2:
    default:
        SFX_ReportError(handle, frame, "E201183: SFX_CnvFrmYUV422 : frmfmt is not support.");
        break;
    }
}

void sfxcnv_CnvToYuv422(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    switch (handle->composition_mode) {
    case 0x11:
        if (SFX_GetColAdj(handle) != 1) {
            sfxcnv_CnvNormalYcc420plnToYuv422(handle, frame, output, 0);
            break;
        }
        SFX_MakeTable(handle, frame, 0x16);
        sfxcnv_CnvNormalYcc420plnToYuv422(handle, frame, output, 1);
        break;
    case 0x101:
        sfxcnv_CnvNormalYcc420plnToYuv422(handle, frame, output, 0);
        break;
    case 0x1001:
        SFX_MakeTable(handle, frame, 0x15);
        sfxcnv_CnvNormalYcc420plnToYuv422(handle, frame, output, 1);
        break;
    case 0x41:
    case 0xF1:
    case 0x21:
    case 0x31:
    default:
        SFX_ReportError(handle, frame, "E201182: CnvToYuv422 : compo is not support.");
        break;
    }
}

void sfxcnv_CnvNormalYcc420plnToYuv422(SFXHandle *handle, SFXFrameInfo *frame, void *output, s32 use_table)
{
    CFTYcc420Planar source;
    CFTYcc422Output destination;
    s32 err = 0;

    source.y = frame->y.pixels;
    source.cb = frame->cb.pixels;
    source.cr = frame->cr.pixels;
    source.y_stride = frame->y.width;
    source.cb_stride = frame->cb.width;
    source.cr_stride = frame->cr.width;
    destination.pixels = output;
    destination.width = frame->frame_width;
    if (sfxcnv_IsCnvUpHalf(handle) == 1) {
        destination.height = frame->frame_height / 2;
    } else {
        destination.height = frame->frame_height;
    }
    if (handle->output_pitch == 0) {
        destination.buffer_width = frame->y.width;
    } else {
        destination.buffer_width = handle->output_pitch;
    }
    if (handle->output_height == 0) {
        destination.buffer_height = frame->y.height;
    } else {
        destination.buffer_height = handle->output_height;
    }
    if (sfxcnv_IsSplitField(handle) == 1) {
        destination.line_step = 2;
    } else {
        destination.line_step = 1;
    }

    if (use_table == 1) {
        u32 *table = (u32 *)handle->work_buffers[0];

        if (err != 1) {
            CFT_Ycc420plnToYcc422Tbl(&source, &destination, table);
        }
    } else {
        if (err != 1) {
            CFT_Ycc420plnToYcc422(&source, &destination);
        }
    }
}

static inline void sfxcnv_CnvToY84C44(SFXHandle *handle, SFXFrameInfo *frame, void *luma, u32 *chroma)
{
    CFTYcc420Planar source;
    s32 width;
    s32 height;

    switch (handle->composition_mode) {
    case 0x11:
    case 0x101:
        source.y = frame->y.pixels;
        source.cb = frame->cb.pixels;
        source.cr = frame->cr.pixels;
        source.y_stride = frame->y.width;
        source.cb_stride = frame->cb.width;
        source.cr_stride = frame->cr.width;
        width = (handle->output_pitch == 0) ? frame->y.width : handle->output_pitch;
        height = handle->output_height;
        if (height == 0) {
            height = frame->y.height;
        }
        if (sfxcnv_IsCnvUpHalf(handle) == 1) {
            height /= 2;
        }
        CFT_Ycc420plnToY84C44(&source, luma, chroma, width, height);
        break;
    case 0x21:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x1001:
    default:
        SFX_ReportError(handle, frame, "E201192: CnvToY84C44 : compo is not support.");
        break;
    }
}

void SFX_CnvFrmY84C44(SFXHandle *handle, SFXFrameInfo *frame, void *luma, u32 *chroma)
{
    s32 format = frame->format;

    if (handle->composition_mode == 0) {
        handle->composition_mode = SFX_GetCompoType(frame, "COMPO");
    }

    switch (format) {
    case 3:
        sfxcnv_CnvToY84C44(handle, frame, luma, chroma);
        break;
    case 1:
    case 2:
    default:
        SFX_ReportError(handle, frame, "E201193: SFX_CnvFrmY84C44 : frmfmt is not support.");
        break;
    }
}

void SFX_CnvFrmZ16(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    sfxcnv_CnvFrmZcmn(handle, frame, 16, output);
}

void SFX_CnvFrmZ32(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    sfxcnv_CnvFrmZcmn(handle, frame, 32, output);
}

void sfxcnv_CnvFrmZcmn(SFXHandle *handle, SFXFrameInfo *frame, s32 zbit, void *output)
{
    if (handle->composition_mode == 0) {
        handle->composition_mode = SFX_GetCompoType(frame, "COMPO");
    }

    if (SFXZ_IsZclipSet(handle->depth) != 1) {
        SFX_ReportError(handle, frame, "E201315: sfxcnv_CnvFrmZcmn : zclip is not set.");
        return;
    }

    switch (frame->format) {
    case 3:
        sfxcnv_CnvZbitToCftFmt3(handle, frame, zbit, output);
        break;
    case 2:
        sfxcnv_CnvZbitToCftFmt2(handle, frame, zbit, output);
        break;
    case 1:
    default:
        SFX_ReportError(handle, frame, "E201191: SFX_CnvFrmZcmn : frmfmt is not support.");
        break;
    }
}

void sfxcnv_CnvZbitToCftFmt3(SFXHandle *handle, SFXFrameInfo *frame, s32 zbit, void *output)
{
    CFTYcc420Planar source;
    CFTZOutput destination;
    s32 half;
    s32 pitch;
    s32 height;
    s32 make_table;

    /* the depth picture is the lower half of the frame */
    half = (frame->y.width * frame->y.height) / 2;
    source.y = (const u8 *)frame->y.pixels + half;
    source.cb = (const u8 *)frame->cb.pixels + half / 2;
    source.cr = (const u8 *)frame->cr.pixels + half / 2;
    source.y_stride = frame->y.width;
    source.cb_stride = frame->cb.width;
    source.cr_stride = frame->cr.width;
    source.reserved_18 = 0;

    if (handle->output_pitch == 0) {
        pitch = frame->y.width;
    } else {
        pitch = handle->output_pitch;
    }
    if (handle->output_height == 0) {
        height = frame->y.height / 2;
    } else {
        height = handle->output_height;
    }

    destination.z_format = sfxcnv_GetZFormat(zbit);
    destination.pixels = output;
    destination.pitch = pitch;
    destination.height = height;
    destination.image_width = frame->y.width;
    destination.image_height = frame->y.height / 2;

    switch (zbit) {
    case 0x10:
        make_table = (handle->table_type != 100);
        if (make_table == 1) {
            handle->table_type = 11;
            SFXZ_MakeZ16Table(handle->depth, frame->frame_number, (u16 *)handle->work_buffers[0]);
        }
        CFTFX_NoopA(&source, &destination, handle->work_buffers[0]);
        break;
    case 0x20:
        make_table = (handle->table_type != 100);
        if (make_table == 1) {
            handle->table_type = 13;
            SFXZ_MakeZ32Table(handle->depth, frame->frame_number, (u32 *)handle->work_buffers[0]);
        }
        CFTFX_Ycc420plnToZ32(&source, &destination, (u32 *)handle->work_buffers[0]);
        break;
    }
}

void sfxcnv_CnvZbitToCftFmt2(SFXHandle *handle, SFXFrameInfo *frame, s32 zbit, void *output)
{
    CFTTiledFrame source;
    CFTZOutput destination;
    s32 pitch;
    s32 height;
    s32 make_table;

    source.pixels = frame->y.pixels;
    source.width = frame->y.width;
    source.height = frame->y.height;
    source.block_size = 0x40;

    if (handle->output_pitch == 0) {
        pitch = frame->y.width;
    } else {
        pitch = handle->output_pitch;
    }
    if (handle->output_height == 0) {
        height = frame->y.height / 2;
    } else {
        height = handle->output_height;
    }

    destination.z_format = sfxcnv_GetZFormat(zbit);
    destination.pixels = output;
    destination.pitch = pitch;
    destination.height = height;
    destination.image_width = frame->y.width;
    destination.image_height = frame->y.height / 2;

    switch (zbit) {
    case 0x10:
        break;
    case 0x20:
        make_table = (handle->table_type != 100);
        if (make_table == 1) {
            handle->table_type = 13;
            SFXZ_MakeZ32Table(handle->depth, frame->frame_number, (u32 *)handle->work_buffers[0]);
        }
        CFTFX_NoopB(&source, &destination, handle->work_buffers[0]);
        break;
    }
}

void sfxcnv_MakeTable(void) {
    SFX_ReportError(0, 0, "E201311: sfxcnv_MakeTable : compo is not support.");
}

f32 SFX_MakeTblZ16(s32 value) {
    SFX_ReportError(0, 0, "E202282: SFX_MakeTblZ16 : zclip is not set.");
    return 1.164f * (f32)value;
}

void SFX_MakeTblZ32(void) {
    SFX_ReportError(0, 0, "E202281: SFX_MakeTblZ32 : zclip is not set.");
}

/* Dead-stripped CRI Sofdec SFX library functions whose literals remain in retail .rodata 0x60..0x194 */
void SFX_CnvFrmRgb888(void) {
    SFX_ReportError(0, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
    SFX_ReportError(0, 0, "E301282: CnvToRgb888 : compo is not support.");
    SFX_ReportError(0, 0, "COMPO");
    SFX_ReportError(0, 0, "E301281: SFX_CnvFrmRgb888 : frmfmt is not support.");
}
