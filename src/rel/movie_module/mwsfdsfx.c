#include "sofdec/mwply.h"
#include "msl/string.h"

/* mwsfdsfx.c (CRI MWPLY): frame conversion (SFX) and additional information of the player. The
 * library is compiled with deferred inlining, so this file is in the opposite order of the retail
 * code. The calls that retail does not keep are marked: their messages are in the retail .rodata of
 * this file, the conversion calls that they make are not recoverable.
 * Build setting: the file is compiled with -opt nopropagation (units.json), as the CC0 MK Deception
 * decompilation builds its copy of this CRI file (owner decision, 2026-12-14). */

typedef struct SFXPlane {
    void *pixels;
    int width;
    int height;
    int field_0C;
} SFXPlane;

typedef struct SFXFrameInfo {
    int format;
    SFXPlane y;
    SFXPlane cb;
    SFXPlane cr;
    SFXPlane plane_34;
    int frame_width;
    int frame_height;
    int table_source;
    void *tag_data;
    int tag_size;
    int field_58;
    int field_5C;
    int picture_structure;
    int chroma_format;
    int field_68;
    int field_6C;
    int field_70;
    int chroma_position_h;
    int chroma_position_v;
    u8 unknown_7C[0xC];
} SFXFrameInfo;

typedef struct MwsYccPlane {
    void *y;
    void *cb;
    void *cr;
    int y_pitch;
    int cb_pitch;
    int cr_pitch;
} MwsYccPlane;

extern u8 *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator, SJCK *result);
extern SJ *SJRBF_Create(void *buffer, int size, int extra_size);              /* SJRBF_Create */
extern void fn_12_750(SFXHandle *sfx, int adjustment);                       /* SFX_SetColAdj */
extern void fn_12_758(SFXHandle *sfx, int *value_a, int *value_b, int *flag);
extern void fn_12_77C(SFXHandle *sfx, int value_a, int value_b, int flag);
extern void fn_12_7A0(SFXHandle *sfx, f32 *near_clip, f32 *far_clip);
extern void fn_12_7C4(SFXHandle *sfx, f32 near_clip, f32 far_clip);
extern void fn_12_7E8(SFXHandle *sfx, void **data, int *size);               /* SFX_GetTagInf */
extern void fn_12_818(SFXHandle *sfx, void *data, int size);                 /* SFX_SetTagInf */
extern void fn_12_8B4(SFXHandle *sfx, int *width, int *height);              /* SFX_GetOutBufSize */
extern void fn_12_8C8(SFXHandle *sfx, int width, int height);                /* SFX_SetOutBufSize */
extern int fn_12_8D4(SFXHandle *sfx);                                        /* SFX_GetCompoMode */
extern void fn_12_8DC(SFXHandle *sfx, int mode);                             /* SFX_SetCompoMode */
extern void sfxcnv_CnvFrmZ32(SFXHandle *sfx, SFXFrameInfo *frame, void *output);    /* SFX_CnvFrmZ32 */
extern void sfxcnv_CnvFrmZ16(SFXHandle *sfx, SFXFrameInfo *frame, void *output);    /* SFX_CnvFrmZ16 */
extern void sfxcnv_CnvFrmY84C44(SFXHandle *sfx, SFXFrameInfo *frame, void *luma, void *chroma);
extern void sfxcnv_CnvFrmYUV422Dispatch(SFXHandle *sfx, SFXFrameInfo *frame, void *output);   /* SFX_CnvFrmYUV422 */
extern void sfxcnv_Cleanup(SFXHandle *sfx, SFXFrameInfo *frame, void *output);   /* SFX_CnvFrmARGB8888 */
extern void SFX_DestroyHandle(SFXHandle *sfx);                                      /* SFX_Destroy */
extern SFXHandle *SFX_CreateHandle(void *buffer, int size);                        /* SFX_Create */
extern void SFX_SetErrorCallback(void (*callback)(void *object, const char *message), void *object); /* SFX_SetErrFn */
extern void SFX_Finish(void);                                                /* SFX_Finish */
extern void SFX_Init(void);                                                /* SFX_Init */
extern int SFX_SUD_IsTypeC(SFXHandle *sfx);                                       /* SFX_GetTypeCcs */
extern int SFX_SUD_IsTypeD(SFXHandle *sfx);                                       /* SFX_GetTypeDivField */
extern void SFX_SUD_SetData(SFXHandle *sfx, const void *data, int size);          /* SFX_SetPicUsrDat */
extern int SFD_SetUsrSj(SfdHandle *sfd, int index, SJ *sj, int value);        /* SFD_SetUsrSj */
extern void mwPlyCalcYccPlaneFromBuf(void *buffer, int width, int height, MwsYccPlane *plane); /* mwPlyCalcYccPlane */

