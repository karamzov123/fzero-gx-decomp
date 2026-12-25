#ifndef SOFDEC_SFD_LIB_H
#define SOFDEC_SFD_LIB_H

#include "sofdec/sfd_config.h"
#include "sofdec/sftst.h"
#include "sofdec/sfd_frame.h"
#include "sofdec/sfd_mpv.h"
#include "sofdec/sfd_header.h"
#include "sofdec/sfd_header_inf.h"
#include "sofdec/sj.h"
#include "sofdec/mwply.h"
#include "types.h"
#include "sofdec/sfd_handle.h"

/* rel/movie_module/sfd_adxt.c */
int SFADXT_IsHeader(const u8 *data, int size, int *header_size);
void SFD_SetAdxtPara(SfdAdxtParameters *parameters);
/* rel/movie_module/sfd_aoap.c */
void SFD_SetOutPan(SfdHandle *handle, int channel, int pan);
int SFD_GetOutPan(SfdHandle *handle, int channel);
void SFD_SetOutVol(SfdHandle *handle, int volume);
int SFD_GetOutVol(SfdHandle *handle);
/* rel/movie_module/sfd_buf.c */
void SFBUF_Init(int *work);
void SFBUF_Finish(int *work);
int SFBUF_InitHn(SfdHandle *handle, SfdBufferState *buffers, SfdBufferCreateConfig *create);
void SFBUF_DestroySj(SfdHandle *handle);
int SFBUF_SetSupplySj(SfdHandle *handle, SfdBufferSupply *supply);
void SFBUF_SetUoch(SfdHandle *handle, int index, int channel, SfdBufferChannel *input);
void SFBUF_GetUoch(SfdHandle *handle, int index, int channel, SfdBufferChannel *output);
int SFBUF_RingGetWrite(SfdHandle *handle, int index, SfdBufferTransfer *transfer);
int SFBUF_RingGetRead(SfdHandle *handle, int index, SfdBufferTransfer *transfer);
int SFBUF_RingAddWrite(SfdHandle *handle, int index, int amount, int value);
int SFBUF_RingAddRead(SfdHandle *handle, int index, int amount);
void SFBUF_RingGetDlm(SfdHandle *handle, int index, u8 **position, u8 **end);
void SFBUF_RingSetDlm(SfdHandle *handle, int index, u8 *position, u8 *end);
int SFBUF_GetRingBufSiz(SfdHandle *handle, int index);
int SFBUF_GetRTot(SfdHandle *handle, int index);
int SFBUF_GetWTot(SfdHandle *handle, int index);
int SFBUF_RingGetSj(SfdHandle *handle, int index, SJ **output);
void SFBUF_AddRtotSj(SfdHandle *handle, int index, int amount);
int SFBUF_VfrmGetRead(SfdHandle *handle, int index, void **output);
int SFBUF_VfrmAddRead(SfdHandle *handle, int index, intptr_t frame);
int SFBUF_RingGetDataSiz(SfdHandle *handle, int index);
/* rel/movie_module/sfd_con.c */
void SFD_GetHdrInf(u8 *data, int size, SfdHeaderInf *inf);
int SFD_SetConcatPlay(SfdHandle *handle);
int SFCON_IsEndcodeSkip(SfdHandle *handle);
int SFCON_IsSystemEndcodeSkip(SfdHandle *handle);
int SFCON_IsVideoEndcodeSkip(SfdHandle *handle);
void SFCON_UpdateConcatTime(SfdHandle *handle, int concat_time);
int SFCON_WriteTotSmplQue(SfdHandle *handle, int samples, int sample_rate);
int SFCON_ReadTotSmplQue(SfdHandle *handle, int *samples, int *sample_rate);
/* rel/movie_module/sfd_hds.c */
void SFHDS_Init(void);
void SFHDS_Finish(void);
void SFHDS_InitFhd(SfdHeaderState *header);
void SFHDS_FinishFhd(SfdHeaderState *header);
s32 SFHDS_SetHdr(SfdHandle *handle, s32 stream_index, const u8 *data, s32 size, s32 *header_flag);
s32 SFHDS_IsSfdHeader(const u8 *data, s32 size);
void SFHDS_ReprocessHdr(SfdHandle *handle);
void sfhds_ParseRawHeader(SfdHeaderState *header);
s32 SFHDS_GetMuxVerNum(SfdHandle *handle);
s32 SFHDS_GetColType(SfdHandle *handle);
/* rel/movie_module/sfd_lib.c */
int SFD_IsVersionCompatible(const char *version, int handle_size);
int SFD_Finish(void);
int SFD_SetErrFn(SfdHandle *handle, SfdErrorFn callback, MwsPlayer *object);
/* rel/movie_module/sfd_mps.c */
int SFD_SetElementOutSj(SfdHandle *handle, int element_id, SJ *stream, SfmpsElementFn callback, void *argument);
int SFMPS_GetConcatCnt(SfdHandle *handle);
/* rel/movie_module/sfd_mpvf.c */
void SFMPVF_TermDec(SfdHandle *handle);
int SFMPVF_IsTermDec(SfdHandle *handle);
void SFMPVF_SetGopStat(SfdHandle *handle, int state);
int SFMPVF_GetNumFrm(SfdHandle *handle);
SfdMpvFrame *SFMPVF_AllocFrm(SfdHandle *handle);
void SFMPVF_FreeFrm(SfdMpvFrame *frame);
void SFMPVF_StbyFrm(SfdMpvFrame *frame);
void SFMPVF_RefStbyFrm(SfdMpvFrame *frame);
void SFMPVF_EndDrawFrm(SfdMpvFrame *frame);
void SFMPVF_EndRefFrm(SfdMpvFrame *frame);
SfdMpvFrame *SFMPVF_HoldFrm(SfdHandle *handle, int *last_frame);
int SFMPVF_IsNextFrmReady(SfdHandle *handle);
/* rel/movie_module/sfd_pl2.c */
int SFD_GetPaStat(SfdHandle *handle);
int SFD_Pause(SfdHandle *handle, int pause);
int SFPL2_Pause(SfdHandle *handle, int state);
int SFD_Standby(SfdHandle *handle);
int SFPL2_Standby(SfdHandle *handle);
int SFD_SetAudioCh(SfdHandle *handle, int channel);
int SFD_SetVideoCh(SfdHandle *handle, int channel);
/* rel/movie_module/sfd_ply.c */
void SFPLY_Init(void);
void SFD_VbIn(void);
int SFD_IsHnSvrWait(SfdHandle *handle);
int SFD_IsSvrWait(void);
int SFD_ExecOne(SfdHandle *handle);
SfdHandle *SFD_Create(SfdCreateConfig *create, const void *setup);
void SFPLY_AddDecPic(SfdHandle *handle, int count, int picture_type);
void SFPLY_AddSkipPic(SfdHandle *handle, int count, int picture_type);
int SFD_Destroy(SfdHandle *handle);
int SFD_Start(SfdHandle *handle);
int SFD_Stop(SfdHandle *handle);
int SFPLY_GetResetFlg(void);
int SFD_TermSupply(SfdHandle *handle);
int SFD_GetFrm(SfdHandle *handle, SfdVideoFrameInfo * *frame);
int SFD_RelFrm(SfdHandle *handle, SfdVideoFrameInfo *frame);
int SFD_SetSupplySj(SfdHandle *handle, SfdBufferSupply *supply);
/* rel/movie_module/sfd_pts.c */
void SFPTS_InitPtsQue(SfdPtsQueue *queue);
int SFPTS_WritePtsQue(SfdHandle *handle, int buffer, SfdPtsEntry *entry);
int SFPTS_ReadPtsQue(SfdHandle *handle, int buffer, uintptr_t position, SfdPtsEntry *output);
/* rel/movie_module/sfd_see.c */
void SFSEE_InitHn(SfdSeekState *state);
void SFSEE_FixAvPlay(SfdHandle *handle, int video_enabled, int audio_enabled);
void SFSEE_ExecServer(SfdHandle *handle);
/* rel/movie_module/sfd_set.c */
int SFD_GetHnStat(SfdHandle *handle);
int SFD_SetCond(SfdHandle *handle, int condition, intptr_t value);
int SFD_GetCond(SfdHandle *handle, int condition, intptr_t *value);
int SFD_GetStreamInf(SfdHandle *handle, SfdPlaybackSettings *output);
int SFD_GetPlyInf(SfdHandle *handle, SfdPlaybackRuntime *output);
int SFD_GetTrHn(SfdHandle *handle, int transport, void * *output);
int SFD_GetRawHeader(SfdHandle *handle, void **data, u32 *size);
/* rel/movie_module/sfd_tim.c */
void SFTIM_Init(SfdTimerLibraryWork *work, s32 vsync_frequency);
void SFTIM_Finish(SfdTimerLibraryWork *work);
void SFTIM_InitHn(SfdHandle *handle, SfdTimerState *state);
void SFTIM_InitTtu(SfdTimeUnit *unit, s32 value);
void SFTIM_UpdateItime(SfdTimerState *state, s32 time);
s32 SFTIM_GetNextItime(SfdTimerState *state, s32 time);
void SFTIM_VbIn(void);
s32 SFTIM_IsStagnant(SfdHandle *handle);
s32 SFTIM_GetAudioStartSample(SfdTimerState *state, s32 sample_rate);
s32 SFTIM_GetVideoStartSample(SfdTimerState *state, s32 sample_rate, s32 *active);
void SFTIM_SetStartTime(SfdTimerState *state, s32 value, s32 scale);
s32 SFD_GetTime(SfdHandle *handle, s32 *value, s32 *scale);
s32 SFTIM_GetTimeSub(SfdHandle *handle, s32 *value, s32 *scale);
s32 SFTIM_GetTime(SfdHandle *handle, s32 *value, s32 *scale);
s32 SFTIM_ChkRegularTime(SfdHandle *handle, s32 *value, s32 *scale);
int SFD_CmpTime(int lhs_value, int lhs_scale, int rhs_value, int rhs_scale);
void SFTIM_SetTimeFn(SfdHandle *handle, SfdTimeSourceFn callback, s32 index);
void SFTIM_Pause(SfdHandle *handle, s32 state);
void SFTIM_GetTimeOneFrmVideo(SfdHandle *handle, s32 *value, s32 *scale);
int SFD_GetFps(SfdHandle *handle, int *frame_rate);
s32 SFTIM_IsGetFrmTimeTunit(SfdHandle *handle, s32 value, s32 scale);
s32 SFTIM_IsVideoTerm(SfdHandle *handle);
s32 SFTIM_GetSpeed(SfdHandle *handle);
/* rel/movie_module/sfd_tmr.c */
void SFTMR_InitTsum(SfdTimerSummary *summary);
void SFTMR_AddTsum(SfdTimerSummary *summary, long long elapsed);
/* rel/movie_module/sfd_trn.c */
int SFTRN_Init(SfdTransportRegistry *registry, SfdTransportRegistry *source);
int SFTRN_Finish(SfdTransportRegistry *registry);
int SFTRN_InitHn(SfdHandle *handle, SfdTransportState *transports, SfdBufferCreateConfig *create, const void *buffer_setup);
/* rel/movie_module/sfd_tst.c */
void SFTST_SetTstFlg(SFTST_Work *work, int value);
void SFTST_SetTolerance(SFTST_Work *work, SFTST_Time *value);
void SFTST_SetExcessErr(SFTST_Work *work, SFTST_Time *value);
void SFTST_SetAdjStart(SFTST_Work *work, SFTST_Time *value);
void SFTST_SetAdjPoff(SFTST_Work *work, SFTST_Time *value);
void SFTST_SetMovaveRange(SFTST_Work *work, int value);
void SFTST_Pause(SFTST_Work *work, int value);
void SFTST_SetAdjFlg(SFTST_Work *work, int value);
void SFTST_GoNextFrame(SFTST_Work *work, SFTST_Time *elapsed);
void SFTST_Calc(SFTST_Work *work, SFTST_Time *master, SFTST_Time *sample, SFTST_Time *output);
/* rel/movie_module/sfd_uo.c */
int SFD_SetUsrSj(SfdHandle *handle, int channel, SJ *stream_joint, SfdBufferHandleFn callback);

/* rel/movie_module/sfd_ply.c */
extern const intptr_t SFPLY_cond_dfl[102];

/* rel/movie_module/sfd_adxt.c */
extern const SfdTransportInterface SFD_tr_ad_adxt;
extern int sfadxt_stat;
/* rel/movie_module/sfd_aoap.c */
extern const SfdTransportInterface SFD_tr_ao_auto_p;
/* rel/movie_module/sfd_lib.c */
int SFD_Init(SfdLibraryConfig *config);
/* rel/movie_module/sfd_mem.c */
extern const SfdTransportInterface SFD_tr_in_mem;
/* rel/movie_module/sfd_mps.c */
extern const SfdTransportInterface SFD_tr_sd_mps;
/* rel/movie_module/sfd_mpv.c */
extern const SfdTransportInterface SFD_tr_vd_mpv;
/* rel/movie_module/sfd_uo.c */
extern const SfdTransportInterface SFD_tr_uo;
/* rel/movie_module/sfd_vom.c */
extern const SfdTransportInterface SFD_tr_vo_manu;

#endif
