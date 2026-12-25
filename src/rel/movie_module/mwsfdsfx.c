#include "sofdec/sj.h"
#include "sofdec/sfd_lib.h"
#include "sofdec/mwply.h"
#include "sofdec/sfx.h"
#include "sofdec/cft_ycc.h"
#include "msl/string.h"

/* mwsfdsfx.c (CRI MWPLY): frame conversion (SFX) and additional information of the player. The
 * library is compiled with deferred inlining, so this file is in the opposite order of the retail
 * code. The calls that retail does not keep are marked: their messages are in the retail .rodata of
 * this file, the conversion calls that they make are not recoverable. */

/* The kinds of values that the converters below take. MwsfdBufFmt is named in a message of this file; the other names are ours.
 * That they are enums is visible in the code: with int parameters MWSFSFX_CnvFrmInfToSfx gets other registers. */
typedef enum MwsfdBufFmt {
    MWSFD_BUFFMT_MACROBLOCK = 1,
    MWSFD_BUFFMT_2,
    MWSFD_BUFFMT_PLANE
} MwsfdBufFmt;

typedef enum MwsfdPicStruct {
    MWSFD_PICSTRUCT_TOP_FIELD = 1,
    MWSFD_PICSTRUCT_BOTTOM_FIELD,
    MWSFD_PICSTRUCT_FRAME
} MwsfdPicStruct;

typedef enum MwsfdChromaFmt {
    MWSFD_CHROMAFMT_420 = 1,
    MWSFD_CHROMAFMT_422,
    MWSFD_CHROMAFMT_444
} MwsfdChromaFmt;

typedef enum MwsfdChromaPos {
    MWSFD_CHROMAPOS_0,
    MWSFD_CHROMAPOS_1
} MwsfdChromaPos;

void MWSFSFX_CnvFrmInfToSfx(MwsPlayer *player, MwsFrame *frame, SFXFrameInfo *output);
void mwsftag_GetAinfFromSj(MwsPlayer *player);
static int mwsfsfx_ConvBufFmt(MwsfdBufFmt format);
static int mwsfsfx_ConvPicStruct(MwsfdPicStruct structure);
static int mwsfsfx_ConvChromaFmt(MwsfdChromaFmt format);
static int mwsfsfx_ConvChromaPos(MwsfdChromaPos position);
static void mwsftag_SetSfxTag(MwsPlayer *player);

/* MWSFSFX_Init */
void mwsfsfx_SfxErrCbFn(void *object, const char *message);
void MWSFSFX_Init(void) {
    SFX_Init();
    SFX_SetErrFn(mwsfsfx_SfxErrCbFn, 0);
}

void mwsfsfx_SfxErrCbFn(void *object, const char *message) {
    MWSFSVM_Error(message);
}

void MWSFSFX_Finish(void) {
    SFX_Finish();
}

int MWSFSFX_CalcHnWorkSiz(int width, int height) {
    return 0x301F;
}

SFXHandle *MWSFSFX_Create(void *buffer, int size, int width, int height) {
    return SFX_Create(buffer, size);
}

void MWSFSFX_Destroy(SFXHandle *sfx) {
    SFX_Destroy(sfx);
}

static inline void mwsfsfx_SetPln(SFXPlaneBuffer *plane, void *pixels, int width, int height) {
    plane->pixels = pixels;
    plane->width = width;
    plane->height = height;
}

void MWSFSFX_CnvFrmInfToSfx(MwsPlayer *player, MwsFrame *frame, SFXFrameInfo *output) {
    s32 tag_size;
    void *tag_data;
    MwsYccPlane plane;
    int width;
    int height;
    void *pixels;
    int chroma_pitch;

    output->format = mwsfsfx_ConvBufFmt(frame->buffer_format);
    width = frame->width;
    height = frame->height;
    output->frame_width = width;
    output->frame_height = height;
    if (frame->buffer_format != MWSFD_BUFFMT_PLANE) {
        pixels = frame->buffer;
        mwsfsfx_SetPln(&output->y, pixels, width, height);
    } else {
        mwPlyCalcYccPlaneFromBuf(frame->buffer, width, height, &plane);
        pixels = plane.y;
        mwsfsfx_SetPln(&output->y, pixels, plane.y_pitch, height);
        pixels = plane.cb;
        chroma_pitch = plane.cb_pitch;
        mwsfsfx_SetPln(&output->cb, pixels, chroma_pitch, height);
        pixels = plane.cr;
        chroma_pitch = plane.cr_pitch;
        mwsfsfx_SetPln(&output->cr, pixels, chroma_pitch, height);
    }
    output->frame_number = frame->movie_frame_number;
    SFX_GetTagInf(player->sfx, &tag_data, &tag_size);
    output->tag_data = tag_data;
    output->tag_size = tag_size;
    output->cleared_word_a = 0;
    output->cleared_word_b = 0;
    output->picture_structure = mwsfsfx_ConvPicStruct(player->frame_structure);
    output->chroma_format = mwsfsfx_ConvChromaFmt(player->chroma_format);
    output->progressive_frame = player->progressive_frame;
    output->copied_word_a = player->copied_word_48;
    output->copied_word_b = player->copied_word_4C;
    output->chroma_position_h = mwsfsfx_ConvChromaPos(player->chroma_position_h);
    output->chroma_position_v = mwsfsfx_ConvChromaPos(player->chroma_position_v);
}

