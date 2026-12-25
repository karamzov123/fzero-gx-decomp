#ifndef SOFDEC_MPV_LIB_H
#define SOFDEC_MPV_LIB_H

#include "sofdec/mwply.h"
#include "sofdec/sj.h"
#include "types.h"
#include "sofdec/mpv_context.h"

/* rel/movie_module/mpv_bdec.c */
void MPV_InitBlockDecode(MPVIndexWork *work);
/* rel/movie_module/mpv_cdec.c */
void MPVCDEC_ReconstructIntraRef(MPVContext *context);
void MPVCDEC_ReconstructIntra(MPVContext *context);
void MPVCDEC_ReconstructForwardRef(MPVContext *context);
void MPVCDEC_ReconstructForward(MPVContext *context);
void MPVCDEC_ReconstructBackward(MPVContext *context);
void MPVCDEC_ReconstructBidirect(MPVContext *context);
void MPVCDEC_SkipPMacroblocks(MPVContext *mpv, s32 n);
void MPVCDEC_SkipBMacroblocks(MPVContext *context, s32 count);
void MPVCDEC_GetMacroblockOffset(MPVContext *context, s32 index, MPVBlockOffsets *offset, MPVPlaneSet *planes);
void MPVCDEC_CalcMacroblockOffset(MPVContext *context, s32 index, MPVBlockOffsets *offsets, MPVPlaneSet *planes);
s32 MPVCDEC_IntraBlocks(MPVContext *context);
s32 MPVCDEC_NintraBlocks(MPVContext *context);
/* rel/movie_module/mpv_cmc.c */
void MPVCMC_InitSecondaryBlocks(MPVContext *context);
void MPVCMC_SetOutputStrides(MPVContext *context);
void MPVCMC_SetBlockCounts(MPVContext *context);
/* rel/movie_module/mpv_dec.c */
void mpvdec_DecodeIMacroblocks(MPVContext *context, SJ *stream);
void mpvdec_DecodePMacroblocks(MPVContext *context, SJ *stream);
void mpvdec_ResetMotionInfo(MPVMotionInfo *motion);
void mpvdec_ResetDcPredictors(MPVContext *context);
void mpvdec_DecodeBMacroblocks(MPVContext *context, SJ *stream);
void mpvdec_DecodeDMacroblocks(MPVContext *context, SJ *stream);
/* rel/movie_module/mpv_deli.c */
int MPV_CheckDelim(const u8 *data);
char *MPV_BsearchDelim(char *end, s32 length, u32 mask);
u8 *MPV_SearchDelim(const u8 *data, s32 size, u32 mask);
/* rel/movie_module/mpv_emp.c */
s32 MPV_CheckEmptyMacroblocks(const u8 *data, intptr_t length, s32 macroblock_count);
/* rel/movie_module/mpv_err.c */
void MPV_ResetGlobalErrInfo(void);
int MPV_SetErrCallback(MPVContext *handle, MPVErrorCallback callback, SfdHandle *object);
/* rel/movie_module/mpv_frm.c */
void MPV_FrmStub(void);
int MPV_DecFrame(void *handle, SJ *stream, MPVFrameBuffers *buffers);
int MPV_SkipToFrame(void *handle, SJ *sj);
/* rel/movie_module/mpv_get.c */
s32 MPV_GetPictureAttrs(MPVContext *movie, MPVPictureAttributes *picture);
s32 MPV_GetBitRate(MPVContext *movie, s32 *bit_rate);
int MPV_GetVbvInfo(MPVContext *movie, s32 *buffer_size, s32 *delay, s32 *buffer_fill);
int MPV_GetLinkFlags(MPVContext *movie, s32 *first, s32 *second);
/* rel/movie_module/mpv_hdec.c */
void MPV_SetUsrSj(MPVContext *context, s32 index, SJ *stream, void (*callback)(void *argument, s32 index), void *argument);
void MPV_SetPicUsrBuf(MPVContext *context, void *buffer, s32 capacity);
void MPV_GetPicUsr(MPVContext *context, void **buffer, s32 *size);
int MPVHDEC_DecHeader(void *handle, SJ *stream);
s32 MPVHDEC_DecHeaderMem(MPVContext *decoder, SJCK *header, s32 *result);
int MPVHDEC_DecPicture(MPVContext *context, SJ *stream);
/* rel/movie_module/mpv_lib.c */
s32 MPV_Init(s32 max_handles, void *work_buf);
void MPV_Finish(void);
MPVContext *MPV_Create(void);
void MPV_GetDecodeCounts(MPVContext *movie, s32 *decoded, s32 *skipped);
s32 MPV_Destroy(MPVContext *handle);
s32 MPV_SetCondition(MPVContext *movie, s32 index, intptr_t value);
/* rel/movie_module/mpv_m2v.c */
void MPVM2V_Init(void);
void MPVM2V_Finish(void);
void *MPVM2V_Create(void);
void MPVM2V_Destroy(void *);
int MPVM2V_DecHeader(struct MPVContext *context, struct SJ *stream);
int MPVM2V_DecFrame(struct MPVContext *context, struct SJ *stream, struct MPVFrameBuffers *buffers);
/* rel/movie_module/mpv_mc.c */
void MPVMC08_OneRef1p(MPVMCContext *context);
void MPVMC08_OneRefV2(MPVMCContext *context);
void MPVMC08_OneRefH2(MPVMCContext *context);
void MPVMC08_OneRefHV2(MPVMCContext *context);
/* rel/movie_module/mpv_mcy.c */
void MPVMC16_OneRef1p(MPVMCContext *context);
void MPVMC16_OneRefV2(MPVMCContext *context);
void MPVMC16_OneRefH2(MPVMCContext *context);
void MPVMC16_OneRefHV2(MPVMCContext *context);
/* rel/movie_module/mpv_umc.c */
void MPVUMC_InitFuncTables(void);
void MPVUMC_InitOutRfb(MPVContext *mpv);
void MPVUMC_Noop(MPVContext *context);
void MPVUMC_SetGqr(void);
void MPVUMC_ReconstructIntra(MPVContext *context);
void MPVUMC_ReconstructForward(MPVContext *context);
void MPVUMC_ReconstructBackward(MPVContext *context);
void MPVUMC_ReconstructBidirect(MPVContext *context);
void MPVUMC_SkipPMacroblocks(MPVContext *context, s32 count);
/* rel/movie_module/mpv_vlc.c */
void MPVVLC_SkipBMacroblocks(MPVContext *movie, s32 count);
void MPVVLC_GetMacroblockOffset(MPVContext *movie, s32 index, MPVBlockOffsets *offset, MPVPlaneSet *stride);
void MPVVLC_CalcMacroblockOffset(MPVContext *movie, s32 index, MPVBlockOffsets *out, MPVPlaneSet *strides);
s32 MPVVLC_IsVlcSizErr(void);
void MPVVLC_InitTables(u8 *vlc);

/* rel/movie_module/mpv_vlc.c */
extern s16 *mpvvlc_mbai_b_0;
extern s16 *mpvvlc_mbai_b_1;
extern s16 *mpvvlc_b_mbtype;
extern s16 *mpvvlc_cbp;
extern s16 *mpvvlc_mbai_i_0;
extern s16 *mpvvlc_mbai_i_1;
extern s16 *mpvvlc_motion_0;
extern s16 *mpvvlc_motion_1;
extern s16 *mpvvlc_mbai_p_0;
extern s16 *mpvvlc_mbai_p_1;
extern s16 *mpvvlc_p_mbtype;

/* rel/movie_module/mpv_mc.c */
void MPVMC08_ClearFuncTbl(MPVMCFunctionTable *param);
/* rel/movie_module/mpv_mcy.c */
void MPVMC16_ClearFuncTbl(MPVMCContext *context);

#endif