void MWSFSFX_CnvFrmInfToSfx(void *object, MwsFrame *frame, void *sfx_frame);
void mwsftag_GetAinfFromSj(MwsPlayer *player);
static int mwsfsfx_ConvBufFmt(int format);
static int mwsfsfx_ConvPicStruct(int structure);
static int mwsfsfx_ConvChromaFmt(int format);
static int mwsfsfx_ConvChromaPos(int position);
static void mwsftag_SetSfxTag(MwsPlayer *player);

/* MWSFSFX_Init */
void mwsfsfx_SfxErrCbFn(void *object, const char *message);
void MWSFSFX_Init(void) {
    SFX_Init();
    SFX_SetErrorCallback(mwsfsfx_SfxErrCbFn, 0);
}

void mwsfsfx_SfxErrCbFn(void *object, const char *message) {
    MWSFSVM_Error(message);
}

void MWSFSFX_Finish(void) {
    SFX_Finish();
}

int MWSFSFX_CalcHnWorkSiz(void) {
    return 0x301F;
}

SFXHandle *MWSFSFX_Create(void *buffer, int size, int width, int height) {
    return SFX_CreateHandle(buffer, size);
}

void MWSFSFX_Destroy(SFXHandle *sfx) {
    SFX_DestroyHandle(sfx);
}

static inline void mwsfsfx_SetPln(SFXPlane *plane, void *pixels, int width, int height) {
    plane->pixels = pixels;
    plane->width = width;
    plane->height = height;
}

/* Why this file needs -opt nopropagation (units.json; measured with tools/capture/capture_native.py,
 * GC/1.3.2): with propagation on, 5 inlined-parameter vregs of MWSFSFX_CnvFrmInfToSfx fold into anonymous temps > v49,
 * raising @stringBase0's Pass-1 simplify degree from p1deg=23 to p1deg=32 (>= K=29), so it moves to Pass 2 and takes
 * r31 ahead of sfx_frame/object (45 words; same on GC/1.3..2.5). */
void MWSFSFX_CnvFrmInfToSfx(void *object, MwsFrame *frame, void *sfx_frame) {
    SFXFrameInfo *output = sfx_frame;
    MwsPlayer *player = object;
    int tag_size;
    void *tag_data;
    MwsYccPlane plane;
    int width;
    int height;

    output->format = mwsfsfx_ConvBufFmt(frame->structure);
    width = frame->width;
    height = frame->height;
    output->frame_width = width;
    output->frame_height = height;
    if (frame->structure != 3) {
        mwsfsfx_SetPln(&output->y, frame->buffer, width, height);
    } else {
        void *cb;
        int cb_pitch;

        mwPlyCalcYccPlaneFromBuf(frame->buffer, width, height, &plane);
        mwsfsfx_SetPln(&output->y, plane.y, plane.y_pitch, height);
        cb = plane.cb;
        cb_pitch = plane.cb_pitch;
        mwsfsfx_SetPln(&output->cb, cb, cb_pitch, height);
        mwsfsfx_SetPln(&output->cr, plane.cr, plane.cr_pitch, height);
    }
    output->table_source = frame->presentation_time;
    fn_12_7E8(player->sfx, &tag_data, &tag_size);
    output->tag_data = tag_data;
    output->tag_size = tag_size;
    output->field_58 = 0;
    output->field_5C = 0;
    output->picture_structure = mwsfsfx_ConvPicStruct(player->frame_structure);
    output->chroma_format = mwsfsfx_ConvChromaFmt(player->chroma_format);
    output->field_68 = player->frame_field_44;
    output->field_6C = player->frame_field_48;
    output->field_70 = player->frame_field_4C;
    output->chroma_position_h = mwsfsfx_ConvChromaPos(player->chroma_position_h);
    output->chroma_position_v = mwsfsfx_ConvChromaPos(player->chroma_position_v);
}

