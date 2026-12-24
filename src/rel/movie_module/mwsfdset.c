#include "sofdec/mwply.h"
#include "sofdec/sfd_mpv.h"

/* mwsfdset.c (CRI MWPLY): condition and information calls of the player. The library is compiled
 * with deferred inlining, so this file is in the opposite order of the retail code. The calls that
 * retail does not keep are marked; their messages are in the retail .rodata of this file. */

typedef struct SfdPlyInf {
    int decoded;
    int skip_decode;
    u8 mpv_decoded_and_skipped[8];
    int skip_empty_b;
    u8 frame_outstanding_and_buffer_pause[8];
    int buffer_pause_count;
    u8 input_short_to_copied_words[0x20];
} SfdPlyInf;

typedef struct SfdHdrInf {
    u8 unused_before_audio_count[0x24];
    int audio_element_count;
    int video_element_count;
    u8 unused_tail[0x14];
} SfdHdrInf;

typedef struct MwsPlyInf {
    int drop_frames;
    int skip_decode;
    int skip_display;
    int skip_empty_b;
    int buffer_pause_count;
} MwsPlyInf;

extern int MWSFRNA_GetOutPan(MwsPlayer *player, int channel);              /* MWSFRNA_GetOutPan */
extern void MWSFRNA_SetOutPan(MwsPlayer *player, int channel, int pan);    /* MWSFRNA_SetOutPan */
extern int MWSFRNA_GetOutVol(MwsPlayer *player);                           /* MWSFRNA_GetOutVol */
extern void MWSFRNA_SetOutVol(MwsPlayer *player, int volume);              /* MWSFRNA_SetOutVol */
extern int mwPlyGetNumSkipDisp(MwsPlayer *player);                           /* mwPlyGetNumSkipDisp */
extern void MWSTM_SetFlowLimit(void *stream, int minimum, int maximum);     /* MWSTM_SetFlowLimit */
extern void MWSFLSC_SetFlowLimit(MwsPlayer *player, int limit);               /* MWSFLSC_SetFlowLimit */
extern int SFD_GetPlyInf(SfdHandle *sfd, SfdPlyInf *inf);              /* SFD_GetPlyInf */
extern int SFD_GetStreamInf(SfdHandle *sfd, SfdHdrInf *inf);              /* SFD_GetHdrInf */
extern int SFD_GetCond(SfdHandle *sfd, int condition, intptr_t *value);   /* SFD_GetCond */
extern int SFD_SetCond(SfdHandle *sfd, int condition, intptr_t value);    /* SFD_SetCond */
extern int SFD_GetHnStat(SfdHandle *sfd);                              /* SFD_GetHnStat */
extern int SFD_GetTime(SfdHandle *sfd, int *value, int *scale);      /* SFD_GetTime */
extern int SFD_SetVideoCh(SfdHandle *sfd, int channel);                 /* SFD_SetVideoCh */
extern int SFD_SetAudioCh(SfdHandle *sfd, int channel);                 /* SFD_SetAudioCh */

int mwPlyGetNumDropFrm(MwsPlayer *player);
int mwPlyGetNumSkipDec(MwsPlayer *player);
int mwPlyGetNumSkipEmptyB(MwsPlayer *player);

void mwPlySetAudioSw(MwsPlayer *player, int enabled) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122617 mwPlySetAudioSw: handle is invalid.");
        return;
    }
    SFD_SetCond(player->sfd, 6, enabled);
}

SfdHandle *mwPlyGetSfdHn(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122640: mwPlyGetSfdHn: handle is invalid.");
        return 0;
    }
    return player->sfd;
}

void *mwPlyGetAdxtHn(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122639: mwPlyGetAdxtHn: handle is invalid.");
        return 0;
    }
    return player->adxt;
}

int mwPlyGetNumDropFrm(MwsPlayer *player) {
    int skipped;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E202232: mwPlyGetNumDropFrm: handle is invalid.");
        return 0;
    }
    skipped = mwPlyGetNumSkipDec(player);
    return skipped + mwPlyGetNumSkipDisp(player);
}

