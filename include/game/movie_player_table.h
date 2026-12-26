#ifndef GAME_MOVIE_PLAYER_TABLE_H
#define GAME_MOVIE_PLAYER_TABLE_H

#include "types.h"
#include "sofdec/cft_ycc.h"
#include "sofdec/mwply.h"
#include "sofdec/uty_ppc.h"

/* The CRI movie player as the rest of the game sees it: movie_module is loaded on demand, and its prolog stores its entry
 * points in these pointers of main_rel (_prolog.c). */
extern void (*movie_mwPlyInitSfdFx_func)(MwsInitParam *parameter); /* mwPlyInitSfdFx */
extern void (*movie_mwPlyFinishSfdFx_func)(void); /* mwPlyFinishSfdFx */
extern int (*movie_mwPlyCalcWorkCprmSfd_func)(MwsCreateParams *params); /* mwPlyCalcWorkCprmSfd */
extern MwsPlayer *(*movie_mwPlyCreateSofdec_func)(MwsCreateParams *params); /* mwPlyCreateSofdec */
extern void (*movie_mwPlyGetCurFrm_func)(void *object, void *frame_output); /* mwPlyGetCurFrm */
extern void (*movie_mwPlyRelCurFrm_func)(MwsPlayer *player); /* mwPlyRelCurFrm */
extern void (*movie_MWSFD_WaitVsync_func)(void); /* MWSFD_WaitVsync */
extern void (*movie_mwPlySetAudioCh_func)(MwsPlayer *player, int channel); /* mwPlySetAudioCh */
extern void (*movie_mwPlySetAudioSw_func)(MwsPlayer *player, int enabled); /* mwPlySetAudioSw */
extern int (*movie_mwPlyGetMaxFrameCount_func)(MwsPlayer *player); /* mwPlyGetMaxFrameCount */
extern int (*movie_mwPlyIsNextFrmReady_func)(MwsPlayer *player); /* mwPlyIsNextFrmReady */
extern int (*movie_mwPlyGetSyncMode_func)(MwsPlayer *player); /* mwPlyGetSyncMode */
extern int (*movie_mwPlyGetFrmSync_func)(MwsPlayer *player); /* mwPlyGetFrmSync */
extern int (*movie_mwPlyIsPaused_func)(MwsPlayer *player); /* mwPlyIsPaused */
extern void (*movie_mwPlyGetPlyInf_func)(MwsPlayer *player, MwsPlyInf *inf); /* mwPlyGetPlyInf */
extern int (*movie_mwPlyGetNumDropFrm_func)(MwsPlayer *player); /* mwPlyGetNumDropFrm */
extern int (*movie_mwPlyGetNumSkipDec_func)(MwsPlayer *player); /* mwPlyGetNumSkipDec */
extern int (*movie_mwPlyGetNumSkipDisp_func)(MwsPlayer *player); /* mwPlyGetNumSkipDisp */
extern int (*movie_mwPlyGetNumSkipEmptyB_func)(MwsPlayer *player); /* mwPlyGetNumSkipEmptyB */
extern int (*movie_mwPlyGetNumTotalDec_func)(MwsPlayer *player); /* mwPlyGetNumTotalDec */
extern int (*movie_mwPlyGetNumDecPool_func)(MwsPlayer *player); /* mwPlyGetNumDecPool */
extern int (*movie_MWSFSVR_IsMwsfdSvrIdle_func)(void); /* MWSFSVR_IsMwsfdSvrIdle */
extern void (*movie_mwPlyGetHdrInf_func)(const void *data, int size, MwsHeaderInf *output); /* mwPlyGetHdrInf */
extern int (*movie_mwPlyGetNumAudioCh_func)(MwsPlayer *player); /* mwPlyGetNumAudioCh */
extern int (*movie_mwPlyGetNumVideoCh_func)(MwsPlayer *player); /* mwPlyGetNumVideoCh */
extern void (*movie_mwPlySetSyncMode_func)(MwsPlayer *player, int mode); /* mwPlySetSyncMode */
extern void (*movie_mwPlySetFrmSync_func)(MwsPlayer *player, int sync); /* mwPlySetFrmSync */
extern void (*movie_mwPlySetBpicSkip_func)(MwsPlayer *player, int enabled); /* mwPlySetBpicSkip */
extern void (*movie_mwPlySetEmptyBpicSkip_func)(MwsPlayer *player, int enabled); /* mwPlySetEmptyBpicSkip */
extern void (*movie_mwPlySetLimitTime_func)(MwsPlayer *player, int seconds); /* mwPlySetLimitTime */
extern void (*movie_mwPlySetVideoCh_func)(MwsPlayer *player, int channel); /* mwPlySetVideoCh */
extern void (*movie_mwPlyStartFnameLp_func)(MwsPlayer *player, const char *filename); /* mwPlyStartFnameLp */
extern void (*movie_mwPlyReleaseLp_func)(MwsPlayer *player); /* mwPlyReleaseLp */
extern void (*movie_mwPlyStartAfsLp_func)(MwsPlayer *player, int partition, int file); /* mwPlyStartAfsLp */
extern void (*movie_mwPlyEntryFname_func)(MwsPlayer *player, const char *filename); /* mwPlyEntryFname */
extern void (*movie_mwPlyStartSeamless_func)(MwsPlayer *player); /* mwPlyStartSeamless */
extern void (*movie_mwPlyReleaseSeamless_func)(MwsPlayer *player); /* mwPlyReleaseSeamless */
extern void (*movie_mwPlySetLpFlg_func)(MwsPlayer *player, int loop); /* mwPlySetLpFlg */
extern void (*movie_mwPlyEntryAfs_func)(MwsPlayer *player, int partition, int file); /* mwPlyEntryAfs */
extern int (*movie_mwPlyGetNumSlFiles_func)(MwsPlayer *player); /* mwPlyGetNumSlFiles */
extern const char *(*movie_mwPlyGetSlFname_func)(MwsPlayer *player, int index); /* mwPlyGetSlFname */
extern void (*movie_mwPlyStartAfs_func)(MwsPlayer *player, int partition, int file); /* mwPlyStartAfs */
extern void (*movie_mwPlyFxCnvFrmARGB8888_func)(MwsPlayer *player, MwsFrame *frame, void *output); /* mwPlyFxCnvFrmARGB8888 */
extern void (*movie_mwPlyFxCnvFrmYUV422_func)(MwsPlayer *player, MwsFrame *frame, void *output); /* mwPlyFxCnvFrmYUV422 */
extern void (*movie_mwPlyFxCnvFrmY84C44_func)(
    MwsPlayer *player, MwsFrame *frame, void *luma, void *chroma); /* mwPlyFxCnvFrmYUV422TwoPlane */
