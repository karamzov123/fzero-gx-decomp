#include "sofdec/mwply.h"

/* mwsfdset.c (CRI MWPLY): condition and information calls of the player. The library is compiled
 * with deferred inlining, so this file is in the opposite order of the retail code. The calls that
 * retail does not keep are marked; their messages are in the retail .rodata of this file. */

typedef struct SfdPlyInf {
    int decoded;
    int skip_decode;
    u8 unknown_08[8];
    int skip_empty_b;
    u8 unknown_14[8];
    int field_1C;
    u8 unknown_20[0x20];
} SfdPlyInf;

typedef struct SfdHdrInf {
    u8 unknown_00[0x24];
    int audio_channels;
    int video_channels;
    u8 unknown_2C[0x14];
} SfdHdrInf;

typedef struct MwsPlyInf {
    int drop_frames;
    int skip_decode;
    int skip_display;
    int skip_empty_b;
    int field_10;
} MwsPlyInf;

extern int MWSFRNA_GetOutPan(MwsPlayer *player, int channel);              /* MWSFRNA_GetOutPan */
extern void MWSFRNA_SetOutPan(MwsPlayer *player, int channel, int pan);    /* MWSFRNA_SetOutPan */
extern int MWSFRNA_GetOutVol(MwsPlayer *player);                           /* MWSFRNA_GetOutVol */
extern void MWSFRNA_SetOutVol(MwsPlayer *player, int volume);              /* MWSFRNA_SetOutVol */
extern int fn_12_33874(MwsPlayer *player);                           /* mwPlyGetNumSkipDisp */
extern void MWSTM_SetFlowLimit(void *stream, int minimum, int maximum);     /* MWSTM_SetFlowLimit */
extern void MWSFLSC_SetFlowLimit(MwsPlayer *player, int limit);               /* MWSFLSC_SetFlowLimit */
extern int SFD_GetPlyInf(SfdHandle *sfd, SfdPlyInf *inf);              /* SFD_GetPlyInf */
extern int fn_12_2D664(SfdHandle *sfd, SfdHdrInf *inf);              /* SFD_GetHdrInf */
extern int SFD_GetCond(SfdHandle *sfd, int condition, int *value);   /* SFD_GetCond */
extern int SFD_SetCond(SfdHandle *sfd, int condition, int value);    /* SFD_SetCond */
extern int SFD_GetHnStat(SfdHandle *sfd);                              /* SFD_GetHnStat */
extern int SFD_GetTime(SfdHandle *sfd, int *value, int *scale);      /* SFD_GetTime */
extern int fn_12_2A55C(SfdHandle *sfd, int *count);                  /* SFD_GetNumDecPool */
extern int SFD_SetVideoCh(SfdHandle *sfd, int channel);                 /* SFD_SetVideoCh */
extern int SFD_SetAudioCh(SfdHandle *sfd, int channel);                 /* SFD_SetAudioCh */

int fn_12_3A69C(MwsPlayer *player);
int fn_12_3A600(MwsPlayer *player);
int fn_12_39DA0(MwsPlayer *player);

/* mwPlySetAudioSw */
void fn_12_3A82C(MwsPlayer *player, int enabled) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122617 mwPlySetAudioSw: handle is invalid.");
        return;
    }
    SFD_SetCond(player->sfd, 6, enabled);
}

/* mwPlyGetSfdHn */
SfdHandle *fn_12_3A7D8(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122640: mwPlyGetSfdHn: handle is invalid.");
        return 0;
    }
    return player->sfd;
}

/* mwPlyGetAdxtHn */
void *fn_12_3A784(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122639: mwPlyGetAdxtHn: handle is invalid.");
        return 0;
    }
    return player->adxt;
}

/* mwPlyGetNumDropFrm */
int fn_12_3A69C(MwsPlayer *player) {
    int skipped;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E202232: mwPlyGetNumDropFrm: handle is invalid.");
        return 0;
    }
    skipped = fn_12_3A600(player);
    return skipped + fn_12_33874(player);
}

/* mwPlyGetNumSkipDec */
int fn_12_3A600(MwsPlayer *player) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122619: mwPlyGetNumSkipDec: handle is invalid.");
        return 0;
    }
    SFD_GetPlyInf(fn_12_3A7D8(player), &inf);
    return inf.skip_decode - inf.skip_empty_b;
}

/* mwPlySetBpicSkip */
void fn_12_3A598(MwsPlayer *player, int enabled) {
    SfdHandle *sfd;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122628: mwPlySetBpicSkip: handle is invalid.");
        return;
    }
    sfd = player->sfd;
    SFD_SetCond(sfd, 4, enabled == 1 ? 0 : 1);
}

/* mwPlySetAudioCh */
void fn_12_3A52C(MwsPlayer *player, int channel) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122616 mwPlySetAudioCh: handle is invalid.");
        return;
    }
    if (SFD_SetAudioCh(player->sfd, channel) != 0) {
        MWSFSVM_Error("E10911A mwPlySetAudioCh: Invalid ch no.");
    }
}