static int mwsfsfx_ConvBufFmt(MwsfdBufFmt format) {
    int result;

    switch (format) {
    case MWSFD_BUFFMT_MACROBLOCK:
        result = 1;
        break;
    case MWSFD_BUFFMT_2:
        result = 2;
        break;
    case MWSFD_BUFFMT_PLANE:
        result = 3;
        break;
    default:
        MWSFSVM_Error("E201184 : MwsfdBufFmt value is invalid.");
        result = 3;
        break;
    }
    return result;
}

static int mwsfsfx_ConvPicStruct(MwsfdPicStruct structure) {
    int result = 3;

    switch (structure) {
    case MWSFD_PICSTRUCT_TOP_FIELD:
        result = 1;
        break;
    case MWSFD_PICSTRUCT_BOTTOM_FIELD:
        result = 2;
        break;
    case MWSFD_PICSTRUCT_FRAME:
        result = 3;
        break;
    default:
        MWSFSVM_Error("E301272 : picture_structure is invalid.");
        break;
    }
    return result;
}

static int mwsfsfx_ConvChromaFmt(MwsfdChromaFmt format) {
    int result = 1;

    switch (format) {
    case MWSFD_CHROMAFMT_420:
        result = 1;
        break;
    case MWSFD_CHROMAFMT_422:
        result = 2;
        break;
    case MWSFD_CHROMAFMT_444:
        result = 3;
        break;
    default:
        MWSFSVM_Error("E301273 : chroma_format is invalid.");
        break;
    }
    return result;
}

static int mwsfsfx_ConvChromaPos(MwsfdChromaPos position) {
    int result = 1;

    switch (position) {
    case MWSFD_CHROMAPOS_0:
        result = 0;
        break;
    case MWSFD_CHROMAPOS_1:
        result = 1;
        break;
    default:
        MWSFSVM_Error("E301274 : chromapos is invalid.");
        break;
    }
    return result;
}

void mwPlyFxCnvFrmARGB8888(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;
    SFXHandle *sfx;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E201195: mwPlyFxCnvFrmARGB8888: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E201196: mwPlyFxCnvFrmARGB8888: getfrm is failed.");
        return;
    }
    sfx = player->sfx;
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
    SFX_CnvFrmARGB8888(sfx, &info, output);
}

void mwPlyFxCnvFrmYUV422(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;
    SFXHandle *sfx;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E201197: mwPlyFxCnvFrmYUV422: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E201198: mwPlyFxCnvFrmYUV422: getfrm is failed.");
        return;
    }
    sfx = player->sfx;
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
    SFX_CnvFrmYUV422(sfx, &info, output);
}

/* mwPlyFxCnvFrmYUV422 to two planes */
void mwPlyFxCnvFrmY84C44(MwsPlayer *player, MwsFrame *frame, void *luma, void *chroma) {
    SFXFrameInfo info;
    SFXHandle *sfx;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E201199: mwPlyFxCnvFrmYUV422: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E2011910: mwPlyFxCnvFrmYUV422: getfrm is failed.");
        return;
    }
    sfx = player->sfx;
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
    SFX_CnvFrmY84C44(sfx, &info, luma, chroma);
}

/* Not in the retail code. */
void mwPlyFxCnvFrmMbARGB8888(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E212176: mwPlyFxCnvFrmMbARGB8888: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E212177: mwPlyFxCnvFrmMbARGB8888: getfrm is failed.");
        return;
    }
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
}

/* Not in the retail code. */
void mwPlyFxCnvFrmRGB888(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E301284: mwPlyFxCnvFrmRGB888: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E301285: mwPlyFxCnvFrmRGB888: getfrm is failed.");
        return;
    }
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
}

void mwPlyFxCnvFrmZ16(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;
    SFXHandle *sfx;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011911: mwPlyFxCnvFrmZ16: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E2011912: mwPlyFxCnvFrmZ16: getfrm is failed.");
        return;
    }
    sfx = player->sfx;
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
    SFX_CnvFrmZ16(sfx, &info, output);
}

void mwPlyFxCnvFrmZ32(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;
    SFXHandle *sfx;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011913: mwPlyFxCnvFrmZ32: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E2011914: mwPlyFxCnvFrmZ32: getfrm is failed.");
        return;
    }
    sfx = player->sfx;
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
    SFX_CnvFrmZ32(sfx, &info, output);
}

