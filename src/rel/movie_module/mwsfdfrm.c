#include "sofdec/mwply.h"
#include "sofdec/cft_ycc.h"
#include "sofdec/sfd_mpv.h"
#include "msl/string.h"

/* mwsfdfrm.c (CRI MWPLY): decoded frames. The library is compiled with deferred inlining, so this
 * file is in the opposite order of the retail code. The call that retail does not keep is marked;
 * its message is in the retail .rodata of this file. */

typedef struct SFHHandle SFHHandle;

extern void SUD_SearchSudDat(const void *data, int size, void **result, int *result_size);   /* SUD_SearchSudDat */
extern void SFD_RelFrm(SfdHandle *sfd, SfdVideoFrameInfo *frame);                    /* SFD_RelFrm */
extern void SFD_GetFrm(SfdHandle *sfd, SfdVideoFrameInfo **frame);                   /* SFD_GetFrm */
extern int SFD_GetRawHeader(SfdHandle *sfd, void **data, u32 *size);
extern int SFD_GetFps(SfdHandle *sfd, int *frame_rate);                              /* SFD_GetFps */
extern SFHHandle *SFH_Create(const void *data, u32 size);                            /* SFH_Create */
extern void SFH_Destroy(SFHHandle *header);                                           /* SFH_Destroy */
extern int SFH_AnlyFtrColType(SFHHandle *header, u8 stream_id, int *type);                   /* SFH_AnlyFtrColType */
extern int SFH_AnlyMaxFrmNum(SFHHandle *header, int *count);                                /* SFH_AnlyMaxFrmNum */
extern int SFH_IsExistStmId(SFHHandle *header, u8 stream_id, int *result);                 /* SFH_IsExistStmId */
extern int SFH_IsSfdHeader(SFHHandle *header, int *result);                               /* SFH_IsSfdHeader */
extern int MWSFD_IsFrmDivField(MwsPlayer *player);                                            /* MWSFD_IsFrmDivField */
extern int MWSFSFX_IsFrmCcs(MwsPlayer *player);                                            /* MWSFSFX_IsFrmCcs */
extern void MWSFSFX_SetPicUsrDat(MwsPlayer *player, void *data, int size);                     /* MWSFSFX_SetPicUsrDat */
extern void MWSFTAG_UpdateTagInf(MwsPlayer *player);                                           /* MWSFTAG_UpdateTagInf */
extern void MWSFD_SetColAdj(MwsPlayer *player, int adjustment);                           /* MWSFD_SetColAdj */
extern void MWSFSFX_SetColAdj(MwsPlayer *player, int adjustment);                           /* MWSFSFX_SetColAdj */
extern int MWSFD_GetUsePicUsr(void);                                                         /* MWSFD_GetUsePicUsr */

int mwPlyIsNextFrmReady(MwsPlayer *player);
void mwl_convFrmInfFromSFD(MwsPlayer *player, SfdVideoFrameInfo *source, MwsFrame *output);
static int mwsffrm_DecideFrmType(SfdVideoFrameInfo *frame);
static int mwl_convFrmStruct(int format);
static int mwl_convPtypeFromSFD(int type);

void mwPlySetFrmSync(MwsPlayer *player, int sync) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122629: mwPlySetFrmSync: handle is invalid.");
        return;
    }
    player->frame_sync = sync;
}

int mwPlyGetFrmSync(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2010801: mwPlyGetFrmSync: handle is invalid.");
        return 0;
    }
    return player->frame_sync;
}

static void mwsffrm_AnalySofdecHeader(MwsPlayer *player, const void *data, u32 size) {
    int is_header;
    int stream_exists;
    int color_type;
    SFHHandle *header;

    header = SFH_Create(data, size);
    if (header == 0) {
        return;
    }
    if (SFH_IsSfdHeader(header, &is_header) != 0 && is_header != 0 &&
        SFH_IsExistStmId(header, 0xE0, &stream_exists) != 0 && stream_exists != 0 &&
        SFH_AnlyFtrColType(header, 0xE0, &color_type) != 0) {
        if (color_type == 3) {
            player->sfh_color_adjustment = 1;
            MWSFSFX_SetColAdj(player, 1);
        } else {
            MWSFSFX_SetColAdj(player, 0);
        }
    }
    SFH_Destroy(header);
}

static int mwsffrm_IsPicUsrDat(MwsPlayer *player) {
    return player->picture_user_data != 0 ? 1 : 0;
}

