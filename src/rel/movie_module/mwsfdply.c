#include "sofdec/mwply.h"

/* mwsfdply.c (CRI MWPLY): start, stop and pause. The library is compiled with deferred inlining,
 * so this file is in the opposite order of the retail code. */

extern u32 strlen(const char *string);
extern char *strcpy(char *destination, const char *source);
extern char *strncpy(char *destination, const char *source, u32 size);
extern int fn_8004F818(int partition, int file, char *filename, int *offset, int *length, int *end_position); /* ADXF_GetFnameRangeEx */
extern void fn_80056CD0(LSC *loader);                                /* LSC_Stop */
extern SJ *SJMEM_Create(void *buffer, int size);                      /* SJMEM_Create */
extern int SFD_Standby(SfdHandle *sfd);                              /* SFD_Standby */
extern int SFD_Pause(SfdHandle *sfd, int paused);                  /* SFD_Pause */
extern int fn_12_2B138(SfdHandle *sfd);                              /* SFD_GetPaStat */
extern int fn_12_2B358(SfdHandle *sfd);                              /* SFD_Stop */
extern int SFD_Start(SfdHandle *sfd);                              /* SFD_Start */
extern int SFD_GetCond(SfdHandle *sfd, int condition, int *value);   /* SFD_GetCond */
extern void MWSFFRM_InitSfhInfTable(MwsPlayer *player);                          /* MWSFFRM_InitSfhInfTable */
extern void fn_12_341E4(MwsPlayer *player, int link);                /* mwPlyLinkStm */
extern void MWSTM_ReqStop(ADXStream *stream);                          /* MWSTM_ReqStop */
extern void MWSFSEE_StartFnameSub2(MwsPlayer *player, int offset, int length);  /* MWSFSEE_StartFnameSub2 */
extern void MWSFSEE_StartFnameSub1(MwsPlayer *player, int offset, int length);  /* MWSFSEE_StartFnameSub1 */
extern void MWSFTAG_ResetAinfSj(MwsPlayer *player);                          /* MWSFTAG_ResetAinfSj */
extern void MWSFTAG_InitTagInf(MwsPlayer *player);                          /* MWSFTAG_InitTagInf */
extern int MWSFTAG_SetAinfSj(MwsPlayer *player);                           /* MWSFTAG_SetAinfSj */
extern int MWSFCRE_ResetSfdHn(MwsPlayer *player);
extern void fn_12_3858C(MwsPlayer *player);                          /* MWSFCRE_SetSupplySj */
extern int MWSFD_GetPauseBdr(void);                                        /* MWSFD_GetPauseBdr */
extern SJ *fn_12_39CA4(MwsPlayer *player);                           /* mwPlyGetInputSj */
extern void MWSFD_SetFlowLimit(MwsPlayer *player, int limit, int maximum);  /* MWSFD_SetFlowLimit */
extern void mwlSfdSleepDecSvr(MwsPlayer *player);                          /* mwlSfdSleepDecSvr */
extern void MWSST_Reset(MwsPlayer *player);                          /* MWSST_Reset */
extern void MWSST_Stop(MwsStHandle *sound);                         /* MWSST_Stop */

void mwSfdStartFnameSub(MwsPlayer *player, const char *filename, int offset, int length);
static inline void mwsfply_StopDecoder(MwsPlayer *player);
static inline void mwsfply_Pause(MwsPlayer *player, int paused);
static inline void mwsfply_RecordFname(MwsPlayer *player, const char *filename);
static inline void mwsfply_RecordAfs(MwsPlayer *player, int partition, int file);

static const char afsRangeError[] = "E211151: ADXF_GetFnameRangeEx() faild.";
static const char filenameLengthError[] = "E211121: filename is longer.";

/* mwPlySfdStart */
int fn_12_39A18(MwsPlayer *player) {
    if (SFD_Start(player->sfd) != 0) {
        MWSFLIB_SetErrCode(-0x133);
        MWSFSVM_Error("E20010703G mwPlySfdStart: ");
        return -0x133;
    }
    return 0;
}

int fn_12_399B4(MwsPlayer *player) {
    int status = fn_12_2B138(player->sfd);

    switch (status) {
    case 1:
        return 1;
    case 0:
        return 0;
    default:
        MWSFSVM_Error("E10821A : Invalid value of SFD_GetPaStat : %d", status);
        return 0;
    }
}

void mwSfdStartFname(MwsPlayer *player, const char *filename) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122601: mwPlyStartFname: handle is invalid.");
        return;
    }
    if (filename == 0) {
        MWSFSVM_Error("E10915C: mwPlyStartFname: fname is NULL.");
        return;
    }
    mwSfdStartFnameSub(player, filename, 0, -1);
}

static inline int mwPlySfdStandby(MwsPlayer *player) {
    if (SFD_Standby(player->sfd) != 0) {
        MWSFLIB_SetErrCode(-0x137);
        MWSFSVM_Error("E20010703F mwPlySfdStandby: ");
        return -0x137;
    }
    return 0;
}

