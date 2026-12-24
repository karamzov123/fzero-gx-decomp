#ifndef GAME_MOVIE_PLAYER_TABLE_H
#define GAME_MOVIE_PLAYER_TABLE_H

#include "types.h"

/* The CRI movie player as the rest of the game sees it: movie_module is loaded on demand, and its prolog stores its entry
 * points in these pointers of main_rel (_prolog.c). Players, frames and parameters are the module's own types. */
extern void (*movie_mwPlyInitSfdFx_func)(void *parameter); /* mwPlyInitSfdFx */
extern void (*movie_mwPlyFinishSfdFx_func)(void); /* mwPlyFinishSfdFx */
extern int (*movie_mwPlyCalcWorkCprmSfd_func)(void *params); /* mwPlyCalcWorkCprmSfd */
extern void *(*movie_mwPlyCreateSofdec_func)(void *params); /* mwPlyCreateSofdec */
extern void (*movie_mwPlyGetCurFrm_func)(void *object, void *frame_output); /* mwPlyGetCurFrm */
extern void (*movie_mwPlyRelCurFrm_func)(void *player); /* mwPlyRelCurFrm */
extern void (*movie_MWSFD_WaitVsync_func)(void); /* MWSFD_WaitVsync */
extern void (*movie_mwPlySetAudioCh_func)(void *player, int channel); /* mwPlySetAudioCh */
extern void (*movie_mwPlySetAudioSw_func)(void *player, int enabled); /* mwPlySetAudioSw */
extern int (*movie_mwPlyGetMaxFrameCount_func)(void *player); /* mwPlyGetMaxFrameCount */
extern int (*movie_mwPlyIsNextFrmReady_func)(void *player); /* mwPlyIsNextFrmReady */
extern int (*movie_mwPlyGetSyncMode_func)(void *player); /* mwPlyGetSyncMode */
extern int (*movie_mwPlyGetFrmSync_func)(void *player); /* mwPlyGetFrmSync */
extern int (*movie_mwPlyIsPaused_func)(void *player); /* mwPlyIsPaused */
extern void (*movie_mwPlyGetPlyInf_func)(void *player, void *inf); /* mwPlyGetPlyInf */
extern int (*movie_mwPlyGetNumDropFrm_func)(void *player); /* mwPlyGetNumDropFrm */
extern int (*movie_mwPlyGetNumSkipDec_func)(void *player); /* mwPlyGetNumSkipDec */
extern int (*movie_mwPlyGetNumSkipDisp_func)(void *player); /* mwPlyGetNumSkipDisp */
extern int (*movie_mwPlyGetNumSkipEmptyB_func)(void *player); /* mwPlyGetNumSkipEmptyB */
extern int (*movie_mwPlyGetNumTotalDec_func)(void *player); /* mwPlyGetNumTotalDec */
extern int (*movie_mwPlyGetNumDecPool_func)(void *player); /* mwPlyGetNumDecPool */
extern int (*movie_MWSFSVR_IsMwsfdSvrIdle_func)(void); /* MWSFSVR_IsMwsfdSvrIdle */
extern void (*movie_mwPlyGetHdrInf_func)(const void *data, int size, void *output); /* mwPlyGetHdrInf */
extern int (*movie_mwPlyGetNumAudioCh_func)(void *player); /* mwPlyGetNumAudioCh */
extern int (*movie_mwPlyGetNumVideoCh_func)(void *player); /* mwPlyGetNumVideoCh */
extern void (*movie_mwPlySetSyncMode_func)(void *player, int mode); /* mwPlySetSyncMode */
extern void (*movie_mwPlySetFrmSync_func)(void *player, int sync); /* mwPlySetFrmSync */
extern void (*movie_mwPlySetBpicSkip_func)(void *player, int enabled); /* mwPlySetBpicSkip */
extern void (*movie_mwPlySetEmptyBpicSkip_func)(void *player, int enabled); /* mwPlySetEmptyBpicSkip */
extern void (*movie_mwPlySetLimitTime_func)(void *player, int seconds); /* mwPlySetLimitTime */
extern void (*movie_mwPlySetVideoCh_func)(void *player, int channel); /* mwPlySetVideoCh */
extern void (*movie_mwPlyStartFnameLp_func)(void *player, const char *filename); /* mwPlyStartFnameLp */
extern void (*movie_mwPlyReleaseLp_func)(void *player); /* mwPlyReleaseLp */
extern void (*movie_mwPlyStartAfsLp_func)(void *player, int partition, int file); /* mwPlyStartAfsLp */
extern void (*movie_mwPlyEntryFname_func)(void *player, const char *filename); /* mwPlyEntryFname */
extern void (*movie_mwPlyStartSeamless_func)(void *player); /* mwPlyStartSeamless */
extern void (*movie_mwPlyReleaseSeamless_func)(void *player); /* mwPlyReleaseSeamless */
extern void (*movie_mwPlySetLpFlg_func)(void *player, int loop); /* mwPlySetLpFlg */
extern void (*movie_mwPlyEntryAfs_func)(void *player, int partition, int file); /* mwPlyEntryAfs */
extern int (*movie_mwPlyGetNumSlFiles_func)(void *player); /* mwPlyGetNumSlFiles */
extern const char *(*movie_mwPlyGetSlFname_func)(void *player, int index); /* mwPlyGetSlFname */
extern void (*movie_mwPlyStartAfs_func)(void *player, int partition, int file); /* mwPlyStartAfs */
extern void (*movie_mwPlyFxCnvFrmARGB8888_func)(void *player, void *frame, void *output); /* mwPlyFxCnvFrmARGB8888 */
extern void (*movie_mwPlyFxCnvFrmYUV422_func)(void *player, void *frame, void *output); /* mwPlyFxCnvFrmYUV422 */
extern void (*movie_mwPlyFxCnvFrmY84C44_func)(void *player, void *frame, void *luma, void *chroma); /* mwPlyFxCnvFrmYUV422TwoPlane */
extern void (*movie_mwPlyFxSetOutBufSize_func)(void *player, int width, int height); /* mwPlyFxSetOutBufSize */
extern void (*movie_mwPlyFxGetOutBufSize_func)(void *player, s32 *width, s32 *height); /* mwPlyFxGetOutBufSize */
extern void (*movie_mwPlyFxSetCompoMode_func)(void *player, int mode); /* mwPlyFxSetCompoMode */
extern int (*movie_mwPlyFxGetCompoMode_func)(void *player); /* mwPlyFxGetCompoMode */
extern void (*movie_MWSFSFX_SetLuminance_func)(void *player, int value_a, int value_b, int flag); /* MWSFSFX_SetLuminance */
extern void (*movie_MWSFSFX_GetLuminance_func)(void *player, int *value_a, int *value_b, int *flag); /* MWSFSFX_GetLuminance */
extern void (*movie_mwPlyFxCnvFrmZ16_func)(void *player, void *frame, void *output); /* mwPlyFxCnvFrmZ16 */
extern void (*movie_mwPlyFxCnvFrmZ32_func)(void *player, void *frame, void *output); /* mwPlyFxCnvFrmZ32 */
extern void (*movie_MWSFSFX_SetZclip_func)(void *player, f32 near_clip, f32 far_clip); /* MWSFSFX_SetZclip */
extern void (*movie_MWSFSFX_GetZclip_func)(void *player, f32 *near_clip, f32 *far_clip); /* MWSFSFX_GetZclip */
extern void (*movie_mwPlyCalcYccPlaneFromBuf_func)(void *buffer, int width, int height, void *output); /* mwPlyCalcYccPlaneFromBuf */
extern void *(*movie_mwPlyGetAdxtHn_func)(void *player); /* mwPlyGetAdxtHn */
extern void *(*movie_mwPlyGetInputSj_func)(void *player); /* mwPlyGetInputSj */
extern void *(*movie_mwPlyGetSfdHn_func)(void *player); /* mwPlyGetSfdHn */
extern void (*movie_mwPlySetMallocFn_func)(void *(*malloc_fn)(void *, int), void (*free_fn)(void *, void *), void *object); /* mwPlySetMallocFn */

#endif
