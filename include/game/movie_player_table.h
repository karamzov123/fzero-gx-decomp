#ifndef GAME_MOVIE_PLAYER_TABLE_H
#define GAME_MOVIE_PLAYER_TABLE_H

#include "types.h"

/* The CRI movie player as the rest of the game sees it: movie_module is loaded on demand, and its prolog stores its entry
 * points in these pointers of main_rel (_prolog.c). Players, frames and parameters are the module's own types. */
extern void (*lbl_1_bss_194)(void *parameter); /* mwPlyInitSfdFx */
extern void (*lbl_1_bss_190)(void); /* mwPlyFinishSfdFx */
extern int (*lbl_1_bss_18C)(void *params); /* mwPlyCalcWorkCprmSfd */
extern void *(*lbl_1_bss_188)(void *params); /* mwPlyCreateSofdec */
extern void (*lbl_1_bss_184)(void *object, void *frame_output); /* mwPlyGetCurFrm */
extern void (*lbl_1_bss_180)(void *player); /* mwPlyRelCurFrm */
extern void (*lbl_1_bss_17C)(void); /* MWSFD_WaitVsync */
extern void (*lbl_1_bss_178)(void *player, int channel); /* mwPlySetAudioCh */
extern void (*lbl_1_bss_174)(void *player, int enabled); /* mwPlySetAudioSw */
extern int (*lbl_1_bss_170)(void *player); /* mwPlyGetMaxFrameCount */
extern int (*lbl_1_bss_16C)(void *player); /* mwPlyIsNextFrmReady */
extern int (*lbl_1_bss_168)(void *player); /* mwPlyGetSyncMode */
extern int (*lbl_1_bss_164)(void *player); /* mwPlyGetFrmSync */
extern int (*lbl_1_bss_160)(void *player); /* mwPlyIsPaused */
extern void (*lbl_1_bss_15C)(void *player, void *inf); /* mwPlyGetPlyInf */
extern int (*lbl_1_bss_158)(void *player); /* mwPlyGetNumDropFrm */
extern int (*lbl_1_bss_154)(void *player); /* mwPlyGetNumSkipDec */
extern int (*lbl_1_bss_150)(void *player); /* mwPlyGetNumSkipDisp */
extern int (*lbl_1_bss_14C)(void *player); /* mwPlyGetNumSkipEmptyB */
extern int (*lbl_1_bss_148)(void *player); /* mwPlyGetNumTotalDec */
extern int (*lbl_1_bss_144)(void *player); /* mwPlyGetNumDecPool */
extern int (*lbl_1_bss_140)(void); /* MWSFSVR_IsMwsfdSvrIdle */
extern void (*lbl_1_bss_13C)(const void *data, int size, void *output); /* mwPlyGetHdrInf */
extern int (*lbl_1_bss_138)(void *player); /* mwPlyGetNumAudioCh */
extern int (*lbl_1_bss_134)(void *player); /* mwPlyGetNumVideoCh */
extern void (*lbl_1_bss_130)(void *player, int mode); /* mwPlySetSyncMode */
extern void (*lbl_1_bss_12C)(void *player, int sync); /* mwPlySetFrmSync */
extern void (*lbl_1_bss_128)(void *player, int enabled); /* mwPlySetBpicSkip */
extern void (*lbl_1_bss_124)(void *player, int enabled); /* mwPlySetEmptyBpicSkip */
extern void (*lbl_1_bss_120)(void *player, int seconds); /* mwPlySetLimitTime */
extern void (*lbl_1_bss_11C)(void *player, int channel); /* mwPlySetVideoCh */
extern void (*lbl_1_bss_118)(void *player, const char *filename); /* mwPlyStartFnameLp */
extern void (*lbl_1_bss_114)(void *player); /* mwPlyReleaseLp */
extern void (*lbl_1_bss_110)(void *player, int partition, int file); /* mwPlyStartAfsLp */
extern void (*lbl_1_bss_10C)(void *player, const char *filename); /* mwPlyEntryFname */
extern void (*lbl_1_bss_108)(void *player); /* mwPlyStartSeamless */
extern void (*lbl_1_bss_104)(void *player); /* mwPlyReleaseSeamless */
extern void (*lbl_1_bss_100)(void *player, int loop); /* mwPlySetLpFlg */
extern void (*lbl_1_bss_FC)(void *player, int partition, int file); /* mwPlyEntryAfs */
extern int (*lbl_1_bss_F8)(void *player); /* mwPlyGetNumSlFiles */
extern const char *(*lbl_1_bss_F4)(void *player, int index); /* mwPlyGetSlFname */
extern void (*lbl_1_bss_F0)(void *player, int partition, int file); /* mwPlyStartAfs */
extern void (*lbl_1_bss_EC)(void *player, void *frame, void *output); /* mwPlyFxCnvFrmARGB8888 */
extern void (*lbl_1_bss_E8)(void *player, void *frame, void *output); /* mwPlyFxCnvFrmYUV422 */
extern void (*lbl_1_bss_E4)(void *player, void *frame, void *luma, void *chroma); /* mwPlyFxCnvFrmYUV422TwoPlane */
extern void (*lbl_1_bss_E0)(void *player, int width, int height); /* mwPlyFxSetOutBufSize */
extern void (*lbl_1_bss_DC)(void *player, s32 *width, s32 *height); /* mwPlyFxGetOutBufSize */
extern void (*lbl_1_bss_D8)(void *player, int mode); /* mwPlyFxSetCompoMode */
extern int (*lbl_1_bss_D4)(void *player); /* mwPlyFxGetCompoMode */
extern void (*lbl_1_bss_D0)(void *player, int value_a, int value_b, int flag); /* MWSFSFX_SetSfxParams */
extern void (*lbl_1_bss_CC)(void *player, int *value_a, int *value_b, int *flag); /* MWSFSFX_GetSfxParams */
extern void (*lbl_1_bss_C8)(void *player, void *frame, void *output); /* mwPlyFxCnvFrmZ16 */
extern void (*lbl_1_bss_C4)(void *player, void *frame, void *output); /* mwPlyFxCnvFrmZ32 */
extern void (*lbl_1_bss_C0)(void *player, f32 near_clip, f32 far_clip); /* MWSFSFX_ResetSfxState */
extern void (*lbl_1_bss_BC)(void *player, f32 *near_clip, f32 *far_clip); /* MWSFSFX_ClearSfxState */
extern void (*lbl_1_bss_B8)(void *buffer, int width, int height, void *output); /* mwPlyCalcYccPlaneFromBuf */
extern void *(*lbl_1_bss_B4)(void *player); /* mwPlyGetAdxtHn */
extern void *(*lbl_1_bss_B0)(void *player); /* mwPlyGetInputSj */
extern void *(*lbl_1_bss_AC)(void *player); /* mwPlyGetSfdHn */
extern void (*lbl_1_bss_A8)(void *(*malloc_fn)(void *, int), void (*free_fn)(void *, void *), void *object); /* mwPlySetMallocFn */

#endif
