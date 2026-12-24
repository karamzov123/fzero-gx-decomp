#include "types.h"
#include "game/movie_player_table.h"
#include "sofdec/mwsfd.h"


/* --- rel/movie_module/_prolog.c --- */


void _prolog(void) {
    movie_mwPlyInitSfdFx_func = mwPlyInitSfdFx;
    movie_mwPlyFinishSfdFx_func = mwPlyFinishSfdFx;
    movie_mwPlyCreateSofdec_func = mwPlyCreateSofdec;
    movie_mwPlyCalcWorkCprmSfd_func = mwPlyCalcWorkCprmSfd;
    movie_mwPlyGetCurFrm_func = mwPlyGetCurFrm;
    movie_mwPlyRelCurFrm_func = mwPlyRelCurFrm;
    movie_MWSFD_WaitVsync_func = MWSFD_WaitVsync;
    movie_mwPlySetAudioCh_func = mwPlySetAudioCh;
    movie_mwPlySetAudioSw_func = mwPlySetAudioSw;
    movie_mwPlyGetMaxFrameCount_func = mwPlyGetMaxFrameCount;
    movie_mwPlyIsNextFrmReady_func = mwPlyIsNextFrmReady;
    movie_mwPlyGetSyncMode_func = mwPlyGetSyncMode;
    movie_mwPlyGetFrmSync_func = mwPlyGetFrmSync;
    movie_mwPlyIsPaused_func = mwPlyIsPaused;
    movie_mwPlyGetPlyInf_func = mwPlyGetPlyInf;
    movie_mwPlyGetNumDropFrm_func = mwPlyGetNumDropFrm;
    movie_mwPlyGetNumSkipDec_func = mwPlyGetNumSkipDec;

    movie_mwPlyGetNumSkipDisp_func = mwPlyGetNumSkipDisp;
    movie_mwPlyGetNumSkipEmptyB_func = mwPlyGetNumSkipEmptyB;
    movie_mwPlyGetNumTotalDec_func = mwPlyGetNumTotalDec;
    movie_mwPlyGetNumDecPool_func = mwPlyGetNumDecPool;
    movie_MWSFSVR_IsMwsfdSvrIdle_func = MWSFSVR_IsMwsfdSvrIdle;
    movie_mwPlyGetHdrInf_func = mwPlyGetHdrInf;
    movie_mwPlyGetNumAudioCh_func = mwPlyGetNumAudioCh;
    movie_mwPlyGetNumVideoCh_func = mwPlyGetNumVideoCh;
    movie_mwPlySetSyncMode_func = mwPlySetSyncMode;
    movie_mwPlySetFrmSync_func = mwPlySetFrmSync;
    movie_mwPlySetBpicSkip_func = mwPlySetBpicSkip;
    movie_mwPlySetEmptyBpicSkip_func = mwPlySetEmptyBpicSkip;
    movie_mwPlySetLimitTime_func = mwPlySetLimitTime;
    movie_mwPlySetVideoCh_func = mwPlySetVideoCh;
    movie_mwPlyStartFnameLp_func = mwPlyStartFnameLp;
    movie_mwPlyReleaseLp_func = mwPlyReleaseLp;
    movie_mwPlyStartAfsLp_func = mwPlyStartAfsLp;

    movie_mwPlyEntryFname_func = mwPlyEntryFname;
    movie_mwPlyStartSeamless_func = mwPlyStartSeamless;
    movie_mwPlyReleaseSeamless_func = mwPlyReleaseSeamless;
    movie_mwPlySetLpFlg_func = mwPlySetLpFlg;
    movie_mwPlyEntryAfs_func = mwPlyEntryAfs;
    movie_mwPlyGetNumSlFiles_func = mwPlyGetNumSlFiles;
    movie_mwPlyGetSlFname_func = mwPlyGetSlFname;
    movie_mwPlyStartAfs_func = mwPlyStartAfs;
    movie_mwPlyFxCnvFrmARGB8888_func = mwPlyFxCnvFrmARGB8888;
    movie_mwPlyFxCnvFrmYUV422_func = mwPlyFxCnvFrmYUV422;
    movie_mwPlyFxCnvFrmY84C44_func = mwPlyFxCnvFrmY84C44;
    movie_mwPlyFxSetOutBufSize_func = mwPlyFxSetOutBufSize;
    movie_mwPlyFxGetOutBufSize_func = mwPlyFxGetOutBufSize;
    movie_mwPlyFxSetCompoMode_func = mwPlyFxSetCompoMode;
    movie_mwPlyFxGetCompoMode_func = mwPlyFxGetCompoMode;
    movie_MWSFSFX_SetLuminance_func = MWSFSFX_SetLuminance;
    movie_MWSFSFX_GetLuminance_func = MWSFSFX_GetLuminance;

    movie_mwPlyFxCnvFrmZ16_func = mwPlyFxCnvFrmZ16;
    movie_mwPlyFxCnvFrmZ32_func = mwPlyFxCnvFrmZ32;
    movie_MWSFSFX_SetZclip_func = MWSFSFX_SetZclip;
    movie_MWSFSFX_GetZclip_func = MWSFSFX_GetZclip;
    movie_mwPlyCalcYccPlaneFromBuf_func = mwPlyCalcYccPlaneFromBuf;
    movie_mwPlyGetAdxtHn_func = mwPlyGetAdxtHn;
    movie_mwPlyGetInputSj_func = mwPlyGetInputSj;
    movie_mwPlyGetSfdHn_func = mwPlyGetSfdHn;
    movie_mwPlySetMallocFn_func = mwPlySetMallocFn;
}

/* --- rel/movie_module/_epilog.c --- */
void _epilog(void) {
}
