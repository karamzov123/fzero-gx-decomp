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
extern void mwPlyFxCnvFrmYUV422TwoPlane(void *player, void *frame, void *luma, void *chroma);
extern void mwPlyFxSetOutBufSize(void *player, int width, int height);
extern void mwPlyFxGetOutBufSize(void *player, s32 *width, s32 *height);
extern void mwPlyFxSetCompoMode(void *player, int mode);
extern int mwPlyFxGetCompoMode(void *player);
extern void MWSFSFX_SetSfxParams(void *player, int value_a, int value_b, int flag);
extern void MWSFSFX_GetSfxParams(void *player, int *value_a, int *value_b, int *flag);
extern void mwPlyFxCnvFrmZ16(void *player, void *frame, void *output);
extern void mwPlyFxCnvFrmZ32(void *player, void *frame, void *output);
extern void MWSFSFX_ResetSfxState(void *player, f32 near_clip, f32 far_clip);
extern void MWSFSFX_ClearSfxState(void *player, f32 *near_clip, f32 *far_clip);
extern void mwPlyCalcYccPlaneFromBuf(void *buffer, int width, int height, void *output);
extern void *mwPlyGetAdxtHn(void *player);
extern void *mwPlyGetInputSj(void *player);
extern void *mwPlyGetSfdHn(void *player);
extern void mwPlySetMallocFn(void *(*malloc_fn)(void *, int), void (*free_fn)(void *, void *), void *object);


void _prolog(void) {
    lbl_1_bss_194 = mwPlyInitSfdFx;
    lbl_1_bss_190 = mwPlyFinishSfdFx;
    lbl_1_bss_188 = mwPlyCreateSofdec;
    lbl_1_bss_18C = mwPlyCalcWorkCprmSfd;
    lbl_1_bss_184 = mwPlyGetCurFrm;
    lbl_1_bss_180 = mwPlyRelCurFrm;
    lbl_1_bss_17C = MWSFD_WaitVsync;
    lbl_1_bss_178 = mwPlySetAudioCh;
    lbl_1_bss_174 = mwPlySetAudioSw;
    lbl_1_bss_170 = mwPlyGetMaxFrameCount;
    lbl_1_bss_16C = mwPlyIsNextFrmReady;
    lbl_1_bss_168 = mwPlyGetSyncMode;
    lbl_1_bss_164 = mwPlyGetFrmSync;
    lbl_1_bss_160 = mwPlyIsPaused;
    lbl_1_bss_15C = mwPlyGetPlyInf;
    lbl_1_bss_158 = mwPlyGetNumDropFrm;
    lbl_1_bss_154 = mwPlyGetNumSkipDec;

    lbl_1_bss_150 = mwPlyGetNumSkipDisp;
    lbl_1_bss_14C = mwPlyGetNumSkipEmptyB;
    lbl_1_bss_148 = mwPlyGetNumTotalDec;
    lbl_1_bss_144 = mwPlyGetNumDecPool;
    lbl_1_bss_140 = MWSFSVR_IsMwsfdSvrIdle;
    lbl_1_bss_13C = mwPlyGetHdrInf;
    lbl_1_bss_138 = mwPlyGetNumAudioCh;
    lbl_1_bss_134 = mwPlyGetNumVideoCh;
    lbl_1_bss_130 = mwPlySetSyncMode;
    lbl_1_bss_12C = mwPlySetFrmSync;
    lbl_1_bss_128 = mwPlySetBpicSkip;
    lbl_1_bss_124 = mwPlySetEmptyBpicSkip;
    lbl_1_bss_120 = mwPlySetLimitTime;
    lbl_1_bss_11C = mwPlySetVideoCh;
    lbl_1_bss_118 = mwPlyStartFnameLp;
    lbl_1_bss_114 = mwPlyReleaseLp;
    lbl_1_bss_110 = mwPlyStartAfsLp;

    lbl_1_bss_10C = mwPlyEntryFname;
    lbl_1_bss_108 = mwPlyStartSeamless;
    lbl_1_bss_104 = mwPlyReleaseSeamless;
    lbl_1_bss_100 = mwPlySetLpFlg;
    lbl_1_bss_FC = mwPlyEntryAfs;
    lbl_1_bss_F8 = mwPlyGetNumSlFiles;
    lbl_1_bss_F4 = mwPlyGetSlFname;
    lbl_1_bss_F0 = mwPlyStartAfs;
    lbl_1_bss_EC = mwPlyFxCnvFrmARGB8888;
    lbl_1_bss_E8 = mwPlyFxCnvFrmYUV422;
    lbl_1_bss_E4 = mwPlyFxCnvFrmYUV422TwoPlane;
    lbl_1_bss_E0 = mwPlyFxSetOutBufSize;
    lbl_1_bss_DC = mwPlyFxGetOutBufSize;
    lbl_1_bss_D8 = mwPlyFxSetCompoMode;
    lbl_1_bss_D4 = mwPlyFxGetCompoMode;
    lbl_1_bss_D0 = MWSFSFX_SetSfxParams;
    lbl_1_bss_CC = MWSFSFX_GetSfxParams;

    lbl_1_bss_C8 = mwPlyFxCnvFrmZ16;
    lbl_1_bss_C4 = mwPlyFxCnvFrmZ32;
    lbl_1_bss_C0 = MWSFSFX_ResetSfxState;
    lbl_1_bss_BC = MWSFSFX_ClearSfxState;
    lbl_1_bss_B8 = mwPlyCalcYccPlaneFromBuf;
    lbl_1_bss_B4 = mwPlyGetAdxtHn;
    lbl_1_bss_B0 = mwPlyGetInputSj;
    lbl_1_bss_AC = mwPlyGetSfdHn;
    lbl_1_bss_A8 = mwPlySetMallocFn;
}

/* --- rel/movie_module/_epilog.c --- */
void _epilog(void) {
}
