#include "types.h"
#include "game/movie_player_table.h"


/* --- rel/movie_module/_prolog.c --- */
extern void mwPlyInitSfdFx(void *parameter);
extern void mwPlyFinishSfdFx(void);
extern int mwPlyCalcWorkCprmSfd(void *params);
extern void *mwPlyCreateSofdec(void *params);
extern void mwPlyGetCurFrm(void *object, void *frame_output);
extern void mwPlyRelCurFrm(void *player);
extern void MWSFD_WaitVsync(void);
extern void mwPlySetAudioCh(void *player, int channel);
extern void mwPlySetAudioSw(void *player, int enabled);
extern int mwPlyGetMaxFrameCount(void *player);
extern int mwPlyIsNextFrmReady(void *player);
extern int mwPlyGetSyncMode(void *player);
extern int mwPlyGetFrmSync(void *player);
extern int mwPlyIsPaused(void *player);
extern void mwPlyGetPlyInf(void *player, void *inf);
extern int mwPlyGetNumDropFrm(void *player);
extern int mwPlyGetNumSkipDec(void *player);
extern int mwPlyGetNumSkipDisp(void *player);
extern int mwPlyGetNumSkipEmptyB(void *player);
extern int mwPlyGetNumTotalDec(void *player);
extern int mwPlyGetNumDecPool(void *player);
extern int MWSFSVR_IsMwsfdSvrIdle(void);
extern void mwPlyGetHdrInf(const void *data, int size, void *output);
extern int mwPlyGetNumAudioCh(void *player);
extern int mwPlyGetNumVideoCh(void *player);
extern void mwPlySetSyncMode(void *player, int mode);
extern void mwPlySetFrmSync(void *player, int sync);
extern void mwPlySetBpicSkip(void *player, int enabled);
extern void mwPlySetEmptyBpicSkip(void *player, int enabled);
extern void mwPlySetLimitTime(void *player, int seconds);
extern void mwPlySetVideoCh(void *player, int channel);
extern void mwPlyStartFnameLp(void *player, const char *filename);
extern void mwPlyReleaseLp(void *player);
extern void mwPlyStartAfsLp(void *player, int partition, int file);
extern void mwPlyEntryFname(void *player, const char *filename);
extern void mwPlyStartSeamless(void *player);
extern void mwPlyReleaseSeamless(void *player);
extern void mwPlySetLpFlg(void *player, int loop);
extern void mwPlyEntryAfs(void *player, int partition, int file);
extern int mwPlyGetNumSlFiles(void *player);
extern const char *mwPlyGetSlFname(void *player, int index);
extern void mwPlyStartAfs(void *player, int partition, int file);
extern void mwPlyFxCnvFrmARGB8888(void *player, void *frame, void *output);
extern void mwPlyFxCnvFrmYUV422(void *player, void *frame, void *output);
extern void mwPlyFxCnvFrmY84C44(void *player, void *frame, void *luma, void *chroma);
extern void mwPlyFxSetOutBufSize(void *player, int width, int height);
extern void mwPlyFxGetOutBufSize(void *player, s32 *width, s32 *height);
extern void mwPlyFxSetCompoMode(void *player, int mode);
extern int mwPlyFxGetCompoMode(void *player);
extern void MWSFSFX_SetLuminance(void *player, int value_a, int value_b, int flag);
extern void MWSFSFX_GetLuminance(void *player, int *value_a, int *value_b, int *flag);
extern void mwPlyFxCnvFrmZ16(void *player, void *frame, void *output);
extern void mwPlyFxCnvFrmZ32(void *player, void *frame, void *output);
extern void MWSFSFX_SetZclip(void *player, f32 near_clip, f32 far_clip);
extern void MWSFSFX_GetZclip(void *player, f32 *near_clip, f32 *far_clip);
extern void mwPlyCalcYccPlaneFromBuf(void *buffer, int width, int height, void *output);
extern void *mwPlyGetAdxtHn(void *player);
extern void *mwPlyGetInputSj(void *player);
extern void *mwPlyGetSfdHn(void *player);
extern void mwPlySetMallocFn(void *(*malloc_fn)(void *, int), void (*free_fn)(void *, void *), void *object);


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