void mwPlyFxSetCompoMode(MwsPlayer *player, int mode) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E201214: mwPlyFxSetCompoMode: handle is invalid.");
        return;
    }
    if (player->additional_info_sj == 0 && mode == 0x101) {
        MWSFSVM_Error("E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation.");
        return;
    }
    if (player->additional_info_sj == 0 && mode == 0) {
        MWSFSVM_Error("E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation.");
        return;
    }
    SFX_SetCompoMode(player->sfx, mode);
}

void MWSFSFX_SetCompoMode(MwsPlayer *player, int mode) {
    SFX_SetCompoMode(player->sfx, mode);
}

int mwPlyFxGetCompoMode(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011915: mwPlyFxGetCompoMode: handle is invalid.");
        return 0;
    }
    return SFX_GetCompoMode(player->sfx);
}

void MWSFSFX_SetColAdj(MwsPlayer *player, int adjustment) {
    SFX_SetColAdj(player->sfx, adjustment);
}

void MWSFD_SetColAdj(MwsPlayer *player, int adjustment) {
    SFX_SetColAdj(player->sfx, adjustment);
}

void mwPlyFxSetOutBufSize(MwsPlayer *player, int width, int height) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011916: mwPlyFxSetOutBufSize: handle is invalid.");
        return;
    }
    SFX_SetOutBufSize(player->sfx, width, height);
}

void mwPlyFxGetOutBufSize(MwsPlayer *player, s32 *width, s32 *height) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011917: mwPlyFxGetOutBufSize: handle is invalid.");
        return;
    }
    SFX_GetOutBufSize(player->sfx, width, height);
}

/* Not in the retail code. */
void mwPlyFxSetOutZscale(MwsPlayer *player, float scale) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011918: mwPlyFxSetOutZscale: handle is invalid.");
        return;
    }
}

/* Not in the retail code. */
void mwPlyFxGetOutZscale(MwsPlayer *player, float *scale) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011919: mwPlyFxGetOutZscale: handle is invalid.");
        return;
    }
}

/* Not in the retail code. */
void mwPlyFxSetOutZoffset(MwsPlayer *player, float offset) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011920: mwPlyFxSetOutZoffset: handle is invalid.");
        return;
    }
}

/* Not in the retail code. */
void mwPlyFxGetOutZoffset(MwsPlayer *player, float *offset) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011921: mwPlyFxGetOutZoffset: handle is invalid.");
        return;
    }
}

int MWSFTAG_IsUseAinfSj(const MwsCreateParams *create) {
    if (create->composition_mode == 0 || create->composition_mode == 0x101) {
        return 1;
    }
    return 0;
}

SJ *MWSFTAG_CreateAinfSj(MwsPlayer *player) {
    SJ *sj;

    if (MWSFTAG_IsUseAinfSj(&player->create) == 0) {
        return 0;
    }
    sj = SJRBF_Create(player->additional_info_buffer, player->additional_info_buffer_size, 0);
    if (sj == 0) {
        MWSFSVM_Error("E201211 mwPlyCreate: can't create AddInfSJ");
        mwSfdDestroy(player);
        return 0;
    }
    return sj;
}

void MWSFTAG_DestroyAinfSj(MwsPlayer *player) {
    SJ *sj = player->additional_info_sj;

    if (sj != 0) {
        sj->interface->destroy(sj);
    }
}

int MWSFTAG_SetAinfSj(MwsPlayer *player) {
    int video_only;

    if (player->create.file_type == 2) {
        video_only = 1;
    } else {
        video_only = 0;
    }
    if (video_only == 1) {
        return 0;
    }
    if (player->additional_info_sj == 0) {
        return 0;
    }
    return SFD_SetUsrSj(player->sfd, 2, player->additional_info_sj, 0) != 0 ? -1 : 0;
}

void MWSFTAG_InitTagInf(MwsPlayer *player) {
    player->tag_state = 0;
    player->tag_data = 0;
    player->tag_size = 0;
    player->previous_concat_count = -1;
}

void MWSFTAG_ResetAinfSj(MwsPlayer *player) {
    SJ *sj = player->additional_info_sj;

    if (sj != 0) {
        sj->interface->reset(sj);
    }
}

void MWSFTAG_UpdateTagInf(MwsPlayer *player) {
    if (player->additional_info_sj != 0) {
        mwsftag_GetAinfFromSj(player);
        mwsftag_SetSfxTag(player);
    }
}

/* REVIEW NOTE: the written-out file type test is from the CC0 source of the same library in the MK Deception
 * decomp. MWCC never inlines a function of more than 30 statements by itself, and retail calls this one. */