int mwPlyGetNumSkipDec(MwsPlayer *player) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122619: mwPlyGetNumSkipDec: handle is invalid.");
        return 0;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(player), &inf);
    return inf.skip_decode - inf.skip_empty_b;
}

void mwPlySetBpicSkip(MwsPlayer *player, int enabled) {
    SfdHandle *sfd;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122628: mwPlySetBpicSkip: handle is invalid.");
        return;
    }
    sfd = player->sfd;
    SFD_SetCond(sfd, 4, enabled == 1 ? 0 : 1);
}

void mwPlySetAudioCh(MwsPlayer *player, int channel) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122616 mwPlySetAudioCh: handle is invalid.");
        return;
    }
    if (SFD_SetAudioCh(player->sfd, channel) != 0) {
        MWSFSVM_Error("E10911A mwPlySetAudioCh: Invalid ch no.");
    }
}

int mwPlyGetNumAudioCh(MwsPlayer *player) {
    SfdHdrInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2080801 mwPlyGetNumAudioCh: handle is invalid.");
        return -1;
    }
    SFD_GetStreamInf(player->sfd, &inf);
    return inf.audio_element_count;
}

void mwPlySetVideoCh(MwsPlayer *player, int channel) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2080601 mwPlySetVideoCh: handle is invalid.");
        return;
    }
    if (SFD_SetVideoCh(player->sfd, channel) != 0) {
        MWSFSVM_Error("E2080602 mwPlySetVideoCh: Invalid ch no.");
    }
}

int mwPlyGetNumVideoCh(MwsPlayer *player) {
    SfdHdrInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2080802 mwPlyGetNumVideoCh: handle is invalid.");
        return -1;
    }
    SFD_GetStreamInf(player->sfd, &inf);
    return inf.video_element_count;
}

void MWSFD_SetCond(MwsPlayer *player, int condition, intptr_t value) {
    SFD_SetCond(player != 0 ? player->sfd : 0, condition, value);
}

void MWSFD_SetFlowLimit(MwsPlayer *player, int limit, int maximum) {
    MWSTM_SetFlowLimit(player->stream, limit, maximum);
    MWSFLSC_SetFlowLimit(player, limit);
}

int MWSFD_IsEnableHndl(MwsPlayer *player) {
    if (player == 0) {
        return 0;
    }
    return player->used;
}

void mwPlySetLimitTime(MwsPlayer *player, int seconds) {
    int milliseconds;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122625: mwPlySetLimitTime: handle is invalid.");
        return;
    }
    milliseconds = seconds * 1000;
    MWSFD_SetCond(player, 0x36, milliseconds);
}

int mwSfdGetStat(MwsPlayer *player) {
    int status;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFLIB_SetErrCode(-12);
        MWSFSVM_Error("W2004 mwSfdGetStat: handle is invalid");
        return 0;
    }
    status = player->status;
    if (status == 2) {
        status = SFD_GetHnStat(player->sfd);
        if (status == 4 || status == 6) {
            return 2;
        }
        if (status < 0) {
            return 4;
        }
        return 1;
    }
    return status;
}

void mwPlySetSyncMode(MwsPlayer *player, int mode) {
    SfdHandle *sfd;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122626: mwPlySetSyncMode: handle is invalid.");
        return;
    }
    sfd = player->sfd;
    if (mode == 0) {
        SFD_SetCond(sfd, 15, 0);
    } else if (mode == 1) {
        SFD_SetCond(sfd, 15, 1);
    } else if (mode == 2) {
        if (player->create.file_type == 1) {
            SFD_SetCond(sfd, 15, 2);
        } else {
            SFD_SetCond(sfd, 15, 1);
        }
    }
}

int mwPlyGetSyncMode(MwsPlayer *player) {
    intptr_t mode;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2010802: mwPlyGetSyncMode: handle is invalid.");
        return -1;
    }
    SFD_GetCond(player->sfd, 15, &mode);
    switch (mode) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    }
    MWSFSVM_Error("E2010803: mwPlyGetSyncMode: mode is invalid.");
    return -1;
}

