#include "sofdec/mwply.h"

/* mwsfdsvr.c (CRI MWPLY): server functions of the player. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. The call that retail does
 * not keep is marked; its message is in the retail .rodata of this file. */

extern int ADXM_IsSetupThrd(void);                                    /* ADXM_IsSetupThrd */
extern void ADXM_WaitVsync(void);                                   /* ADXM_WaitVsync */
extern int LSC_GetNumStm(LSC *loader);                             /* LSC_GetNumStm */
extern int SFD_SetConcatPlay(SfdHandle *sfd);                          /* SFD_SetConcatPlay */
extern int SFD_TermSupply(SfdHandle *sfd);                          /* SFD_TermSupply */
extern int SFD_ExecOne(SfdHandle *sfd);                          /* SFD_ExecOne */
extern int SFD_IsHnSvrWait(SfdHandle *sfd);                          /* SFD_IsHnSvrWait */
extern void SFD_VbIn(void);                                   /* SFD_VbIn */
extern int SFD_IsSvrWait(void);
extern int SFD_GetHnStat(SfdHandle *sfd);                          /* SFD_GetHnStat */
extern void mwPlyRestoreRsc(void);                                   /* mwPlyRestoreRsc */
extern void mwPlySaveRsc(void);                                   /* mwPlySaveRsc */
extern int MWSFLSC_IsFsStatErr(LSC *loader);                             /* MWSFLSC_IsFsStatErr */
extern void MWSFSVM_GotoIdleBorder(void);                                   /* MWSFSVM_GotoIdleBorder */
extern int MWSFSVM_TestAndSet(int *lock);                               /* MWSFSVM_TestAndSet */
extern void MWSFSVM_UnlockCb0(int state);
extern int MWSFSVM_LockCb0(void);
extern void MWSFSVM_UnlockCb1(int state);
extern int MWSFSVM_LockCb1(void);
extern int MWSTM_GetStat(ADXStream *stream);                       /* MWSTM_GetStat */
extern int MWSTM_ReqStart(ADXStream *stream);                       /* MWSTM_ReqStart */
extern void MWSTM_SetFileRange(ADXStream *stream, const char *filename, void *directory, int offset, int sector_count); /* MWSTM_SetFileRange */
extern int MWSTM_IsFsStatErr(ADXStream *stream);                       /* MWSTM_IsFsStatErr */
extern void MWSFSEE_ChkSupply(MwsPlayer *player);                      /* MWSFSEE_ChkSupply */
extern void MWSFCRE_SetSupplySj(MwsPlayer *player);                      /* MWSFCRE_SetSupplySj */
extern void mwPlySfdStart(MwsPlayer *player);                      /* mwPlySfdStart */

MwsPlayer *lbl_12_bss_1CC60; /* mwsfd_hn_last */
int lbl_12_bss_1CC5C; /* mwg_vcnt */
int lbl_12_bss_1CC58; /* mwg_field_no */

int mwsfd_ExecSvrHndl(void *object);
int mwSfdExecSvrHndl(MwsPlayer *player);
int MWSFSVR_DecodeServer(void *object);
void mwSfdVsync(void);

static inline int mwsfsvr_StartStream(MwsPlayer *player) {
    if (MWSTM_GetStat(player->stream) == 2) {
        return -1;
    }
    if (player->supply_sj != 0) {
        player->supply_sj->interface->reset(player->supply_sj);
    }
    MWSTM_SetFileRange(player->stream, player->filename, player->file_directory, player->file_offset,
                player->file_sectors);
    if (MWSTM_ReqStart(player->stream) == -1) {
        player->status = 4;
        MWSFLIB_SetErrCode(-0x66);
        MWSFSVM_Error("E211141 MWSTM_ReqStart: can't start '%s'", player->filename);
        player->start_requested = 0;
        return -1;
    }
    MWSFCRE_SetSupplySj(player);
    return 1;
}

static inline void mwsfsvr_StartPlayback(MwsPlayer *player) {
    mwPlySfdStart(player);
    if (player->paused == 0) {
        mwSfdPause(player, 0);
    }
    if (player->concat_play == 1 && SFD_SetConcatPlay(player->sfd) != 0) {
        MWSFSVM_Error("E99072103 mwPlyStartXX: can't link stream");
    }
}

