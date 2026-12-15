#include "sofdec/mwply.h"

/* mwsfdsl.c (CRI MWPLY): seamless and loop playback. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

extern int fn_8004F818(int partition, int file, char *filename, int *offset, int *length, int *end_position); /* ADXF_GetFnameRangeEx */
extern void LSC_Start(LSC *loader);
extern void LSC_SetLpFlg(LSC *loader, int loop);                          /* LSC_SetLpFlg */
extern void LSC_SetFlowLimit(LSC *loader, int limit);                         /* LSC_SetFlowLimit */
extern const char *fn_80056A50(LSC *loader, int id);                     /* LSC_GetStmFname */
extern int fn_80056B50(LSC *loader, int index);                          /* LSC_GetStmId */
extern int LSC_GetNumStm(LSC *loader);                                     /* LSC_GetNumStm */
extern int LSC_GetStat(LSC *loader);                                     /* LSC_GetStat */
extern void fn_80056CD0(LSC *loader);                                    /* LSC_Stop */
extern int LSC_EntryFileRange(LSC *loader, const char *filename, int offset, int length, int end_position); /* LSC_EntryFileRange */
extern int LSC_EntryFname(LSC *loader, const char *filename);               /* LSC_EntryFname */
extern int SFD_SetConcatPlay(SfdHandle *sfd);                                  /* SFD_SetConcatPlay */
extern void fn_12_3858C(MwsPlayer *player);                              /* MWSFCRE_SetSupplySj */
extern void MWSFPLY_SetFlowLimit(MwsPlayer *player);                              /* MWSFPLY_SetFlowLimit */
extern void fn_12_3916C(MwsPlayer *player, SJ *sj);                      /* mwSfdStartSj */

static char mwsfsl_afs_fname[0x120];

void fn_12_341E4(MwsPlayer *player, int link);
void fn_12_3454C(MwsPlayer *player, int partition, int file);
void fn_12_34634(MwsPlayer *player);
void fn_12_3496C(MwsPlayer *player, int loop);

/* mwPlyEntryFname */
void fn_12_34AB0(MwsPlayer *player, const char *filename) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122633: mwPlyEntryFname: handle is invalid.");
        return;
    }
    if (filename == 0) {
        MWSFSVM_Error("E10915B: mwPlyEntryFname: fname is NULL.");
        return;
    }
    if (LSC_EntryFname(player->loader, filename) < 0) {
        player->status = 4;
        MWSFSVM_Error("E204021: mwPlyEntryFname: Can't entry file'%s'", filename);
        return;
    }
    player->entry_count++;
}

static void mwPlyStartSub(void *handle) {
    MwsPlayer *player = handle;

    fn_12_341E4(handle, 1);
    fn_12_3916C(player, player->input_sj);
    MWSFPLY_SetFlowLimit(player);
    LSC_Start(player->loader);
    if (player->supply_sj != 0) {
        player->supply_sj->interface->reset(player->supply_sj);
    }
    fn_12_3858C(player);
}

/* mwPlyStartSeamless */
void fn_12_349CC(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122634: mwPlyStartSeamless: handle is invalid.");
        return;
    }
    mwPlyStartSub(player);
}

/* mwPlySetLpFlg */
void fn_12_3496C(MwsPlayer *player, int loop) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122641: mwPlySetLpFlg: handle is invalid.");
        return;
    }
    LSC_SetLpFlg(player->loader, loop);
}

/* mwPlyStartFnameLp */
void fn_12_34798(MwsPlayer *player, const char *filename) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122630: mwPlyStartFnameLp: handle is invalid.");
        return;
    }
    if (filename == 0) {
        MWSFSVM_Error("E10915A: mwPlyStartFnameLp: fname is NULL.");
        return;
    }
    fn_80056CD0(player->loader);
    fn_12_34AB0(player, filename);
    fn_12_3496C(player, 1);
    fn_12_349CC(player);
}

/* mwPlyReleaseLp */
void fn_12_346BC(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122631: mwPlyReleaseLp: handle is invalid.");
        return;
    }
    fn_12_3496C(player, 0);
    fn_12_34634(player);
}

/* mwPlyReleaseSeamless */
void fn_12_34634(MwsPlayer *player) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122635: mwPlyReleaseSeamless: handle is invalid.");
        return;
    }
    fn_12_341E4(player, 0);
}

int mwPlyGetNumSlFiles(MwsPlayer *player) {
    return LSC_GetNumStm(player->loader);
}

/* mwPlyEntryAfs */
void fn_12_3454C(MwsPlayer *player, int partition, int file) {
    LSC *loader;
    int offset;
    int length;
    int end_position;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122636: mwPlyEntryAfs: handle is invalid.");
        return;
    }
    loader = player->loader;
    if (fn_8004F818(partition, file, mwsfsl_afs_fname, &offset, &length, &end_position) == 0) {
        LSC_EntryFileRange(loader, mwsfsl_afs_fname, offset, length, end_position);
    } else {
        MWSFSVM_Error("E008311 mwPlyEntryAfs: can't entry pid=%d fid=%d", partition, file);
    }
}

/* mwPlyStartAfsLp */
void fn_12_34390(MwsPlayer *player, int partition, int file) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122632: mwPlyStartAfsLp: handle is invalid.");
        return;
    }
    fn_80056CD0(player->loader);
    fn_12_3454C(player, partition, file);
    fn_12_3496C(player, 1);
    fn_12_349CC(player);
}

/* mwPlyGetSlFname */
const char *fn_12_342E4(MwsPlayer *player, int index) {
    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122637: mwPlyGetSlFname: handle is invalid.");
        return 0;
    }
    if (index >= LSC_GetNumStm(player->loader)) {
        return 0;
    }
    if (index < 0) {
        MWSFSVM_Error("E10821B : Invalid value of stm_no : %d", index);
        return 0;
    }
    return fn_80056A50(player->loader, fn_80056B50(player->loader, index));
}

int MWSFLSC_IsFsStatErr(LSC *loader) {
    return LSC_GetStat(loader) == 3;
}

void MWSFLSC_SetFlowLimit(MwsPlayer *player, int limit) {
    if (player->loader != 0) {
        LSC_SetFlowLimit(player->loader, limit);
    }
}

/* mwPlyLinkStm */
void fn_12_341E4(MwsPlayer *player, int link) {
    SfdHandle *sfd;

    if (MWSFD_IsEnableHndl(player) == 0) {
        MWSFSVM_Error("E1122642: mwPlyLinkStm: handle is invalid.");
        return;
    }
    sfd = player->sfd;
    if (player->concat_play == 1 && link == 0) {
        player->terminating_supply = 1;
    }
    if (player->concat_play == 0 && link == 1) {
        if (SFD_SetConcatPlay(sfd) != 0) {
            MWSFSVM_Error("E99072101 mwPlyLinkStm: can't link stream");
        }
    }
    player->concat_play = link;
}