int mwPlyGetNumDecPool(MwsPlayer *player) {
    int count;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122621: mwPlyGetNumDecPool: handle is invalid.");
        return 0;
    }
    if (SFD_GetNumDecPool(player->sfd, &count) != 0) {
        MWSFSVM_Error("E1121601 mwPlyGetNumDecPool");
    }
    return count;
}

int mwPlyGetNumTotalDec(MwsPlayer *player) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122620: mwPlyGetNumTotalDec: handle is invalid.");
        return 0;
    }
    SFD_GetPlyInf(player->sfd, &inf);
    return inf.decoded;
}

void mwSfdGetTime(MwsPlayer *player, int *value, int *scale) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122603 mwSfdGetTime; handle is invalid.");
        *value = 0;
        *scale = 1;
        return;
    }
    if (SFD_GetTime(player->sfd, value, scale) != 0) {
        MWSFLIB_SetErrCode(-0x135);
        MWSFSVM_Error("E2006 mwSfdGetTime; can't get time");
        *value = 0;
        *scale = 1;
    }
    if (*value < 0) {
        *value = 0;
        *scale = 1;
    }
}

void mwSfdSetOutVol(MwsPlayer *player, int volume) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122605 mwSfdSetOutVol: handle is invalid.");
        return;
    }
    MWSFRNA_SetOutVol(player, volume);
}

int mwSfdGetOutVol(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122606 mwSfdGetOutVol: handle is invalid.");
        return 0;
    }
    return MWSFRNA_GetOutVol(player);
}

void mwSfdSetOutPan(MwsPlayer *player, int channel, int pan) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122607 mwSfdSetOutPan: handle is invalid.");
        return;
    }
    MWSFRNA_SetOutPan(player, channel, pan);
}

int mwSfdGetOutPan(MwsPlayer *player, int channel) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122608 mwSfdGetOutPan: handle is invalid.");
        return 0;
    }
    return MWSFRNA_GetOutPan(player, channel);
}

int mwPlyGetNumSkipEmptyB(MwsPlayer *player) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122623: mwPlyGetNumSkipEmptyB: handle is invalid.");
        return 0;
    }
    SFD_GetPlyInf(player->sfd, &inf);
    return inf.skip_empty_b;
}

void mwPlySetEmptyBpicSkip(MwsPlayer *player, int enabled) {
    SfdHandle *sfd;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122627: mwPlySetEmptyBpicSkip: handle is invalid.");
        return;
    }
    sfd = mwPlyGetSfdHn(player);
    SFD_SetCond(sfd, 7, enabled == 1 ? 0 : 1);
}

SJ *mwPlyGetInputSj(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122624: mwPlyGetInputSj: handle is invalid.");
        return 0;
    }
    return player->input_sj;
}

void mwPlyGetPlyInf(MwsPlayer *player, MwsPlyInf *inf) {
    SfdPlyInf sfd_inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E202191: mwPlyGetPlyInf: handle is invalid.");
        return;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(player), &sfd_inf);
    inf->drop_frames = mwPlyGetNumDropFrm(player);
    inf->skip_decode = mwPlyGetNumSkipDec(player);
    inf->skip_display = mwPlyGetNumSkipDisp(player);
    inf->skip_empty_b = mwPlyGetNumSkipEmptyB(player);
    inf->buffer_pause_count = sfd_inf.buffer_pause_count;
}

/* Not in the retail code. */
void mwPlySetSpeed(MwsPlayer *player, int speed) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E302251: mwPlySetSpeed: handle is invalid.");
        return;
    }
    SFD_SetCond(player->sfd, 0x30, speed);
}

/* Not in the retail code. */
void mwPlySetFloatSpeed(MwsPlayer *player, int speed) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E211051: mwPlySetFloatSpeed: handle is invalid.");
        return;
    }
    SFD_SetCond(player->sfd, 0x30, (int)(0.5 + speed * 1000.0f));
}

/* Not in the retail code. */
void mwPlyAttachM2v(MwsPlayer *player, void *work, int size) {
    SfdHandle *sfd = mwPlyGetSfdHn(player);

    if (size < 0x100) {
        MWSFSVM_Error("E2093001 mwPlyAttachM2v: worksize is invalid.");
        return;
    }
    SFD_SetCond(sfd, 0x31, (intptr_t)work);
}
