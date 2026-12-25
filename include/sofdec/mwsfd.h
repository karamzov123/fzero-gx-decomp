#ifndef SOFDEC_MWSFD_H
#define SOFDEC_MWSFD_H

#include "sofdec/lsc.h"
#include "sofdec/mwsst.h"
#include "sofdec/sfx.h"
#include "sofdec/sj.h"
#include "types.h"
#include "sofdec/mwply.h"
#include "sofdec/uty_ppc.h"

/* rel/movie_module/mwsfdcre.c */
int mwPlyCalcWorkCprmSfd(MwsCreateParams *params);
void MWSFCRE_SetSupplySj(MwsPlayer *player);
int MWSFCRE_ResetSfdHn(MwsPlayer *player);
MwsPlayer *mwPlyCreateSofdec(MwsCreateParams *params);
void mwPlyGetHdrInf(const void *data, int size, MwsHeaderInf *output);
void mwPlySetMallocFn(MwsMallocFn malloc_fn, MwsFreeFn free_fn, void *object);
/* rel/movie_module/mwsfdfrm.c */
void mwPlySetFrmSync(MwsPlayer *player, int sync);
int mwPlyGetFrmSync(MwsPlayer *player);
void mwPlyGetCurFrm(void *object, void *frame_output); /* an MwsPlayer and an MwsFrame */
void MWSFFRM_InitSfhInfTable(MwsPlayer *player);
void mwPlyRelCurFrm(MwsPlayer *player);
int mwPlyIsNextFrmReady(MwsPlayer *player);
int mwPlyGetNumSkipDisp(MwsPlayer *player);
int mwPlyGetMaxFrameCount(MwsPlayer *player);
/* rel/movie_module/mwsfdlib.c */
void mwPlyInitSfdFx(MwsInitParam *parameter);
int MWSFD_GetUsePicUsr(void);
int MWSFD_GetPauseBdr(void);
void mwPlyFinishSfdFx(void);
void MWSFLIB_SfdErrFunc(void *object, int error);
/* rel/movie_module/mwsfdply.c */
int mwPlySfdStart(MwsPlayer *player);
int mwPlyIsPaused(MwsPlayer *player);
void mwSfdStartFname(MwsPlayer *player, const char *filename);
void mwSfdStartMem(MwsPlayer *player, void *buffer, int size);
void mwSfdStartSj(MwsPlayer *player, SJ *sj);
void mwSfdStop(MwsPlayer *player);
void mwPlyStartAfs(MwsPlayer *player, int partition, int file);
void MWSFPLY_SetFlowLimit(MwsPlayer *player);
/* rel/movie_module/mwsfdrna.c */
void MWSFRNA_SetOutVol(MwsPlayer *player, int volume);
int MWSFRNA_GetOutVol(MwsPlayer *player);
void MWSFRNA_SetOutPan(MwsPlayer *player, int channel, int pan);
int MWSFRNA_GetOutPan(MwsPlayer *player, int channel);
/* rel/movie_module/mwsfdrsc.c */
void MWSFD_WaitVsync(void);
void mwPlySaveRsc(void);
void mwPlyRestoreRsc(void);
/* rel/movie_module/mwsfdsee.c */
void MWSFSEE_StartFnameSub1(MwsPlayer *player, int offset, int length);
void MWSFSEE_StartFnameSub2(MwsPlayer *player, int offset, int length);
void MWSFSEE_ChkSupply(MwsPlayer *player);
/* rel/movie_module/mwsfdset.c */
void mwPlySetAudioSw(MwsPlayer *player, int enabled);
void *mwPlyGetAdxtHn(MwsPlayer *player);
int mwPlyGetNumDropFrm(MwsPlayer *player);
int mwPlyGetNumSkipDec(MwsPlayer *player);
void mwPlySetBpicSkip(MwsPlayer *player, int enabled);
void mwPlySetAudioCh(MwsPlayer *player, int channel);
int mwPlyGetNumAudioCh(MwsPlayer *player);
void mwPlySetVideoCh(MwsPlayer *player, int channel);
int mwPlyGetNumVideoCh(MwsPlayer *player);
void MWSFD_SetFlowLimit(MwsPlayer *player, int limit, int maximum);
void mwPlySetLimitTime(MwsPlayer *player, int seconds);
int mwSfdGetStat(MwsPlayer *player);
void mwPlySetSyncMode(MwsPlayer *player, int mode);
int mwPlyGetSyncMode(MwsPlayer *player);
int mwPlyGetNumDecPool(MwsPlayer *player);
int mwPlyGetNumTotalDec(MwsPlayer *player);
void mwSfdGetTime(MwsPlayer *player, s32 *value, s32 *scale);
void mwSfdSetOutVol(MwsPlayer *player, int volume);
int mwSfdGetOutVol(MwsPlayer *player);
void mwSfdSetOutPan(MwsPlayer *player, int channel, int pan);
int mwSfdGetOutPan(MwsPlayer *player, int channel);
int mwPlyGetNumSkipEmptyB(MwsPlayer *player);
void mwPlyGetPlyInf(MwsPlayer *player, MwsPlyInf *inf);
void mwPlySetEmptyBpicSkip(MwsPlayer *player, int enabled);
SJ *mwPlyGetInputSj(MwsPlayer *player);
/* rel/movie_module/mwsfdsfx.c */
void MWSFSFX_Init(void);
void MWSFSFX_Finish(void);
int MWSFSFX_CalcHnWorkSiz(int width, int height);
SFXHandle *MWSFSFX_Create(void *buffer, int size, int width, int height);
void MWSFSFX_Destroy(SFXHandle *sfx);
void mwPlyFxCnvFrmARGB8888(MwsPlayer *player, MwsFrame *frame, void *output);
void mwPlyFxCnvFrmYUV422(MwsPlayer *player, MwsFrame *frame, void *output);
void mwPlyFxCnvFrmY84C44(MwsPlayer *player, MwsFrame *frame, void *luma, void *chroma);
void mwPlyFxCnvFrmZ16(MwsPlayer *player, MwsFrame *frame, void *output);
void mwPlyFxCnvFrmZ32(MwsPlayer *player, MwsFrame *frame, void *output);
void mwPlyFxSetCompoMode(MwsPlayer *player, int mode);
void MWSFSFX_SetCompoMode(MwsPlayer *player, int mode);
int mwPlyFxGetCompoMode(MwsPlayer *player);
void MWSFSFX_SetColAdj(MwsPlayer *player, int adjustment);
void MWSFD_SetColAdj(MwsPlayer *player, int adjustment);
void mwPlyFxSetOutBufSize(MwsPlayer *player, int width, int height);
void mwPlyFxGetOutBufSize(MwsPlayer *player, s32 *width, s32 *height);
int MWSFTAG_IsUseAinfSj(const MwsCreateParams *create);
SJ *MWSFTAG_CreateAinfSj(MwsPlayer *player);
void MWSFTAG_DestroyAinfSj(MwsPlayer *player);
int MWSFTAG_SetAinfSj(MwsPlayer *player);
void MWSFTAG_InitTagInf(MwsPlayer *player);
void MWSFTAG_ResetAinfSj(MwsPlayer *player);
void MWSFTAG_UpdateTagInf(MwsPlayer *player);
void MWSFSFX_SetZclip(MwsPlayer *player, f32 near_clip, f32 far_clip);
void MWSFSFX_GetZclip(MwsPlayer *player, f32 *near_clip, f32 *far_clip);
void MWSFSFX_SetLuminance(MwsPlayer *player, int value_a, int value_b, int flag);
void MWSFSFX_GetLuminance(MwsPlayer *player, int *value_a, int *value_b, int *flag);
void MWSFSFX_SetPicUsrDat(MwsPlayer *player, const void *data, int size);
int MWSFSFX_IsFrmCcs(MwsPlayer *player);
int MWSFD_IsFrmDivField(MwsPlayer *player);
/* rel/movie_module/mwsfdsl.c */
void mwPlyEntryFname(MwsPlayer *player, const char *filename);
void mwPlyStartSeamless(MwsPlayer *player);
void mwPlySetLpFlg(MwsPlayer *player, int loop);
void mwPlyStartFnameLp(MwsPlayer *player, const char *filename);
void mwPlyReleaseLp(MwsPlayer *player);
void mwPlyReleaseSeamless(MwsPlayer *player);
int mwPlyGetNumSlFiles(MwsPlayer *player);
void mwPlyEntryAfs(MwsPlayer *player, int partition, int file);
void mwPlyStartAfsLp(MwsPlayer *player, int partition, int file);
const char *mwPlyGetSlFname(MwsPlayer *player, int index);
int MWSFLSC_IsFsStatErr(LSCObject *loader);
void MWSFLSC_SetFlowLimit(MwsPlayer *player, int limit);
void mwPlyLinkStm(MwsPlayer *player, int link);
/* rel/movie_module/mwsfdsst.c */
void MWSST_Stop(MwsStHandle *handle);
void MWSST_Reset(MwsPlayer *player);
void MWSST_Destroy(MwsStHandle *handle);
/* rel/movie_module/mwsfdsvm.c */
void MWSFSVM_Init(void);
void MWSFSVM_Finish(void);
void MWSFSVM_DeleteVfunc(void);
void MWSFSVM_DeleteIdleFunc(void);
void MWSFSVM_DeleteMainFunc(void);
int MWSFSVM_LockType3(void);
void MWSFSVM_UnlockType3(int state);
int MWSFSVM_LockType5(void);
void MWSFSVM_UnlockType5(int state);
int MWSFSVM_TestAndSet(int *lock);
void MWSFSVM_GotoIdleBorder(void);
/* rel/movie_module/mwsfdsvr.c */
int MWSFSVR_VsyncThrdProc(void *object);
int MWSFSVR_MainThrdProc(void *object);
int MWSFSVR_IdleThrdProc(void *object);
void mwSfdVsync(void);
int mwSfdExecSvrHndl(MwsPlayer *player);
void MWSFSVR_SetMwsfdSvrFlg(int enabled);
void MWSFSVR_SetHnMwplySvrFlg(MwsPlayer *player, int enabled);
void MWSFSVR_SetHnSfdSvrFlg(MwsPlayer *player, int enabled);
int MWSFSVR_IsMwsfdSvrIdle(void);
void mwlSfdSleepDecSvr(MwsPlayer *player);
/* rel/movie_module/mwstm.c */
int MWSTM_InitStatic(void);
int MWSTM_FinishStatic(void);
int MWSTM_IsFsStatErr(ADXStream *stream);
void MWSTM_SetFlowLimit(ADXStream *stream, int minimum, int maximum);
ADXStream *MWSTM_Create(SJ *sj);
void MWSTM_Destroy(ADXStream *stream);
void MWSTM_SetFileRange(ADXStream *stream, const char *filename, void *directory, int offset, int sector_count);
int MWSTM_ReqStart(ADXStream *stream);
void MWSTM_ReqStop(ADXStream *stream);
int MWSTM_GetStat(ADXStream *stream);

/* rel/movie_module/mwsfdsvr.c */
extern int mwg_vcnt;

#endif