void mwPlyGetCurFrm(void *object, void *frame_output) {
    MwsPlayer *player = object;
    MwsFrame *output = frame_output;
    SfdVideoFrameInfo *frame;
    void *data;
    u32 size;
    int found_size;
    void *found_data;
    SfdVideoFrameInfo *current;
    MwsPictureUserData *picture_user;
    int i;
    SfdHandle *sfd;
    u8 *user_data;
    int user_size;
    int frame_type;
    int skip_limit;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122614: mwPlyGetCurFrm: handle is invalid.");
        output->buffer = 0;
        return;
    }
    sfd = mwPlyGetSfdHn(player);
    SFD_GetFrm(sfd, &frame);
    if (frame != 0 && player->frame_sync == 0) {
        skip_limit = player->create.frame_count;
        for (i = 0; i < skip_limit; i++) {
            if (mwPlyIsNextFrmReady(player) != 1) {
                break;
            }
            SFD_RelFrm(sfd, frame);
            player->frames_skipped_display++;
            SFD_GetFrm(sfd, &frame);
        }
    }
    if (frame != 0) {
        if (player->sfh_analyzed != 1) {
            player->sfh_color_adjustment = 0;
            player->sfh_analyzed = 1;
            if (SFD_GetRawHeader(player->sfd, &data, &size) == 0 && size >= 0x800 && data != 0) {
                mwsffrm_AnalySofdecHeader(player, data, size);
            }
        }
        player->frames_obtained++;
        player->current_frame = frame;
        current = frame;
        player->frame_structure = current->structure;
        player->chroma_format = current->chroma_format;
        player->progressive_frame = current->progressive_frame;
        player->copied_word_48 = current->copied_word_48;
        player->copied_word_4C = current->copied_word_4C;
        player->chroma_position_h = current->chroma_position_h;
        player->chroma_position_v = current->chroma_position_v;
        player->cleared_frame_word = 0;
        mwl_convFrmInfFromSFD(player, frame, output);
        picture_user = frame->picture_user;
        user_data = picture_user->data;
        user_size = picture_user->size;
        if (MWSFD_GetUsePicUsr() == 1 && player->picture_user_buffer != 0) {
            if (user_data != 0 && user_size > 4) {
                SUD_SearchSudDat(user_data + 4, user_size - 4, &found_data, &found_size);
            } else {
                found_data = 0;
                found_size = 0;
            }
            if (found_data != 0 && found_size > 0) {
                if (found_size > player->picture_user_capacity) {
                    found_size = player->picture_user_capacity;
                }
                memset(player->picture_user_buffer, 0, player->picture_user_capacity);
                memcpy(player->picture_user_buffer, found_data, found_size);
                player->picture_user_data = player->picture_user_buffer;
                player->picture_user_size = found_size;
            } else {
                player->picture_user_data = 0;
                player->picture_user_size = 0;
            }
            MWSFSFX_SetPicUsrDat(player, player->picture_user_data, player->picture_user_size);
        }
        if (player->previous_concat_count < output->concat_count) {
            MWSFTAG_UpdateTagInf(player);
        }
        player->previous_concat_count = output->concat_count;
        if (mwsffrm_IsPicUsrDat(player) == 1) {
            if (MWSFSFX_IsFrmCcs(player) == 1) {
                MWSFD_SetColAdj(player, 1);
            } else {
                MWSFD_SetColAdj(player, 0);
            }
        }
        frame_type = 0;
        switch (frame->structure) {
        case 3:
            if (frame->progressive_frame == 0) {
                frame_type = 2;
            }
            break;
        case 1:
        case 2:
            frame_type = 2;
            break;
        case 0:
        default:
            MWSFSVM_Error("E301271: mwsffrm_DecideFrmType() : Invalid Pstruct");
            break;
        }
        if (MWSFD_GetUsePicUsr() == 1 && MWSFD_IsFrmDivField(player) == 1) {
            frame_type = 2;
        }
        output->frame_type = frame_type;
    } else {
        output->buffer = 0;
    }
}

void mwl_convFrmInfFromSFD(MwsPlayer *player, SfdVideoFrameInfo *source, MwsFrame *output) {
    SfdHandle *sfd = player->sfd;
    void *buffer = source->frame_buffer;
    int buffer_format;
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int picture_type;
    int error_count;
    int recovered_count;
    int total_time_value;
    int display_time_scale;
    int movie_time_value;
    int concat_count;
    int frame_rate;
    int total_frame_number;
    int movie_frame_number;
    MwsPictureUserConfig *configured;
    MwsPictureUserConfig *internal;
    int user_size;
    u8 *user_data;

    buffer_format = mwl_convFrmStruct(source->output_format);
    width = source->width;
    height = source->height;
    macroblocks_per_row = source->macroblocks_per_row;
    macroblock_rows = source->macroblock_rows;
    picture_type = mwl_convPtypeFromSFD(source->picture_type);
    error_count = source->error_count;
    total_time_value = source->total_time_value;
    display_time_scale = source->display_time_scale;
    movie_time_value = source->movie_time_value;
    concat_count = source->concat_count;
    recovered_count = source->recovered_count;
    if (SFD_GetFps(sfd, &frame_rate) != 0) {
        MWSFSVM_Error("E201301: MWSFD: GetFps failed.");
    }
    total_frame_number = (s64)total_time_value * frame_rate / ((s64)display_time_scale * 1000);
    movie_frame_number = (s64)frame_rate * movie_time_value / ((s64)display_time_scale * 1000);
    output->buffer = buffer;
    output->buffer_format = buffer_format;
    output->width = width;
    output->height = height;
    output->macroblocks_per_row = macroblocks_per_row;
    output->macroblock_rows = macroblock_rows;
    output->picture_type = picture_type;
    output->frame_rate = frame_rate;
    output->total_frame_number = total_frame_number;
    output->total_time_value = total_time_value;
    output->display_time_scale = display_time_scale;
    output->concat_count = concat_count;
    output->movie_frame_number = movie_frame_number;
    output->movie_time_value = movie_time_value;
    output->error_count = error_count;
    output->recovered_count = recovered_count;
    internal = &player->internal_picture_user;
    configured = player->picture_user;
    user_data = source->picture_user->data;
    user_size = source->picture_user->size;
    if (MWSFD_GetUsePicUsr() != 1) {
        output->picture_user_data = 0;
        output->picture_user_size = 0;
    } else if (configured == internal) {
        output->picture_user_data = 0;
        output->picture_user_size = 0;
    } else {
        if (user_data != 0 && user_size > 4) {
            user_data += 4;
            user_size -= 4;
        }
        output->picture_user_data = user_data;
        output->picture_user_size = user_size;
    }
}