static int mwsfsfx_ConvBufFmt(int format) {
    int result;

    switch (format) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        MWSFSVM_Error("E201184 : MwsfdBufFmt value is invalid.");
        result = 3;
        break;
    }
    return result;
}

static int mwsfsfx_ConvPicStruct(int structure) {
    int result = 3;

    switch (structure) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        MWSFSVM_Error("E301272 : picture_structure is invalid.");
        break;
    }
    return result;
}

static int mwsfsfx_ConvChromaFmt(int format) {
    int result = 1;

    switch (format) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        MWSFSVM_Error("E301273 : chroma_format is invalid.");
        break;
    }
    return result;
}

static int mwsfsfx_ConvChromaPos(int position) {
    int result = 1;

    switch (position) {
    case 0:
        result = 0;
        break;
    case 1:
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
    sfxcnv_Cleanup(sfx, &info, output);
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
    sfxcnv_CnvFrmYUV422Dispatch(sfx, &info, output);
}

/* mwPlyFxCnvFrmYUV422 to two planes */
void mwPlyFxCnvFrmYUV422TwoPlane(MwsPlayer *player, MwsFrame *frame, void *luma, void *chroma) {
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
    sfxcnv_CnvFrmY84C44(sfx, &info, luma, chroma);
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
    sfxcnv_CnvFrmZ16(sfx, &info, output);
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
    sfxcnv_CnvFrmZ32(sfx, &info, output);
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
    fn_12_8DC(player->sfx, mode);
}

void MWSFSFX_SetCompoMode(MwsPlayer *player, int mode) {
    fn_12_8DC(player->sfx, mode);
}

int mwPlyFxGetCompoMode(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011915: mwPlyFxGetCompoMode: handle is invalid.");
        return 0;
    }
    return fn_12_8D4(player->sfx);
}

void MWSFSFX_SetColAdj(MwsPlayer *player, int adjustment) {
    fn_12_750(player->sfx, adjustment);
}

void MWSFD_SetColAdj(MwsPlayer *player, int adjustment) {
    fn_12_750(player->sfx, adjustment);
}

void mwPlyFxSetOutBufSize(MwsPlayer *player, int width, int height) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011916: mwPlyFxSetOutBufSize: handle is invalid.");
        return;
    }
    fn_12_8C8(player->sfx, width, height);
}

void mwPlyFxGetOutBufSize(MwsPlayer *player, int *width, int *height) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2011917: mwPlyFxGetOutBufSize: handle is invalid.");
        return;
    }
    fn_12_8B4(player->sfx, width, height);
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
    player->previous_picture_order = -1;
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
        fn_12_818(sfx, 0, 0);
        return;
    }
    source.data = data;
    source.len = player->tag_size;
    if (SJ_SearchTag(&source, "SFXINFS", "SFXINFE", &result) == 0) {
        fn_12_818(sfx, 0, 0);
        return;
    }
    fn_12_818(sfx, result.data, result.len);
}

void MWSFSFX_ResetSfxState(MwsPlayer *player, f32 near_clip, f32 far_clip) {
    fn_12_7C4(player->sfx, near_clip, far_clip);
}

void MWSFSFX_ClearSfxState(MwsPlayer *player, f32 *near_clip, f32 *far_clip) {
    fn_12_7A0(player->sfx, near_clip, far_clip);
}

void MWSFSFX_SetSfxParams(MwsPlayer *player, int value_a, int value_b, int flag) {
    fn_12_77C(player->sfx, value_a, value_b, flag == 1);
}

void MWSFSFX_GetSfxParams(MwsPlayer *player, int *value_a, int *value_b, int *flag) {
    int a;
    int b;
    int f;

    fn_12_758(player->sfx, &a, &b, &f);
    if (f == 1) {
        *flag = 1;
    } else {
        *flag = 0;
    }
    *value_a = a;
    *value_b = b;
}

void MWSFSFX_SetPicUsrDat(MwsPlayer *player, const void *data, int size) {
    SFX_SUD_SetData(player->sfx, data, size);
}

int MWSFSFX_IsFrmCcs(MwsPlayer *player) {
    return SFX_SUD_IsTypeC(player->sfx);
}

int MWSFD_IsFrmDivField(MwsPlayer *player) {
    return SFX_SUD_IsTypeD(player->sfx);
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