static inline void mw_sfd_start_ex(MwsPlayer *player) {
    MwsLibraryWork *work = MWSFLIB_GetLibWorkPtr();

    if (player->sfd != 0) {
        if (MWSFCRE_ResetSfdHn(player) != 0) {
            MWSFSVM_Error("E0203263: mw_sfd_start_ex: RESET failed.");
            return;
        }
        MWSST_Reset(player);
        MWSFFRM_InitSfhInfTable(player);
        MWSFTAG_ResetAinfSj(player);
        if (MWSFTAG_SetAinfSj(player) != 0) {
            MWSFSVM_Error("E201213 mw_sfd_start_ex: can't set AddInfSJ");
            return;
        }
        MWSFTAG_InitTagInf(player);
    }
    player->frames_obtained = 0;
    player->frames_released = 0;
    mwPlySfdStandby(player);
    mwsfply_Pause(player, player->paused);
    MWSST_Pause(&player->sound, 1);
    MWSST_StartSj(&player->sound);
    player->frames_skipped_display = 0;
    player->terminating_supply = 0;
    player->status = 1;
}

void mwSfdStartFnameSub(MwsPlayer *player, const char *filename, int offset, int length) {
    player->supply_sj = player->input_sj;
    mwsfply_StopDecoder(player);
    mw_sfd_start_ex(player);
    mwsfply_RecordFname(player, filename);
    player->file_offset = 0;
    player->file_length = 0;
    player->file_end_position = 0xFFFFF;
    player->start_requested = 1;
    MWSFSEE_StartFnameSub1(player, offset, length);
    MWSFSEE_StartFnameSub2(player, offset, length);
}

/* mwSfdStartMem */
void fn_12_393F0(MwsPlayer *player, void *buffer, int size) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122610 mwSfdStartMem: handle is invalid.");
        return;
    }
    mwsfply_StopDecoder(player);
    player->memory_sj->interface->destroy(player->memory_sj);
    player->memory_sj = SJMEM_Create(buffer, size);
    player->supply_sj = player->memory_sj;
    player->memory_buffer = buffer;
    player->memory_buffer_size = size;
    mw_sfd_start_ex(player);
    fn_12_3858C(player);
}

/* mwSfdStartSj */
void fn_12_3916C(MwsPlayer *player, SJ *sj) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122609 mwSfdStartSj: handle is invalid.");
        return;
    }
    mwsfply_StopDecoder(player);
    player->supply_sj = sj;
    player->supply_mode = 2;
    player->supply_buffer = 0;
    player->supply_buffer_size = 0;
    player->supply_buffer_extra_size = 0;
    mw_sfd_start_ex(player);
    fn_12_3858C(player);
}

static inline void mwsfply_StopDecoder(MwsPlayer *player) {
    SfdHandle *sfd = player->sfd;

    if (sfd != 0) {
        mwlSfdSleepDecSvr(player);
        player->status = 0;
        if (fn_12_2B358(sfd) != 0) {
            MWSFLIB_SetErrCode(-0x134);
            MWSFSVM_Error("E2003 mwSfdStop:can't stop SFD");
        }
        MWSST_Stop(&player->sound);
        if (player->stream != 0) {
            MWSTM_ReqStop(player->stream);
        }
    }
}

void mwSfdStopDec(MwsPlayer *player) {
    mwsfply_StopDecoder(player);
}

/* mwSfdStop */
void fn_12_3901C(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122602 mwSfdStop: handle is invalid.");
        return;
    }
    mwsfply_StopDecoder(player);
    fn_12_341E4(player, 0);
    player->entry_count = 0;
    fn_80056CD0(player->loader);
}

static inline void mwsfply_Pause(MwsPlayer *player, int paused) {
    SfdHandle *sfd;
    int pause_status;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122604 mwSfdPause; handle is invalid.");
        return;
    }
    sfd = player->sfd;
    if (player->paused == 0 && paused == 0) {
        return;
    }
    if (MWSFD_GetPauseBdr() == 1 && player->create.file_type == 1) {
        if (SFD_GetCond(sfd, 6, &pause_status) == 0) {
            if (pause_status == 1) {
                mwlSfdSleepDecSvr(player);
            }
        } else {
            mwlSfdSleepDecSvr(player);
        }
    }
    if (SFD_Pause(sfd, paused) != 0) {
        MWSFLIB_SetErrCode(-0x136);
        MWSFSVM_Error("E2007 mwSfdPause; can't pause (%s)", paused == 1 ? "ON" : "OFF");
    }
    MWSST_Pause(&player->sound, paused);
    player->paused = paused;
}

void mwSfdPause(MwsPlayer *player, int paused) {
    mwsfply_Pause(player, paused);
}

/* mwPlyStartAfs */
void fn_12_38E24(MwsPlayer *player, int partition, int file) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122638: mwPlyStartAfs: handle is invalid.");
        return;
    }
    player->interface->start_sj(player, fn_12_39CA4(player));
    mwsfply_RecordAfs(player, partition, file);
    player->start_requested = 1;
}

void MWSFPLY_SetFlowLimit(MwsPlayer *player) {
    int size = player->input_buffer_size;
    int limit = 0.8 * size;

    MWSFD_SetFlowLimit(player, limit, size);
}

static inline void mwsfply_RecordFname(MwsPlayer *player, const char *filename) {
    if ((int)strlen(filename) > player->filename_capacity) {
        MWSFSVM_Error(filenameLengthError);
        strncpy(player->filename, filename, player->filename_capacity);
    } else {
        strcpy(player->filename, filename);
    }
}

static inline void mwsfply_RecordAfs(MwsPlayer *player, int partition, int file) {
    int length;
    int end_position;
    int offset;

    if (fn_8004F818(partition, file, player->filename, &offset, &length, &end_position) == 0) {
        player->file_offset = offset;
        player->file_length = length;
        player->file_end_position = end_position;
        player->start_requested = 1;
    } else {
        MWSFSVM_Error(afsRangeError);
    }
}
