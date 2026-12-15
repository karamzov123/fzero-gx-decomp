#include "sofdec/mwply.h"

/* mwsfdfrm.c (CRI MWPLY): decoded frames. The library is compiled with deferred inlining, so this
 * file is in the opposite order of the retail code. The call that retail does not keep is marked;
 * its message is in the retail .rodata of this file. */

typedef struct SFHHandle SFHHandle;

typedef struct SfdYccPlane {
    void *cb;
    void *cr;
    void *y;
    s16 c_pitch;
    s16 y_pitch;
} SfdYccPlane;

typedef struct MwsYccPlane {
    void *y;
    void *cb;
    void *cr;
    int y_pitch;
    int cb_pitch;
    int cr_pitch;
} MwsYccPlane;

extern void *memcpy(void *destination, const void *source, u32 size);
extern void *memset(void *destination, int value, u32 size);
extern void fn_12_4D4(const void *data, int size, void **result, int *result_size);   /* SUD_SearchSudDat */
extern int fn_12_2A508(SfdHandle *sfd);                                               /* SFD_IsNextFrmReady */
extern void fn_12_2A674(void *buffer, int width, int height, SfdYccPlane *plane);     /* SFD_CalcYccPlane */
extern void SFD_RelFrm(SfdHandle *sfd, SfdVideoFrameInfo *frame);                    /* SFD_RelFrm */
extern void SFD_GetFrm(SfdHandle *sfd, SfdVideoFrameInfo **frame);                   /* SFD_GetFrm */
extern int fn_12_2D470(SfdHandle *sfd, void **data, u32 *size);
extern int SFD_GetFps(SfdHandle *sfd, int *frame_rate);                              /* SFD_GetFps */
extern SFHHandle *fn_12_3310C(const void *data, u32 size);                            /* SFH_Create */
extern void fn_12_330E0(SFHHandle *header);                                           /* SFH_Destroy */
extern int fn_12_31528(SFHHandle *header, u8 stream_id, int *type);                   /* SFH_AnlyFtrColType */
extern int fn_12_321E8(SFHHandle *header, int *count);                                /* SFH_AnlyMaxFrmNum */
extern int fn_12_32DBC(SFHHandle *header, u8 stream_id, int *result);                 /* SFH_IsExistStmId */
extern int fn_12_32EAC(SFHHandle *header, int *result);                               /* SFH_IsSfdHeader */
extern int MWSFD_IsFrmDivField(MwsPlayer *player);                                            /* MWSFD_IsFrmDivField */
extern int MWSFSFX_IsFrmCcs(MwsPlayer *player);                                            /* MWSFSFX_IsFrmCcs */
extern void MWSFSFX_SetPicUsrDat(MwsPlayer *player, void *data, int size);                     /* MWSFSFX_SetPicUsrDat */
extern void MWSFTAG_UpdateTagInf(MwsPlayer *player);                                           /* MWSFTAG_UpdateTagInf */
extern void MWSFD_SetColAdj(MwsPlayer *player, int adjustment);                           /* MWSFD_SetColAdj */
extern void MWSFSFX_SetColAdj(MwsPlayer *player, int adjustment);                           /* MWSFSFX_SetColAdj */
extern int MWSFD_GetUsePicUsr(void);                                                         /* MWSFD_GetUsePicUsr */

int fn_12_338C4(MwsPlayer *player);
void mwl_convFrmInfFromSFD(MwsPlayer *player, SfdVideoFrameInfo *source, MwsFrame *output);
static int mwsffrm_DecideFrmType(SfdVideoFrameInfo *frame);
static int mwl_convFrmStruct(int format);
static int mwl_convPtypeFromSFD(int type);

/* mwPlySetFrmSync */
void fn_12_340D4(MwsPlayer *player, int sync) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122629: mwPlySetFrmSync: handle is invalid.");
        return;
    }
    player->frame_sync = sync;
}

/* mwPlyGetFrmSync */
int fn_12_34084(MwsPlayer *player) {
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

    header = fn_12_3310C(data, size);
    if (header == 0) {
        return;
    }
    if (fn_12_32EAC(header, &is_header) != 0 && is_header != 0 &&
        fn_12_32DBC(header, 0xE0, &stream_exists) != 0 && stream_exists != 0 &&
        fn_12_31528(header, 0xE0, &color_type) != 0) {
        if (color_type == 3) {
            player->sfh_color_adjustment = 1;
            MWSFSFX_SetColAdj(player, 1);
        } else {
            MWSFSFX_SetColAdj(player, 0);
        }
    }
    fn_12_330E0(header);
}

static int mwsffrm_IsPicUsrDat(MwsPlayer *player) {
    return player->picture_user_data != 0 ? 1 : 0;
}

