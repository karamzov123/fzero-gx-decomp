#ifndef SOFDEC_ADX_LIB_H
#define SOFDEC_ADX_LIB_H

#include "dol/cri_cvfs.h"
#include "sofdec/lsc.h"
#include "sofdec/adx_basic.h"
#include "sofdec/sj.h"
#include "sofdec/adxt.h"
#include "types.h"

typedef void (*ADXStreamEosCallback)(void *object);
typedef ADX_AMP *ADXAMP;
typedef struct CvFsObject CvFsObject;
typedef struct AdxSjeHandle AdxSjeHandle;
typedef void (*AdxErrCallback)(void *, const char *);
typedef struct ADXMThreadParams {
    s32 lock_priority;
    s32 safe_priority;
    s32 vsync_priority;
    s32 fs_priority;
    s32 main_priority;
    s32 mwidle_priority;
} ADXMThreadParams;

/* dol/adx/adx_crs.c */
void ADXCRS_Unlock(void);
void ADXCRS_Lock(void);
void ADXCRS_Init(void);
/* dol/adx/adx_dcd.c */
void ADX_SetDecodeSteAsMonoSw(u32 value);
/* dol/adx/adx_dcd5.c */
int ADX_DecodeSte4(const s8 *input, int num_samples, short *output_l, short delay_l[2], short *output_r, short delay_r[2],
    short coefficient0, short coefficient1, short *random_state, short random_multiplier, short random_increment);
int ADX_DecodeMono4(const s8 *input, int num_blocks, short *output, short delay[2], short coefficient0, short coefficient1,
    short *random_state, short random_multiplier, short random_increment);