/* mwPlyGetNumAudioCh */
int fn_12_3A4CC(MwsPlayer *player) {
    SfdHdrInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2080801 mwPlyGetNumAudioCh: handle is invalid.");
        return -1;
    }
    fn_12_2D664(player->sfd, &inf);
    return inf.audio_channels;
}

/* mwPlySetVideoCh */
void fn_12_3A460(MwsPlayer *player, int channel) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2080601 mwPlySetVideoCh: handle is invalid.");
        return;
    }
    if (SFD_SetVideoCh(player->sfd, channel) != 0) {
        MWSFSVM_Error("E2080602 mwPlySetVideoCh: Invalid ch no.");
    }
}

/* mwPlyGetNumVideoCh */
int fn_12_3A400(MwsPlayer *player) {
    SfdHdrInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E2080802 mwPlyGetNumVideoCh: handle is invalid.");
        return -1;
    }
    fn_12_2D664(player->sfd, &inf);
    return inf.video_channels;
}

void MWSFD_SetCond(MwsPlayer *player, int condition, int value) {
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

/* mwPlySetLimitTime */
void fn_12_3A300(MwsPlayer *player, int seconds) {
    int milliseconds;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122625: mwPlySetLimitTime: handle is invalid.");
        return;
    }
    milliseconds = seconds * 1000;
    MWSFD_SetCond(player, 0x36, milliseconds);
}

/* mwSfdGetStat */
int fn_12_3A264(MwsPlayer *player) {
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

/* mwPlySetSyncMode */
void fn_12_3A1A4(MwsPlayer *player, int mode) {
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

/* mwPlyGetSyncMode */
int fn_12_3A0F0(MwsPlayer *player) {
    int mode;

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

/* mwPlyGetNumDecPool */
int fn_12_3A078(MwsPlayer *player) {
    int count;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122621: mwPlyGetNumDecPool: handle is invalid.");
        return 0;
    }
    if (fn_12_2A55C(player->sfd, &count) != 0) {
        MWSFSVM_Error("E1121601 mwPlyGetNumDecPool");
    }
    return count;
}

/* mwPlyGetNumTotalDec */
int fn_12_3A018(MwsPlayer *player) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122620: mwPlyGetNumTotalDec: handle is invalid.");
        return 0;
    }
    SFD_GetPlyInf(player->sfd, &inf);
    return inf.decoded;
}

/* mwSfdGetTime */
void fn_12_39F48(MwsPlayer *player, int *value, int *scale) {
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

/* mwSfdSetOutVol */
void fn_12_39EF8(MwsPlayer *player, int volume) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122605 mwSfdSetOutVol: handle is invalid.");
        return;
    }
    MWSFRNA_SetOutVol(player, volume);
}

/* mwSfdGetOutVol */
int fn_12_39EA4(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122606 mwSfdGetOutVol: handle is invalid.");
        return 0;
    }
    return MWSFRNA_GetOutVol(player);
}

/* mwSfdSetOutPan */
void fn_12_39E54(MwsPlayer *player, int channel, int pan) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122607 mwSfdSetOutPan: handle is invalid.");
        return;
    }
    MWSFRNA_SetOutPan(player, channel, pan);
}

/* mwSfdGetOutPan */
int fn_12_39E00(MwsPlayer *player, int channel) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122608 mwSfdGetOutPan: handle is invalid.");
        return 0;
    }
    return MWSFRNA_GetOutPan(player, channel);
}

/* mwPlyGetNumSkipEmptyB */
int fn_12_39DA0(MwsPlayer *player) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122623: mwPlyGetNumSkipEmptyB: handle is invalid.");
        return 0;
    }
    SFD_GetPlyInf(player->sfd, &inf);
    return inf.skip_empty_b;
}

/* mwPlySetEmptyBpicSkip */
void fn_12_39CF8(MwsPlayer *player, int enabled) {
    SfdHandle *sfd;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122627: mwPlySetEmptyBpicSkip: handle is invalid.");
        return;
    }
    sfd = fn_12_3A7D8(player);
    SFD_SetCond(sfd, 7, enabled == 1 ? 0 : 1);
}

/* mwPlyGetInputSj */
SJ *fn_12_39CA4(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122624: mwPlyGetInputSj: handle is invalid.");
        return 0;
    }
    return player->input_sj;
}

/* mwPlyGetPlyInf */
void fn_12_39A68(MwsPlayer *player, MwsPlyInf *inf) {
    SfdPlyInf sfd_inf;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E202191: mwPlyGetPlyInf: handle is invalid.");
        return;
    }
    SFD_GetPlyInf(fn_12_3A7D8(player), &sfd_inf);
    inf->drop_frames = fn_12_3A69C(player);
    inf->skip_decode = fn_12_3A600(player);
    inf->skip_display = fn_12_33874(player);
    inf->skip_empty_b = fn_12_39DA0(player);
    inf->field_10 = sfd_inf.field_1C;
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
    SfdHandle *sfd = fn_12_3A7D8(player);

    if (size < 0x100) {
        MWSFSVM_Error("E2093001 mwPlyAttachM2v: worksize is invalid.");
        return;
    }
    SFD_SetCond(sfd, 0x31, (int)work);
}