void mwsftag_GetAinfFromSj(MwsPlayer *player) {
    SJCK source;
    SJCK result;
    SJCK consumed;
    SJ *sj = player->additional_info_sj;
    int num_data;
    int video_only;

    num_data = sj->interface->get_num_data(sj, 1);
    if (num_data == 0) {
        player->tag_data = 0;
        player->tag_size = 0;
        player->tag_state = 1;
        return;
    }
    source.data = player->additional_info_buffer;
    source.len = num_data;
    if (SJ_SearchTag(&source, "CRITAGS", "CRITAGE", &result) == 0) {
        player->tag_data = 0;
        player->tag_size = 0;
        player->tag_state = 1;
        return;
    }
    if (player->additional_info_copy != 0) {
        memcpy(player->additional_info_copy, result.data, result.len);
        player->tag_data = player->additional_info_copy;
        player->tag_size = result.len;
        player->tag_state = 1;
        sj->interface->get_chunk(sj, 1, 0x7FFFFFFF, &consumed);
        sj->interface->put_chunk(sj, 0, &consumed);
        sj->interface->reset(sj);
        return;
    }
    player->tag_data = result.data;
    player->tag_size = result.len;
    player->tag_state = 1;
    if (player->create.file_type == 2) {
        video_only = 1;
    } else {
        video_only = 0;
    }
    if (video_only != 1 && player->additional_info_sj != 0) {
        SFD_SetUsrSj(player->sfd, 2, 0, 0);
    }
}

/* Not in the retail code. */
void mwPlyAttachAddInfBuf(MwsPlayer *player, void *buffer, int size) {
    if (size < player->additional_info_buffer_size) {
        MWSFSVM_Error("W2121001 : mwPlyAttachAddInfBuf(): bufsize is short.");
    }
    player->additional_info_copy = buffer;
}

static void mwsftag_SetSfxTag(MwsPlayer *player) {
    SJCK source;
    SJCK result;
    SFXHandle *sfx;
    u8 *data;

    data = player->tag_data;
    sfx = player->sfx;
    if (data == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    source.data = data;
    source.len = player->tag_size;
    if (SJ_SearchTag(&source, "SFXINFS", "SFXINFE", &result) == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    SFX_SetTagInf(sfx, result.data, result.len);
}

void MWSFSFX_SetZclip(MwsPlayer *player, f32 near_clip, f32 far_clip) {
    SFX_SetZclip(player->sfx, near_clip, far_clip);
}

void MWSFSFX_GetZclip(MwsPlayer *player, f32 *near_clip, f32 *far_clip) {
    SFX_GetZclip(player->sfx, near_clip, far_clip);
}

void MWSFSFX_SetLuminance(MwsPlayer *player, int value_a, int value_b, int flag) {
    SFX_SetLuminance(player->sfx, value_a, value_b, flag == 1);
}

void MWSFSFX_GetLuminance(MwsPlayer *player, int *value_a, int *value_b, int *flag) {
    s32 a;
    s32 b;
    s32 f;

    SFX_GetLuminance(player->sfx, &a, &b, &f);
    if (f == 1) {
        *flag = 1;
    } else {
        *flag = 0;
    }
    *value_a = a;
    *value_b = b;
}

void MWSFSFX_SetPicUsrDat(MwsPlayer *player, const void *data, int size) {
    SFX_SetPicUsrDat(player->sfx, data, size);
}

int MWSFSFX_IsFrmCcs(MwsPlayer *player) {
    return SFX_GetTypeCcs(player->sfx);
}

int MWSFD_IsFrmDivField(MwsPlayer *player) {
    return SFX_GetTypeDivField(player->sfx);
}

/* Not in the retail code. */
void MWSFD_MakeTblZ16(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E202283: MWSFD_MakeTblZ16: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E202284: MWSFD_MakeTblZ16: getfrm is failed.");
        return;
    }
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
}

/* Not in the retail code. */
void MWSFD_MakeTblZ32(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E202285: MWSFD_MakeTblZ32: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E202286: MWSFD_MakeTblZ32: getfrm is failed.");
        return;
    }
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
}

/* Not in the retail code. */
void MWSFD_CnvFrmHighHalfARGB8888(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E211052: MWSFD_CnvFrmLowHalfARGB8888: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E211053: MWSFD_CnvFrmLowHalfARGB8888: getfrm is failed.");
        return;
    }
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
}

/* Not in the retail code. */
void MWSFD_CnvFrmLowHalfARGB8888(MwsPlayer *player, MwsFrame *frame, void *output) {
    SFXFrameInfo info;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E211054: MWSFD_CnvFrmLowHalfARGB8888: handle is invalid.");
        return;
    }
    if (frame->buffer == 0) {
        MWSFSVM_Error("E211055: MWSFD_CnvFrmLowHalfARGB8888: getfrm is failed.");
        return;
    }
    MWSFSFX_CnvFrmInfToSfx(player, frame, &info);
}