/* dol/adx/adx_errs.c */
void ADXERR_ItoA2(s32 first_number, s32 second_number, signed char* string, s32 length);
void ADXERR_CallErrFunc2(const char *message1, const char *message2);
void ADXERR_CallErrFunc1(const char *message);
void ADXERR_Finish(void);
void ADXERR_Init(void);
/* dol/adx/adx_fcch.c */
void ADXF_Ocbi(void *address, s32 size);
/* dol/adx/adx_fini.c */
void ADXF_Finish(void);
void ADXF_Init(void);
/* dol/adx/adx_fs.c */
s32 ADXF_GetFnameRangeEx(s32 ptid, s32 flid, char *filename, void **directory, s32 *offset, s32 *sector_count);
void ADXF_ExecServer(void);
void ADXF_CloseAll(void);
/* dol/adx/adx_fsvr.c */
void ADXT_ExecFsSvr(void);
/* dol/adx/adx_gc.c */
void ADXGC_SetAdjsfreqFlg(ADXTHandle *adxt, s32 enabled);
/* dol/adx/adx_inis.c */
void ADXT_Finish(void);
void ADXT_Init(void);
/* dol/adx/adx_insh.c */
void ADXT_InsertHdrSfa(ADXTHandle *adxt, int channels, int sample_rate, int sample_count);
/* dol/adx/adx_mgc.c */
void ADXM_WaitVsync(void);
void ADXM_ExecMain(void);
void ADXM_Lock(void);
void ADXM_Unlock(void);
int ADXM_IsSetupThrd(void);
void ADXM_SetupThrd(ADXMThreadParams *params);
void ADXM_ShutdownThrd(void);
/* dol/adx/adx_rnaa.c */
void ADXRNA_SetAdjsfreqFlg(AXRNAHandle *rna, s32 enabled);
s32 ADXRNA_SetStmHdInfo(AXRNAHandle *rna, void *info);
void ADXRNA_SetTotalNumSmpl(AXRNAHandle *rna, s32 samples);
s32 ADXRNA_DiscardData(AXRNAHandle *rna, s32 samples);
void ADXRNA_SetBitPerSmpl(AXRNAHandle *rna, s32 bits);
void ADXRNA_SetOutPan(AXRNAHandle *rna, s32 channel, s32 pan);
void ADXRNA_SetOutVol(AXRNAHandle *rna, s32 volume);
void ADXRNA_SetSfreq(AXRNAHandle *rna, s32 rate);
void ADXRNA_SetNumChan(AXRNAHandle *rna, s32 channels);
void ADXRNA_ExecServer(void);
s32 ADXRNA_GetNumRoom(AXRNAHandle *rna);
s32 ADXRNA_GetNumData(AXRNAHandle *rna);
void ADXRNA_SetPlaySw(AXRNAHandle *rna, s32 enabled);
void ADXRNA_SetTransSw(AXRNAHandle *rna, s32 enabled);
void ADXRNA_Destroy(AXRNAHandle *rna);
AXRNAHandle *ADXRNA_Create(SJ **inputs, s32 max_channels, void *work);
void ADXRNA_EntryErrFunc(void (*callback)(void *object, const char *message), void *object);
void ADXRNA_Finish(void);
void ADXRNA_Init(void);
/* dol/adx/adx_sfa.c */
void SFA_Finish(void);
u32 SFA_Init(void);
/* dol/adx/adx_sjd.c */
void ADXSJD_RestoreSnapshot(AdxSjdHandle *handle);
void ADXSJD_TakeSnapshot(AdxSjdHandle *handle);
void *ADXSJD_GetSpsdInfo(AdxSjdHandle *handle);
s32 ADXSJD_GetDefPan(AdxSjdHandle *handle, s32 channel);
s32 ADXSJD_GetDefOutVol(AdxSjdHandle *handle);
s32 ADXSJD_GetLpEndOfst(AdxSjdHandle *handle);
s32 ADXSJD_GetLpEndPos(AdxSjdHandle *handle);
s32 ADXSJD_GetLpStartOfst(AdxSjdHandle *handle);
s32 ADXSJD_GetLpStartPos(AdxSjdHandle *handle);
s32 ADXSJD_GetNumLoop(AdxSjdHandle *handle);
s32 ADXSJD_GetTotalNumSmpl(AdxSjdHandle *handle);
s32 ADXSJD_GetBlkSmpl(AdxSjdHandle *handle);
s32 ADXSJD_GetOutBps(AdxSjdHandle *handle);
s32 ADXSJD_GetNumChan(AdxSjdHandle *handle);
s32 ADXSJD_GetSfreq(AdxSjdHandle *handle);
s32 ADXSJD_GetFormat(AdxSjdHandle *handle);
void ADXSJD_SetTrapDtLen(AdxSjdHandle *handle, s32 data_length);
void ADXSJD_SetTrapCnt(AdxSjdHandle *handle, s32 count);
void ADXSJD_SetTrapNumSmpl(AdxSjdHandle *handle, s32 num_samples);
void ADXSJD_EntryTrapFunc(AdxSjdHandle *handle, AdxSjdTrapCallback function, void *object);
void ADXSJD_SetDecPos(AdxSjdHandle *handle, s32 position);
s32 ADXSJD_GetDecNumSmpl(AdxSjdHandle *handle);
void ADXSJD_ExecServer(void);
void ADXSJD_ExecHndl(AdxSjdHandle *ch);
void ADXSJD_Stop(AdxSjdHandle *handle);
void ADXSJD_Start(AdxSjdHandle *handle);
void ADXSJD_TermSupply(AdxSjdHandle *handle);
void ADXSJD_SetMaxDecSmpl(AdxSjdHandle *handle, s32 num_samples);
void ADXSJD_SetInSj(AdxSjdHandle *handle, SJ *input);
s32 ADXSJD_GetStat(AdxSjdHandle *handle);
void ADXSJD_Destroy(AdxSjdHandle *handle);
AdxSjdHandle *ADXSJD_Create(SJ *input, s32 channel_count, SJ **output);
void ADXSJD_Finish(void);
void ADXSJD_Init(void);
/* dol/adx/adx_sje.c */
void ADXSJE_ExecServer(void);
void ADXSJE_Finish(void);
void ADXSJE_Init(void);
/* dol/adx/adx_stmc.c */
s32 ADXSTM_SetBufSize(ADXStream *stream, s32 minimum_size, s32 maximum_size);
void ADXSTM_ExecServer(void);
void ADXSTM_SetEos(ADXStream *stream, s32 sector_count);
void ADXSTM_Stop(ADXStream *stream);
void ADXSTM_StopNw(ADXStream *stream);
s32 ADXSTM_Start(ADXStream *stream);
s32 ADXSTM_Tell(ADXStream *stream);
u32 ADXSTM_Seek(ADXStream *stream, u32 position);
s32 ADXSTM_GetStat(ADXStream *stream);
void ADXSTM_ReleaseFile(ADXStream *stream);
void ADXSTM_ReleaseFileNw(ADXStream *stream);
void ADXSTM_BindFileNw(ADXStream *stream, const char *filename, void *directory, s32 file_offset, s32 file_sectors);
void ADXSTM_Destroy(ADXStream *stream);
ADXStream *ADXSTM_Create(SJ *sj, s32 priority);
void ADXSTM_Finish(void);
s32 ADXSTM_Init(void);
void ADXT_SetOutputMono(s32 value);
/* dol/adx/adx_sugc.c */
void ADXGC_SetupDvdFs(u32 *p);
/* dol/adx/adx_tlk.c */
s32 ADXT_InsertSilence(ADXTHandle *handle, s32 channels, s32 samples);
s32 ADXT_IsEndcode(const u8 *data, s32 size, s32 *end_size);
s32 ADXT_IsHeader(const u8 *data, s32 size, s32 *header_size);
void ADXT_SetTimeOfst(ADXTHandle *adxt, s32 time_offset);
s32 ADXT_DiscardSmpl(ADXTHandle *handle, s32 samples);
void ADXT_EntryErrFunc(void (*callback)(void *object, const char *message), void *object);
void ADXT_GetTranspose(ADXTHandle *handle, s32 *semitones, s32 *cents);
void ADXT_SetTranspose(ADXTHandle *handle, int semitones, int cents);
s32 ADXT_GetStatPause(ADXTHandle *object);
void ADXT_Pause(ADXTHandle *handle, s32 paused);
s32 ADXT_IsReadyPlayStart(ADXTHandle *adxt);
s32 ADXT_GetErrCode(ADXTHandle *adxt);
void ADXT_ExecServer(void);
void ADXT_SetAutoRcvr(ADXTHandle *adxt, s32 auto_recover);
void ADXT_SetSvrFreq(ADXTHandle *adxt, s32 frequency);
s32 ADXT_GetOutVol(ADXTHandle *adxt);
void ADXT_SetOutVol(ADXTHandle *adxt, s32 volume);
s32 ADXT_GetOutPan(ADXTHandle *adxt, s32 channel);
void ADXT_SetOutPan(ADXTHandle *handle, s32 channel, s32 pan);
int ADXT_GetNumChan(ADXTHandle *adxt);
int ADXT_GetSfreq(ADXTHandle *adxt);
s32 ADXT_GetNumSmpl(ADXTHandle *adxt);
void ADXT_GetTime(ADXTHandle *handle, s32 *count, s32 *scale);
int ADXT_GetStat(ADXTHandle *adxt);
void ADXT_Stop(ADXTHandle *handle);
void ADXT_StartSj(ADXTHandle *handle, SJ *input);
void adxt_start_stm(ADXTHandle *adxt, const char *filename, void *directory, s32 file_offset, s32 file_sectors);
void ADXT_Destroy(ADXTHandle *adxt);
ADXTHandle *ADXT_Create(s32 maximum_channels, void *work, s32 work_size);
/* dol/adx/adx_tlk2.c */
void ADXT_StartFname(ADXTHandle *adxt, const char *filename);
/* dol/adx/adx_tsvr.c */
void ADXT_ExecHndl(ADXTHandle *adxt);
/* dol/adx/cri_cvfs.c */
void cvFsEntryErrFunc(CvFsErrorCallback callback, void *object);
void cvFsExecServer(void);
void cvFsSetDefDev(char *name);

