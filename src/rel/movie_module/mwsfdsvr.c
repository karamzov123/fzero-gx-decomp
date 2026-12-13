#include "sofdec/mwply.h"

/* mwsfdsvr.c (CRI MWPLY): server functions of the player. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. The call that retail does
 * not keep is marked; its message is in the retail .rodata of this file. */

extern int ADXM_IsSetupThrd(void);                                    /* ADXM_IsSetupThrd */
extern void ADXM_WaitVsync(void);                                   /* ADXM_WaitVsync */
extern int LSC_GetNumStm(LSC *loader);                             /* LSC_GetNumStm */
extern int fn_12_23280(SfdHandle *sfd);                          /* SFD_SetConcatPlay */
extern int fn_12_2B2E4(SfdHandle *sfd);                          /* SFD_TermSupply */
extern int fn_12_2CC24(SfdHandle *sfd);                          /* SFD_ExecOne */
extern int fn_12_2CD44(SfdHandle *sfd);                          /* SFD_IsHnSvrWait */
extern void fn_12_2CD6C(void);                                   /* SFD_VbIn */
extern int SFD_IsSvrWait(void);
extern int fn_12_2DA6C(SfdHandle *sfd);                          /* SFD_GetHnStat */
extern void fn_12_341BC(void);                                   /* mwPlyRestoreRsc */
extern void fn_12_341C0(void);                                   /* mwPlySaveRsc */
extern int fn_12_342B8(LSC *loader);                             /* MWSFLSC_IsFsStatErr */
extern void fn_12_34B64(void);                                   /* MWSFSVM_GotoIdleBorder */
extern int fn_12_34C44(int *lock);                               /* MWSFSVM_TestAndSet */
extern void fn_12_34C64(int state);
extern int fn_12_34C84(void);
extern void fn_12_34CA8(int state);
extern int fn_12_34CC8(void);
extern int fn_12_34E90(ADXStream *stream);                       /* MWSTM_GetStat */
extern int fn_12_34EE4(ADXStream *stream);                       /* MWSTM_ReqStart */
extern void fn_12_34F04(ADXStream *stream, const char *filename, int offset, int length, int end_position); /* MWSTM_SetFileRange */
extern int fn_12_34FD0(ADXStream *stream);                       /* MWSTM_IsFsStatErr */
extern void fn_12_3500C(MwsPlayer *player);                      /* MWSFSEE_ChkSupply */
extern void fn_12_3858C(MwsPlayer *player);                      /* MWSFCRE_SetSupplySj */
extern void fn_12_39A18(MwsPlayer *player);                      /* mwPlySfdStart */
extern void mwSfdPause(MwsPlayer *player, int paused);

MwsPlayer *lbl_12_bss_1CC60; /* mwsfd_hn_last */
int lbl_12_bss_1CC5C; /* mwg_vcnt */
int lbl_12_bss_1CC58; /* mwg_field_no */

int fn_12_3A9A0(void *object);
int fn_12_3AA58(MwsPlayer *player);
int fn_12_3AB00(void *object);
void fn_12_3ABE0(void);

static inline int mwsfsvr_StartStream(MwsPlayer *player) {
    if (fn_12_34E90(player->stream) == 2) {
        return -1;
    }
    if (player->supply_sj != 0) {
        player->supply_sj->interface->reset(player->supply_sj);
    }
    fn_12_34F04(player->stream, player->filename, player->file_offset, player->file_length,
                player->file_end_position);
    if (fn_12_34EE4(player->stream) == -1) {
        player->status = 4;
        fn_12_38A0C(-0x66);
        MWSFSVM_Error("E211141 MWSTM_ReqStart: can't start '%s'", player->filename);
        player->start_requested = 0;
        return -1;
    }
    fn_12_3858C(player);
    return 1;
}

static inline void mwsfsvr_StartPlayback(MwsPlayer *player) {
    fn_12_39A18(player);
    if (player->paused == 0) {
        mwSfdPause(player, 0);
    }
    if (player->concat_play == 1 && fn_12_23280(player->sfd) != 0) {
        MWSFSVM_Error("E99072103 mwPlyStartXX: can't link stream");
    }
}

static inline void mwsfsvr_ExecStart(MwsPlayer *player) {
    int state;

    if (player->start_requested == 1) {
        state = fn_12_34C84();
        if (mwsfsvr_StartStream(player) == 1) {
            player->start_requested = 0;
        }
        fn_12_34C64(state);
    }
}

/* mwSfdExecDecSvrHndl */
int fn_12_3AE84(MwsPlayer *player) {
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

            sfd_status = fn_12_2DA6C(player->sfd);
            sound_status = MWSST_GetStat(sound);
            if (sfd_status == 3 && sound_status == 2) {
                mwsfsvr_StartPlayback(player);
                if (player->paused == 0) {
                    MWSST_Pause(sound, 0);
                }
            }
        } else if (fn_12_2DA6C(player->sfd) == 3) {
            mwsfsvr_StartPlayback(player);
        }
        sfd_status = fn_12_2DA6C(sfd);
        if (sfd_status == 4 || sfd_status == 6) {
            player->status = 2;
        }
        break;
    case 2:
        sfd = player->sfd;
        if (player->terminating_supply == 1) {
            if (LSC_GetNumStm(player->loader) == 0) {
                if (fn_12_2B2E4(sfd) != 0) {
                    MWSFSVM_Error("E99072102 mwlSfdExecDecSvrPlaying: can't term");
                }
                player->terminating_supply = 0;
            }
        }
        if (fn_12_2DA6C(sfd) == 6) {
            player->status = 3;
        }
        break;
    case 3:
        break;
    }
    if (player->stream != 0 && fn_12_34FD0(player->stream) != 0) {
        player->status = 4;
    }
    if (player->loader != 0 && fn_12_342B8(player->loader) == 1) {
        player->status = 4;
    }
    fn_12_3500C(player);
    return 0;
}