static inline void mwsfsvr_ExecStart(MwsPlayer *player) {
    int state;

    if (player->start_requested == 1) {
        state = MWSFSVM_LockCb0();
        if (mwsfsvr_StartStream(player) == 1) {
            player->start_requested = 0;
        }
        MWSFSVM_UnlockCb0(state);
    }
}

int mwSfdExecDecSvrHndl(MwsPlayer *player) {
    SfdHandle *sfd;
    int sfd_status;

    switch (player->status) {
    case 0:
        break;
    case 1:
        sfd = player->sfd;
        mwsfsvr_ExecStart(player);
        if (player->sound.active == 1) {
            MwsStHandle *sound = &player->sound;
            int sound_status;

            sfd_status = SFD_GetHnStat(player->sfd);
            sound_status = MWSST_GetStat(sound);
            if (sfd_status == 3 && sound_status == 2) {
                mwsfsvr_StartPlayback(player);
                if (player->paused == 0) {
                    MWSST_Pause(sound, 0);
                }
            }
        } else if (SFD_GetHnStat(player->sfd) == 3) {
            mwsfsvr_StartPlayback(player);
        }
        sfd_status = SFD_GetHnStat(sfd);
        if (sfd_status == 4 || sfd_status == 6) {
            player->status = 2;
        }
        break;
    case 2:
        sfd = player->sfd;
        if (player->terminating_supply == 1) {
            if (LSC_GetNumStm(player->loader) == 0) {
                if (SFD_TermSupply(sfd) != 0) {
                    MWSFSVM_Error("E99072102 mwlSfdExecDecSvrPlaying: can't term");
                }
                player->terminating_supply = 0;
            }
        }
        if (SFD_GetHnStat(sfd) == 6) {
            player->status = 3;
        }
        break;
    case 3:
        break;
    }
    if (player->stream != 0 && MWSTM_IsFsStatErr(player->stream) != 0) {
        player->status = 4;
    }
    if (player->loader != 0 && MWSFLSC_IsFsStatErr(player->loader) == 1) {
        player->status = 4;
    }
    MWSFSEE_ChkSupply(player);
    return 0;
}

static inline void mwsfsvr_Vsync(void) {
    MwsLibraryWork *work;

    lbl_12_bss_1CC58++;
    lbl_12_bss_1CC5C++;
    if (lbl_12_bss_1B9DC == 1) {
        work = MWSFLIB_GetLibWorkPtr();
        if (MWSFSVM_TestAndSet(&work->vsync_lock) != 0) {
            if (lbl_12_bss_1B9DC == 1) {
                SFD_VbIn();
            }
            work->vsync_lock = 0;
        }
    }
}

int MWSFSVR_VsyncThrdProc(void *object) {
    int state;

    if (ADXM_IsSetupThrd() == 1) {
        state = MWSFSVM_LockCb1();
        mwsfsvr_Vsync();
        MWSFSVM_UnlockCb1(state);
        return 0;
    }
    return 0;
}

int MWSFSVR_MainThrdProc(void *object) {
    int state;
    int result = 0;

    if (ADXM_IsSetupThrd() == 1) {
        if (MWSFLIB_GetLibWorkPtr()->server_mode == 1) {
            result = MWSFSVR_DecodeServer(object);
        }
    } else {
        state = MWSFSVM_LockCb1();
        mwsfsvr_Vsync();
        MWSFSVM_UnlockCb1(state);
        result = MWSFSVR_DecodeServer(object);
    }
    return result;
}

int MWSFSVR_IdleThrdProc(void *object) {
    int result = 0;

    if (ADXM_IsSetupThrd() == 1 && MWSFLIB_GetLibWorkPtr()->server_mode != 1) {
        result = MWSFSVR_DecodeServer(object);
    }
    return result;
}

void mwSfdVsync(void) {
    mwsfsvr_Vsync();
}

static inline void mwsfsvr_SetSvrFlg(int enabled) {
    MwsLibraryWork *work = MWSFLIB_GetLibWorkPtr();

    work->server_lock = enabled;
}

static inline void mwsfsvr_EnterServer(void) {
    MwsLibraryWork *work = MWSFLIB_GetLibWorkPtr();
    MwsServerBorderFn callback = work->enter_server;
    void *object = work->enter_server_object;

    if (callback != 0) {
        callback(object);
    }
}