/* mwPlyGetCurFrm */
void fn_12_33C78(void *object, void *frame_output) {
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
    int display_mode;
    int skip_limit;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122614: mwPlyGetCurFrm: handle is invalid.");
        output->buffer = 0;
        return;
    }
    sfd = fn_12_3A7D8(player);
    SFD_GetFrm(sfd, &frame);
    if (frame != 0 && player->frame_sync == 0) {
        skip_limit = player->create.frame_count;
        for (i = 0; i < skip_limit; i++) {
            if (fn_12_338C4(player) != 1) {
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
            if (fn_12_2D470(player->sfd, &data, &size) == 0 && size >= 0x800 && data != 0) {
                mwsffrm_AnalySofdecHeader(player, data, size);
            }
        }
        player->frames_obtained++;
        player->current_frame = frame;
        current = frame;
        player->frame_structure = current->structure;
        player->chroma_format = current->field_40;
        player->frame_field_44 = current->field_44;
        player->frame_field_48 = current->field_48;
        player->frame_field_4C = current->field_4C;
        player->chroma_position_h = current->field_50;
        player->chroma_position_v = current->field_54;
        player->frame_field_0A4 = 0;
        mwl_convFrmInfFromSFD(player, frame, output);
        picture_user = frame->picture_user;
        user_data = picture_user->data;
        user_size = picture_user->size;
        if (MWSFD_GetUsePicUsr() == 1 && player->picture_user_buffer != 0) {
            if (user_data != 0 && user_size > 4) {
                fn_12_4D4(user_data + 4, user_size - 4, &found_data, &found_size);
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
        if (player->previous_picture_order < output->picture_order) {
            MWSFTAG_UpdateTagInf(player);
        }
        player->previous_picture_order = output->picture_order;
        if (mwsffrm_IsPicUsrDat(player) == 1) {
            if (MWSFSFX_IsFrmCcs(player) == 1) {
                MWSFD_SetColAdj(player, 1);
            } else {
                MWSFD_SetColAdj(player, 0);
            }
        }
        display_mode = 0;
        switch (frame->structure) {
        case 3:
            if (frame->field_44 == 0) {
                display_mode = 2;
            }
            break;
        case 1:
        case 2:
            display_mode = 2;
            break;
        case 0:
        default:
            MWSFSVM_Error("E301271: mwsffrm_DecideFrmType() : Invalid Pstruct");
            break;
        }
        if (MWSFD_GetUsePicUsr() == 1 && MWSFD_IsFrmDivField(player) == 1) {
            display_mode = 2;
        }
        output->display_mode = display_mode;
    } else {
        output->buffer = 0;
    }
}

void mwl_convFrmInfFromSFD(MwsPlayer *player, SfdVideoFrameInfo *source, MwsFrame *output) {
    SfdHandle *sfd = player->sfd;
    void *buffer = source->frame_buffer;
    int structure;
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int picture_type;
    int field_24;
    int field_28;
    int display_time_source;
    int display_time_scale;
    int presentation_source;
    int picture_order;
    int frame_rate;
    int display_time;
    int presentation_time;
    MwsPictureUserConfig *configured;
    MwsPictureUserConfig *internal;
    int user_size;
    u8 *user_data;

    structure = mwl_convFrmStruct(source->output_format);
    width = source->width;
    height = source->height;
    macroblocks_per_row = source->macroblocks_per_row;
    macroblock_rows = source->macroblock_rows;
    picture_type = mwl_convPtypeFromSFD(source->picture_type);
    field_24 = source->field_24;
    display_time_source = source->field_34;
    display_time_scale = source->display_time_scale;
    presentation_source = source->field_30;
    picture_order = source->picture_order;
    field_28 = source->field_28;
    if (SFD_GetFps(sfd, &frame_rate) != 0) {
        MWSFSVM_Error("E201301: MWSFD: GetFps failed.");
    }
    display_time = (s64)display_time_source * frame_rate / ((s64)display_time_scale * 1000);
    presentation_time = (s64)frame_rate * presentation_source / ((s64)display_time_scale * 1000);
    output->buffer = buffer;
    output->structure = structure;
    output->width = width;
    output->height = height;
    output->macroblocks_per_row = macroblocks_per_row;
    output->macroblock_rows = macroblock_rows;
    output->picture_type = picture_type;
    output->frame_rate = frame_rate;
    output->display_time = display_time;
    output->display_time_source = display_time_source;
    output->display_time_scale = display_time_scale;
    output->picture_order = picture_order;
    output->presentation_time = presentation_time;
    output->presentation_source = presentation_source;
    output->field_38 = field_24;
    output->field_3C = field_28;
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
        if (frame->field_44 == 0) {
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
void fn_12_339B4(void *buffer, int width, int height, MwsYccPlane *output) {
    SfdYccPlane plane;

    fn_12_2A674(buffer, width, height, &plane);
    output->y = plane.y;
    output->cb = plane.cb;
    output->cr = plane.cr;
    output->y_pitch = plane.y_pitch;
    output->cb_pitch = plane.c_pitch;
    output->cr_pitch = plane.c_pitch;
}

/* mwPlyRelCurFrm */
void fn_12_3391C(MwsPlayer *player) {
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
    sfd = fn_12_3A7D8(player);
    if (obtained > released) {
        SFD_RelFrm(sfd, frame);
        player->frames_released++;
        player->frames_obtained = player->frames_released;
    }
}

/* mwPlyIsNextFrmReady */
int fn_12_338C4(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122618: mwPlyIsNextFrmReady: handle is invalid.");
        return 0;
    }
    return fn_12_2A508(fn_12_3A7D8(player));
}

/* mwPlyGetNumSkipDisp */
int fn_12_33874(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E202231: mwPlyGetNumSkipDisp: handle is invalid.");
        return 0;
    }
    return player->frames_skipped_display;
}

static int mwsffrm_AnalyMaxFrmNum(SFHHandle *header) {
    int count;

    if (fn_12_321E8(header, &count) == 0) {
        return -1;
    }
    return count;
}

int fn_12_3379C(MwsPlayer *player) {
    u32 size;
    void *data;
    int is_header;
    int result;
    SFHHandle *header;

    if (fn_12_2D470(player->sfd, &data, &size) != 0) {
        return -1;
    }
    if (size < 0x800 || data == 0) {
        return -1;
    }
    header = fn_12_3310C(data, size);
    if (header == 0) {
        return -1;
    }
    if (fn_12_32EAC(header, &is_header) == 0 || is_header == 0) {
        fn_12_330E0(header);
        return -1;
    }
    result = mwsffrm_AnalyMaxFrmNum(header);
    fn_12_330E0(header);
    return result;
}