static inline void mwsfsvr_Vsync(void) {
    MwsLibraryWork *work;

    lbl_12_bss_1CC58++;
    lbl_12_bss_1CC5C++;
    if (lbl_12_bss_1B9DC == 1) {
        work = fn_12_38DBC();
        if (fn_12_34C44(&work->vsync_lock) != 0) {
            if (lbl_12_bss_1B9DC == 1) {
                fn_12_2CD6C();
            }
            work->vsync_lock = 0;
        }
    }
}

/* MWSFSVR_VsyncThrdProc */
int fn_12_3ADC4(void *object) {
    int state;

    if (ADXM_IsSetupThrd() == 1) {
        state = fn_12_34CC8();
        mwsfsvr_Vsync();
        fn_12_34CA8(state);
        return 0;
    }
    return 0;
}

/* MWSFSVR_MainThrdProc */
int fn_12_3ACD0(void *object) {
    int state;
    int result = 0;

    if (ADXM_IsSetupThrd() == 1) {
        if (fn_12_38DBC()->server_mode == 1) {
            result = fn_12_3AB00(object);
        }
    } else {
        state = fn_12_34CC8();
        mwsfsvr_Vsync();
        fn_12_34CA8(state);
        result = fn_12_3AB00(object);
    }
    return result;
}

/* MWSFSVR_IdleThrdProc */
int fn_12_3AC70(void *object) {
    int result = 0;

    if (ADXM_IsSetupThrd() == 1 && fn_12_38DBC()->server_mode != 1) {
        result = fn_12_3AB00(object);
    }
    return result;
}

/* mwSfdVsync */
void fn_12_3ABE0(void) {
    mwsfsvr_Vsync();
}

static inline void mwsfsvr_SetSvrFlg(int enabled) {
    MwsLibraryWork *work = fn_12_38DBC();

    work->server_lock = enabled;
}

static inline void mwsfsvr_EnterServer(void) {
    MwsLibraryWork *work = fn_12_38DBC();
    MwsServerBorderFn callback = work->enter_server;
    void *object = work->enter_server_object;

    if (callback != 0) {
        callback(object);
    }
}

static inline void mwsfsvr_LeaveServer(void) {
    MwsLibraryWork *work = fn_12_38DBC();
    MwsServerBorderFn callback = work->leave_server;
    void *object = work->leave_server_object;

    if (callback != 0) {
        callback(object);
    }
}

/* MWSFSVR_DecodeServer */
int fn_12_3AB00(void *object) {
    MwsLibraryWork *work;
    MwsPlayer *player;
    int i;
    int server_wait;

    if (lbl_12_bss_1B9DC != 1) {
        return 0;
    }
    work = fn_12_38DBC();
    if (fn_12_34C44(&work->server_lock) == 0) {
        return 0;
    }
    mwsfsvr_EnterServer();
    for (i = 0; i < 8; i++) {
        player = &work->players[i];
        if (player != 0) {
            fn_12_3AA58(player);
        }
    }
    mwsfsvr_SetSvrFlg(0);
    server_wait = SFD_IsSvrWait() != 1;
    mwsfsvr_LeaveServer();
    return server_wait;
}

/* mwSfdExecSvrHndl */
int fn_12_3AA58(MwsPlayer *player) {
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
    if (fn_12_38DBC()->sleeping_server == 1) {
        return 0;
    }
    return fn_12_3A9A0(player);
}

/* mwsfd_ExecSvrHndl */
int fn_12_3A9A0(void *object) {
    MwsPlayer *player = object;
    SfdHandle *sfd = player->sfd;

    player->in_mwply_server = 1;
    if (player->used != 1) {
        player->in_mwply_server = 0;
        return 0;
    }
    lbl_12_bss_1CC60 = player;
    player->in_sfd_server = 1;
    fn_12_2CC24(sfd);
    player->in_sfd_server = 0;
    if (player->status == 0) {
        player->decoder_server_active = 0;
    } else {
        player->decoder_server_active = 1;
        fn_12_3AE84(player);
    }
    player->in_mwply_server = 0;
    return fn_12_2CD44(sfd) != 1;
}

/* MWSFSVR_SetMwsfdSvrFlg */
void fn_12_3A970(int enabled) {
    mwsfsvr_SetSvrFlg(enabled);
}

/* MWSFSVR_SetHnMwplySvrFlg */
void fn_12_3A968(MwsPlayer *player, int enabled) {
    player->in_mwply_server = enabled;
}

/* MWSFSVR_SetHnSfdSvrFlg */
void fn_12_3A960(MwsPlayer *player, int enabled) {
    player->in_sfd_server = enabled;
}

int fn_12_3A92C(void) {
    MwsLibraryWork *work = fn_12_38DBC();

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
    MwsLibraryWork *work = fn_12_38DBC();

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

/* mwlSfdSleepDecSvr */
void fn_12_3A888(MwsPlayer *player) {
    fn_12_341C0();
    mwsfsvr_SetSleepBdr(player, 1);
    fn_12_34B64();
    mwsfsvr_ClearSleepBdr(player);
    fn_12_341BC();
    if (player->in_mwply_server == 1) {
        mwsfsvr_WaitServer(player);
    }
}