static inline void mwsfsvr_LeaveServer(void) {
    MwsLibraryWork *work = MWSFLIB_GetLibWorkPtr();
    MwsServerBorderFn callback = work->leave_server;
    void *object = work->leave_server_object;

    if (callback != 0) {
        callback(object);
    }
}

int MWSFSVR_DecodeServer(void *object) {
    MwsLibraryWork *work;
    MwsPlayer *player;
    int i;
    int server_wait;

    if (lbl_12_bss_1B9DC != 1) {
        return 0;
    }
    work = MWSFLIB_GetLibWorkPtr();
    if (MWSFSVM_TestAndSet(&work->server_lock) == 0) {
        return 0;
    }
    mwsfsvr_EnterServer();
    for (i = 0; i < 8; i++) {
        player = &work->players[i];
        if (player != 0) {
            mwSfdExecSvrHndl(player);
        }
    }
    mwsfsvr_SetSvrFlg(0);
    server_wait = SFD_IsSvrWait() != 1;
    mwsfsvr_LeaveServer();
    return server_wait;
}

int mwSfdExecSvrHndl(MwsPlayer *player) {
    if (lbl_12_bss_1B9DC != 1) {
        return 0;
    }
    if (player == 0) {
        MWSFSVM_Error("E1071901 mwPlyExecSvrHndl: NULL handle.");
        return 0;
    }
    if (player->used != 1) {
        return 0;
    }
    if (player->in_mwply_server == 1) {
        return 0;
    }
    if (MWSFLIB_GetLibWorkPtr()->sleeping_server == 1) {
        return 0;
    }
    return mwsfd_ExecSvrHndl(player);
}

int mwsfd_ExecSvrHndl(void *object) {
    MwsPlayer *player = object;
    SfdHandle *sfd = player->sfd;

    player->in_mwply_server = 1;
    if (player->used != 1) {
        player->in_mwply_server = 0;
        return 0;
    }
    lbl_12_bss_1CC60 = player;
    player->in_sfd_server = 1;
    SFD_ExecOne(sfd);
    player->in_sfd_server = 0;
    if (player->status == 0) {
        player->decoder_server_active = 0;
    } else {
        player->decoder_server_active = 1;
        mwSfdExecDecSvrHndl(player);
    }
    player->in_mwply_server = 0;
    return SFD_IsHnSvrWait(sfd) != 1;
}

void MWSFSVR_SetMwsfdSvrFlg(int enabled) {
    mwsfsvr_SetSvrFlg(enabled);
}

void MWSFSVR_SetHnMwplySvrFlg(MwsPlayer *player, int enabled) {
    player->in_mwply_server = enabled;
}

void MWSFSVR_SetHnSfdSvrFlg(MwsPlayer *player, int enabled) {
    player->in_sfd_server = enabled;
}

int MWSFSVR_IsMwsfdSvrIdle(void) {
    MwsLibraryWork *work = MWSFLIB_GetLibWorkPtr();

    return work->server_lock != 1;
}

/* Not in the retail code. */
int MWSFSVR_IsSvrBdrHndl(MwsPlayer *player) {
    if (player == 0) {
        MWSFSVM_Error("E2011101: MWSFSVR_IsSvrBdrHndl: handle is invalid.");
        return 0;
    }
    return player->sleeping_server;
}

static inline void mwsfsvr_SetSleepBdr(MwsPlayer *player, int value) {
    MwsLibraryWork *work = MWSFLIB_GetLibWorkPtr();

    player->sleeping_server = value;
    work->sleeping_server = value;
}

static inline void mwsfsvr_ClearSleepBdr(MwsPlayer *player) {
    mwsfsvr_SetSleepBdr(player, 0);
}

static inline void mwsfsvr_WaitServer(MwsPlayer *player) {
    int i;

    for (i = 0; i < 10; i++) {
        mwsfsvr_SetSleepBdr(player, 1);
        ADXM_WaitVsync();
        mwsfsvr_ClearSleepBdr(player);
        if (player->in_mwply_server == 0) {
            break;
        }
    }
}

void mwlSfdSleepDecSvr(MwsPlayer *player) {
    mwPlySaveRsc();
    mwsfsvr_SetSleepBdr(player, 1);
    MWSFSVM_GotoIdleBorder();
    mwsfsvr_ClearSleepBdr(player);
    mwPlyRestoreRsc();
    if (player->in_mwply_server == 1) {
        mwsfsvr_WaitServer(player);
    }
}