extern void (*movie_mwPlyFxSetOutBufSize_func)(MwsPlayer *player, int width, int height); /* mwPlyFxSetOutBufSize */
extern void (*movie_mwPlyFxGetOutBufSize_func)(MwsPlayer *player, s32 *width, s32 *height); /* mwPlyFxGetOutBufSize */
extern void (*movie_mwPlyFxSetCompoMode_func)(MwsPlayer *player, int mode); /* mwPlyFxSetCompoMode */
extern int (*movie_mwPlyFxGetCompoMode_func)(MwsPlayer *player); /* mwPlyFxGetCompoMode */
extern void (*movie_MWSFSFX_SetLuminance_func)(MwsPlayer *player, int value_a, int value_b, int flag); /* MWSFSFX_SetLuminance */
extern void (*movie_MWSFSFX_GetLuminance_func)(MwsPlayer *player, int *value_a, int *value_b, int *flag); /* MWSFSFX_GetLuminance */
extern void (*movie_mwPlyFxCnvFrmZ16_func)(MwsPlayer *player, MwsFrame *frame, void *output); /* mwPlyFxCnvFrmZ16 */
extern void (*movie_mwPlyFxCnvFrmZ32_func)(MwsPlayer *player, MwsFrame *frame, void *output); /* mwPlyFxCnvFrmZ32 */
extern void (*movie_MWSFSFX_SetZclip_func)(MwsPlayer *player, f32 near_clip, f32 far_clip); /* MWSFSFX_SetZclip */
extern void (*movie_MWSFSFX_GetZclip_func)(MwsPlayer *player, f32 *near_clip, f32 *far_clip); /* MWSFSFX_GetZclip */
extern void (*movie_mwPlyCalcYccPlaneFromBuf_func)(void *buffer, int width, int height, MwsYccPlane *output); /* mwPlyCalcYccPlaneFromBuf */
extern void *(*movie_mwPlyGetAdxtHn_func)(MwsPlayer *player); /* mwPlyGetAdxtHn */
extern SJ *(*movie_mwPlyGetInputSj_func)(MwsPlayer *player); /* mwPlyGetInputSj */
extern SfdHandle *(*movie_mwPlyGetSfdHn_func)(MwsPlayer *player); /* mwPlyGetSfdHn */
extern void (*movie_mwPlySetMallocFn_func)(MwsMallocFn malloc_fn, MwsFreeFn free_fn, void *object); /* mwPlySetMallocFn */

#endif