/* dol/adx/adx_dcd.c */
extern s32 adx_decode_ste_as_mono_sw;
/* dol/adx/adx_fsvr.c */
extern s32 adxt_fs_server_step[2];
/* dol/adx/adx_inis.c */
extern s32 adxt_vsync_cnt;
extern ADXTHandle adxt_obj[16];

/* dol/adx/adx_sje.c */
void ADXSJE_Destroy(AdxSjeHandle *encoder);
void ADXSJE_SetConfigSfa(AdxSjeHandle *encoder, s32 channels, s32 sample_rate, s32 sample_count);
void ADXSJE_Start(AdxSjeHandle *encoder);
void ADXSJE_Stop(AdxSjeHandle *encoder);

/* dol/adx/adx_sje.c */
AdxSjeHandle* ADXSJE_Create(s32 input_count, struct SJ** input, struct SJ* output);
/* dol/adx/cri_cvfs.c */
CvFsObject* cvFsOpen(const char* filename, void* parameter, int mode);
void cvFsClose(CvFsObject *handle);
int cvFsSeek(CvFsObject *handle, int offset, int origin);
int cvFsTell(CvFsObject *handle);
int cvFsGetStat(CvFsObject *handle);
int cvFsReqRd(CvFsObject *handle, int sectors, void *buffer);
void cvFsStopTr(CvFsObject *handle);

/* dol/adx/adx_amp.c */
void ADXAMP_SetSfreq(ADXAMP amp, s32 sfreq);
void ADXAMP_Stop(ADXAMP amp);
void ADXAMP_Start(ADXAMP amp);
void ADXAMP_Destroy(ADXAMP amp);

#endif