static int mwl_convFrmStruct(int format) {
    switch (format) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        return 3;
    }
}

static int mwl_convPtypeFromSFD(int type) {
    switch (type) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    default:
        MWSFSVM_Error("mwl_convPtypeFromSFD : Invalid Ptype");
        return 1;
    }
}

static int mwsffrm_DecideFrmType(SfdVideoFrameInfo *frame) {
    int type = 0;

    switch (frame->structure) {
    case 3:
        if (frame->progressive_frame == 0) {
            type = 2;
        }
        break;
    case 1:
    case 2:
        type = 2;
        break;
    case 0:
    default:
        MWSFSVM_Error("E301271: mwsffrm_DecideFrmType() : Invalid Pstruct");
        break;
    }
    return type;
}

/* Not in the retail code. */
int mwl_convPtypeToSFD(int type) {
    switch (type) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    default:
        MWSFSVM_Error("mwl_convPtypeToSFD : Invalid Ptype");
        return 1;
    }
}

void MWSFFRM_InitSfhInfTable(MwsPlayer *player) {
    player->sfh_analyzed = 0;
    player->sfh_color_adjustment = 0;
    MWSFSFX_SetColAdj(player, 0);
}

/* mwPlyCalcYccPlane */
void mwPlyCalcYccPlaneFromBuf(void *buffer, int width, int height, MwsYccPlane *output) {
    MPVPlaneSet plane;

    SFD_CalcYccPlane(buffer, width, height, &plane);
    output->y = plane.planes[2];
    output->cb = plane.planes[0];
    output->cr = plane.planes[1];
    output->y_pitch = plane.luma_stride;
    output->cb_pitch = plane.chroma_stride;
    output->cr_pitch = plane.chroma_stride;
}

void mwPlyRelCurFrm(MwsPlayer *player) {
    SfdVideoFrameInfo *frame;
    SfdHandle *sfd;
    int obtained;
    int released;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122615: mwPlyRelCurFrm: handle is invalid.");
        return;
    }
    frame = player->current_frame;
    obtained = player->frames_obtained;
    released = player->frames_released;
    sfd = mwPlyGetSfdHn(player);
    if (obtained > released) {
        SFD_RelFrm(sfd, frame);
        player->frames_released++;
        player->frames_obtained = player->frames_released;
    }
}

int mwPlyIsNextFrmReady(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122618: mwPlyIsNextFrmReady: handle is invalid.");
        return 0;
    }
    return SFD_IsNextFrmReady(mwPlyGetSfdHn(player));
}

int mwPlyGetNumSkipDisp(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E202231: mwPlyGetNumSkipDisp: handle is invalid.");
        return 0;
    }
    return player->frames_skipped_display;
}

static int mwsffrm_AnalyMaxFrmNum(SFHHandle *header) {
    int count;

    if (SFH_AnlyMaxFrmNum(header, &count) == 0) {
        return -1;
    }
    return count;
}

int mwPlyGetMaxFrameCount(MwsPlayer *player) {
    u32 size;
    void *data;
    int is_header;
    int result;
    SFHHandle *header;

    if (SFD_GetRawHeader(player->sfd, &data, &size) != 0) {
        return -1;
    }
    if (size < 0x800 || data == 0) {
        return -1;
    }
    header = SFH_Create(data, size);
    if (header == 0) {
        return -1;
    }
    if (SFH_IsSfdHeader(header, &is_header) == 0 || is_header == 0) {
        SFH_Destroy(header);
        return -1;
    }
    result = mwsffrm_AnalyMaxFrmNum(header);
    SFH_Destroy(header);
    return result;
}
