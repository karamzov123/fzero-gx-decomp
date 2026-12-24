#include "msl/string.h"
#include "sofdec/sfd_handle.h"
#include "sofdec/sfd_mpv_tables.h"

/* sfd_mpv.c (CRI SFD): the transport that decodes the MPEG video. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

#define SFMPV_WORK(handle) ((SfdMpvFrameWork *)(handle)->transports[2].context)

/* Kinds of start code (MPV_CheckDelim) */
#define SFMPV_DELIM_SLICE 0x02
#define SFMPV_DELIM_PICTURE 0x04
#define SFMPV_DELIM_GROUP 0x08
#define SFMPV_DELIM_SEQUENCE 0x40
#define SFMPV_DELIM_END 0x80
#define SFMPV_DELIM_HEADERS 0xCC

extern u8 *MPV_SearchDelim(u8 *data, s32 size, u32 mask);
extern char *MPV_BsearchDelim(char *end, s32 length, u32 mask);
extern int MPV_CheckDelim(const u8 *data);
extern s32 MPV_Init(s32 max_handles, void *work_buf);
extern void MPV_Finish(void);
extern MPVContext *MPV_Create(void);
extern s32 MPV_Destroy(MPVContext *handle);
extern int MPV_SetErrCallback(MPVContext *handle, MPVErrorCallback callback, void *object);
extern s32 MPV_SetCondition(MPVContext *movie, s32 index, intptr_t value);
extern s32 MPV_CheckEmptyMacroblocks(const u8 *data, intptr_t length, s32 macroblock_count);
extern void MPV_SetPicUsrBuf(MPVContext *context, void *buffer, s32 capacity);
extern void MPV_GetPicUsr(MPVContext *context, void **buffer, s32 *size);
extern s32 MPVHDEC_DecHeaderMem(void *handle, SJCK *header, s32 *consumed);
extern int MPVHDEC_DecHeader(void *handle, SJ *stream);
extern int MPV_DecFrame(void *handle, SJ *stream, MPVFrameBuffers *buffers);
extern int MPV_SkipToFrame(void *handle, SJ *stream);
extern void MPV_GetDecodeCounts(const MPVContext *movie, s32 *decoded, s32 *skipped);
extern int MPV_GetLinkFlags(MPVContext *movie, s32 *closed, s32 *broken);
extern s32 MPV_GetPictureAttrs(MPVContext *movie, MPVPictureAttributes *picture);
extern s32 MPV_GetBitRate(MPVContext *movie, s32 *bit_rate);
extern int MPV_GetVbvInfo(MPVContext *movie, s32 *buffer_size, s32 *delay, s32 *buffer_fill);
extern u32 SJRBF_GetFlowCnt(SJ *stream, s32 channel, s32 direction);
extern void *MEM_Copy(void *dst, const void *src, u32 size);
extern void UTY_MemsetDword(u32 *dst, u32 value, u32 count);
extern s64 UTY_GetTmr(void);
extern int UTY_CmpTime(int a, int b, int c, int d);
extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern s32 UTY_MulDivRound(s32 a, s32 b, s32 c);
extern int SFMPVF_GetNumFrm(SfdHandle *handle);
extern int SFMPVF_IsNextFrmReady(SfdHandle *handle);
extern int SFMPVF_IsTermDec(SfdHandle *handle);
extern void SFMPVF_TermDec(SfdHandle *handle);
extern void SFMPVF_SetGopStat(SfdHandle *handle, int state);
extern SfdMpvFrame *SFMPVF_AllocFrm(SfdHandle *handle);
extern SfdMpvFrame *SFMPVF_HoldFrm(SfdHandle *handle, int *last_frame);
extern void SFMPVF_FreeFrm(SfdMpvFrame *frame);
extern void SFMPVF_StbyFrm(SfdMpvFrame *frame);
extern void SFMPVF_RefStbyFrm(SfdMpvFrame *frame);
extern void SFMPVF_EndDrawFrm(SfdMpvFrame *frame);
extern void SFMPVF_EndRefFrm(SfdMpvFrame *frame);
extern int SFBUF_GetRingBufSiz(SfdHandle *handle, int index);
extern int SFBUF_GetRTot(SfdHandle *handle, int index);
extern int SFBUF_GetWTot(SfdHandle *handle, int index);
extern void SFBUF_AddRtotSj(SfdHandle *handle, int index, int amount);
extern int SFBUF_RingGetSj(SfdHandle *handle, int index, SJ **output);
extern int SFBUF_RingGetRead(SfdHandle *handle, int index, SfdBufferTransfer *transfer);
extern int SFBUF_RingAddRead(SfdHandle *handle, int index, int amount);
extern int SFBUF_RingGetDataSiz(SfdHandle *handle, int index);
extern void SFBUF_RingGetDlm(SfdHandle *handle, int index, u8 **position, u8 **end);
extern void SFBUF_RingSetDlm(SfdHandle *handle, int index, u8 *position, u8 *end);
extern int SFPTS_ReadPtsQue(SfdHandle *handle, int buffer, uintptr_t position, SfdPtsEntry *output);
extern int SFTRN_IsSetup(SfdHandle *handle, int transport);
extern int SFCON_IsEndcodeSkip(SfdHandle *handle);
extern int SFCON_IsVideoEndcodeSkip(SfdHandle *handle);
extern int SFCON_ReadTotSmplQue(SfdHandle *handle, int *samples, int *sample_rate);
extern void SFCON_UpdateConcatTime(SfdHandle *handle, int concat_time);
extern void SFPLY_AddDecPic(SfdHandle *handle, int count, int picture_type);
extern void SFPLY_AddSkipPic(SfdHandle *handle, int count, int picture_type);
extern void SFTIM_InitTtu(SfdTimeUnit *unit, s32 value);
extern void SFTIM_UpdateItime(SfdTimerState *state, s32 time);
extern s32 SFTIM_GetNextItime(SfdTimerState *state, s32 time);
extern s32 SFTIM_GetTime(SfdHandle *handle, s32 *value, s32 *scale);
extern s32 SFTIM_GetSpeed(SfdHandle *handle);
extern void SFTMR_AddTsum(SfdTimerSummary *summary, long long elapsed);
extern s32 SFHDS_GetColType(SfdHandle *handle);
extern const SfdTransportInterface SFD_tr_ad_adxt; /* SFD_tr_ad_adxt */

int SFMPV_Init(SfdHandle *handle);                                         /* SFMPV_Init */
int SFMPV_Finish(SfdHandle *handle);                                         /* SFMPV_Finish */
int SFMPV_ExecServer(SfdHandle *handle);                                         /* SFMPV_ExecServer */
int SFMPV_Create(SfdHandle *handle);                                         /* SFMPV_Create */
int SFMPV_Destroy(SfdHandle *handle);                                         /* SFMPV_Destroy */
int SFMPV_Standby(SfdHandle *handle);                                         /* SFMPV_Standby */
int SFMPV_Start(SfdHandle *handle);                                         /* SFMPV_Start */
int SFMPV_Stop(SfdHandle *handle);                                         /* SFMPV_Stop */
int SFMPV_Pause(SfdHandle *handle, int state);                              /* SFMPV_Pause */
int SFMPV_GetWrite(SfdHandle *handle, void *transfer);                         /* SFMPV_GetWrite */
int SFMPV_AddWrite(SfdHandle *handle, intptr_t parameter, int value);          /* SFMPV_AddWrite */
int SFMPV_GetRead(SfdHandle *handle, void *frame);                            /* SFMPV_GetRead */
int SFMPV_AddRead(SfdHandle *handle, intptr_t parameter, int value);          /* SFMPV_AddRead */
int SFMPV_Seek(SfdHandle *handle, intptr_t parameter, int value);

int sfmpv_ExecServerSub(SfdHandle *handle);
int sfmpv_GetActiveSize(SfdHandle *handle, int *active_size, int *delimiter_type);
int sfmpv_NeedSafeDlmRefresh(SfdBufferTransfer *transfer, int current_type, const u8 *delimiter);
int sfmpv_DecodeOneUnit(SfdHandle *handle, int active_size, int delimiter_type, int *processed);
int sfmpv_DecodeHeader(SfdHandle *handle, SJCK *chunk, SJ *stream, int flag);
void sfmpv_DoReformTc(SfdHandle *handle, MPVPictureAttributes *picture, int pts, int group_changed);
void sfmpv_Pts2Tc(s32 value, s32 index, s32 drop, s32 offset, SfdTimeCode *out);
int sfmpv_InitFrmBuf(SfdHandle *handle, SfdPlaybackSettings *settings);
int sfmpv_IsFrmSkip(SfdHandle *handle, SJCK *chunk);
int sfmpv_DecodeFrm(SfdHandle *handle, SJ *stream);
int sfmpv_SetupDecFrm(SfdHandle *handle, MPVPictureAttributes *picture, MPVFrameBuffers *target, SfdMpvFrame **frame);
int sfmpv_InitWork(SfdHandle *handle, SfdMpvFrameWork *work);
void sfmpv_ErrFn(void *object, s32 error);
void sfmpv_SetFrmInf(SfdHandle *handle, SfdMpvFrame *frame, SfdVideoFrameInfo **output);

/* SFD_tr_vd_mpv */
const SfdTransportInterface SFD_tr_vd_mpv = {
    SFMPV_Init, SFMPV_Finish, SFMPV_ExecServer, SFMPV_Create, SFMPV_Destroy, SFMPV_Standby, SFMPV_Start,
    SFMPV_Stop, SFMPV_Pause, SFMPV_GetWrite, SFMPV_AddWrite, SFMPV_GetRead, SFMPV_AddRead, SFMPV_Seek,
};

/* .bss (declared in reverse order for -inline deferred) */
u8 sfmpv_mpv_work[MPV_WORK_SIZE(8)];       /* the decoder library's work */
SfdMpvParameters sfmpv_params;    /* what SFD_SetMpvParaTbl set, for the next handle */
u8 *sfmpv_reference_buffers[2];              /* reference buffers */
u8 *sfmpv_para_buffers[16];             /* frame buffers */
u32 sfmpv_globals;

void SFD_SetMpvParaTbl(SfdMpvParameters *parameters, void **reference_buffers, void **frame_buffers) {
    int i;

    sfmpv_params = *parameters;
    sfmpv_params.reference_buffer = 0;
    sfmpv_params.frame_buffer = 0;
    sfmpv_reference_buffers[0] = (u8 *)(((uintptr_t)reference_buffers[0] + 31) & ~31);
    sfmpv_reference_buffers[1] = (u8 *)(((uintptr_t)reference_buffers[1] + 31) & ~31);
    for (i = 0; i < 16; i++) {
        if (i < parameters->frame_count) {
            sfmpv_para_buffers[i] = (u8 *)(((uintptr_t)frame_buffers[i] + 31) & ~31);
        } else {
            sfmpv_para_buffers[i] = 0;
        }
    }
}

void SFD_CalcYccPlane(void *buffer, int width, int height, MPVPlaneSet *planes) {
    int aligned_width;
    int luma_blocks;
    int chroma_blocks;
    int aligned_height;

    aligned_width = ((width + 15) / 16) << 4;
    luma_blocks = (aligned_width + 31) / 32;
    chroma_blocks = (aligned_width / 2 + 31) / 32;
    planes->luma_stride = luma_blocks << 5;
    planes->chroma_stride = chroma_blocks << 5;
    aligned_height = ((height + 15) / 16) << 4;
    planes->planes[2] = buffer;
    planes->planes[0] = planes->planes[2] + aligned_height * (luma_blocks << 5);
    planes->planes[1] = planes->planes[0] + aligned_height / 2 * (chroma_blocks << 5);
}

/* REVIEW NOTE: inferred helper. SFD_SetMpvCond is exactly this and the server has the same code inlined. */
static inline int sfmpv_SetMpvCondCore(SfdHandle *handle, int condition, intptr_t value) {
    MPVContext *decoder;

    if (handle == 0) {
        decoder = 0;
    } else {
        if (SFLIB_CheckHn(handle) != 0) {
            return SFLIB_SetErr(0, 0xFF000181);
        }
        decoder = SFMPV_WORK(handle)->decoder;
    }
    if (condition == 5) {
        value = 0;
    }
    if (MPV_SetCondition(decoder, condition, value) != 0) {
        return SFLIB_SetErr(handle, 0xFF000F12);
    }
    return 0;
}

int SFD_SetMpvCond(SfdHandle *handle, int condition, intptr_t value) {
    return sfmpv_SetMpvCondCore(handle, condition, value);
}

int SFD_GetNumDecPool(SfdHandle *handle, int *count) {
    *count = 0;
    if (SFLIB_CheckHn(handle) != 0) {
        return SFLIB_SetErr(0, 0xFF000182);
    }
    *count = SFMPVF_GetNumFrm(handle);
    return 0;
}

int SFD_IsNextFrmReady(SfdHandle *handle) {
    if (SFLIB_CheckHn(handle) != 0) {
        SFLIB_SetErr(0, 0xFF000183);
        return 0;
    }
    return SFMPVF_IsNextFrmReady(handle);
}

int SFD_SetPicUsrBuf(SfdHandle *handle, void *buffer, int count, int element_size) {
    SfdPictureUserBuffer *user;
    int i;

    if (SFLIB_CheckHn(handle) != 0) {
        return SFLIB_SetErr(0, 0xFF000185);
    }
    user = &SFMPV_WORK(handle)->picture_user;
    user->buffer = buffer;
    user->count = count < 16 ? count : 16;
    user->element_size = element_size;
    user->current = buffer;
    user->current_size = 0;
    for (i = 0; i < user->count; i++) {
        user->frames[i].data = (u8 *)buffer + element_size * (i + 1);
        user->frames[i].size = 0;
    }
    return 0;
}

int SFMPV_Init(SfdHandle *handle) {
    s32 picture_size = sizeof(MPVPictureAttributes); /* A long, not an int: retail keeps the tests of the constants. */
    s32 header_size = sizeof(SfdRawHeader);
    int result;

    if (picture_size != 0x50) {
        result = SFLIB_SetErr(0, 0xFF000F1A);
    } else if (header_size > 0x204) {
        result = SFLIB_SetErr(0, 0xFF000F1A);
    } else {
        result = 0;
    }
    if (result != 0) {
        for (;;) {
        }
    }
    result = MPV_Init(8, sfmpv_mpv_work);
    if (result != 0) {
        return SFLIB_SetErr(0, result == 0xFF03FF05 ? 0xFF000F13 : 0xFF000F01);
    }
    memset(&sfmpv_params, 0, sizeof(sfmpv_params));
    memset(sfmpv_reference_buffers, 0, sizeof(sfmpv_reference_buffers));
    memset(sfmpv_para_buffers, 0, sizeof(sfmpv_para_buffers));
    sfmpv_globals = 0;
    return 0;
}

int SFMPV_Finish(SfdHandle *handle) {
    MPV_Finish();
    return 0;
}

int SFMPV_ExecServer(SfdHandle *handle) {
    return sfmpv_ExecServerSub(handle);
}

static inline int sfmpv_DecodeSomePic(SfdHandle *handle) {
    int result;
    int active_size;
    int processed;
    int delimiter_type;

    for (;;) {
        result = sfmpv_GetActiveSize(handle, &active_size, &delimiter_type);
        if (result != 0) {
            break;
        }
        result = sfmpv_DecodeOneUnit(handle, active_size, delimiter_type, &processed);
        if (result != 0) {
            break;
        }
        if (processed == 0) {
            break;
        }
    }
    return result;
}

static inline int sfmpv_IsEnoughData(SfdHandle *handle) {
    int buffer;
    SfdMpvFrameWork *work = SFMPV_WORK(handle);
    MPVContext *decoder = work->decoder;
    s32 bit_rate;
    int ring_size;

    if (SFBUF_GetTermFlg(handle, handle->transports[2].input_buffer) == 1) {
        return 1;
    }
    if (handle->header_state.processed != 0 && handle->header_state.video.fixed_flag == 0) {
        return 1;
    }
    MPV_GetBitRate(decoder, &bit_rate);
    if (bit_rate == 0x3FFFF) {
        return 1;
    }
    if (SFBUF_GetWTot(handle, 1) >= work->enough_data) {
        return 1;
    }
    buffer = SFTRN_IsSetup(handle, 1) == 0;
    ring_size = SFBUF_GetRingBufSiz(handle, buffer);
    if (SFBUF_GetWTot(handle, buffer) >= ring_size) {
        return 1;
    }
    return 0;
}

static inline int sfmpv_IsPrepared(SfdHandle *handle) {
    int frame_limit;
    int configured_limit;

    if (SFMPVF_IsTermDec(handle) != 0) {
        return 1;
    }
    frame_limit = handle->conditions[23];
    configured_limit = handle->create_config.frame_count;
    if (frame_limit == -1) {
        frame_limit = configured_limit;
    }
    if (configured_limit < frame_limit) {
        frame_limit = configured_limit;
    }
    if (SFMPVF_GetNumFrm(handle) >= frame_limit && sfmpv_IsEnoughData(handle) != 0) {
        return 1;
    }
    return 0;
}

static inline void sfmpv_ChkPrep(SfdHandle *handle) {
    int output_buffer = handle->transports[2].output_buffer;
    int input_buffer = handle->transports[2].input_buffer;

    if (SFBUF_GetPrepFlg(handle, output_buffer) != 1 && SFBUF_GetPrepFlg(handle, input_buffer) == 1) {
        if (sfmpv_IsPrepared(handle) != 0) {
            SFBUF_SetPrepFlg(handle, output_buffer, 1);
            if (handle->timer_state.output_start_time.value != 0x7FFFFFFF) {
                handle->timer_state.output_start_time.active = 1;
            }
        }
    }
}

/* sfmpv_ExecServerSub (GX's version has no user-header decode and no flow-count update) */
int sfmpv_ExecServerSub(SfdHandle *handle) {
    int result;
    int frame_count;

    if (SFSET_GetCond(handle, 5) == 0) {
        return 0;
    }
    if (SFBUF_GetTermFlg(handle, handle->transports[2].output_buffer) == 1) {
        return 0;
    }
    if (SFSET_GetCond(handle, 0x1C) != 0 && SFHDS_GetColType(handle) != -1) {
        sfmpv_SetMpvCondCore(handle, 5, 0);
    }
    result = sfmpv_DecodeSomePic(handle);
    sfmpv_ChkPrep(handle);
    frame_count = SFMPVF_GetNumFrm(handle);
    if (frame_count == -1 ||
        (SFMPVF_IsTermDec(handle) != 0 && frame_count == 1 && handle->playback_runtime.frame_outstanding != 0)) {
        SFBUF_SetTermFlg(handle, handle->transports[2].output_buffer, 1);
        if (handle->playback_runtime.decoded_pictures == 0) {
            SFSET_SetCond(handle, 5, 0);
        }
    }
    return result;
}

static inline const u8 *sfmpv_SearchTransferDelimiter(SfdBufferTransfer *transfer, int delimiter_mask, int *code) {
    u8 boundary[8];
    const u8 *delimiter;
    s32 tail;
    s32 head;
    int i;
    int found_code;

    delimiter = MPV_SearchDelim(transfer->chunks[0].data, transfer->chunks[0].len, delimiter_mask);
    if (delimiter != 0) {
        *code = MPV_CheckDelim(delimiter);
        return delimiter;
    }
    if (transfer->chunks[1].len == 0) {
        return 0;
    }
    tail = transfer->chunks[0].len < 3 ? transfer->chunks[0].len : 3;
    head = transfer->chunks[1].len < 3 ? transfer->chunks[1].len : 3;
    memcpy(boundary, transfer->chunks[0].data + transfer->chunks[0].len - tail, tail);
    memcpy(boundary + tail, transfer->chunks[1].data, head);
    for (i = 0; i < tail + head - 3; i++) {
        found_code = MPV_CheckDelim(boundary + i);
        if ((found_code & delimiter_mask) != 0) {
            *code = found_code;
            return transfer->chunks[0].data + transfer->chunks[0].len - tail + i;
        }
    }
    delimiter = MPV_SearchDelim(transfer->chunks[1].data, transfer->chunks[1].len, delimiter_mask);
    if (delimiter != 0) {
        *code = MPV_CheckDelim(delimiter);
        return delimiter;
    }
    return 0;
}

static inline int sfmpv_DelimiterOffset(const SfdBufferTransfer *transfer, const u8 *delimiter) {
    if (transfer->chunks[0].data <= delimiter && delimiter < transfer->chunks[0].data + transfer->chunks[0].len) {
        return delimiter - transfer->chunks[0].data;
    }
    if (transfer->chunks[1].data <= delimiter && delimiter < transfer->chunks[1].data + transfer->chunks[1].len) {
        return transfer->chunks[0].len + (delimiter - transfer->chunks[1].data);
    }
    return 0;
}

static inline const u8 *sfmpv_BsearchTransferDelimiter(const SfdBufferTransfer *transfer, int delimiter_mask, int *code) {
    const u8 *delimiter;

    if (transfer->chunks[1].len != 0) {
        u8 boundary[8];
        s32 tail;
        s32 head;
        int i;

        delimiter = (const u8 *)MPV_BsearchDelim((char *)transfer->chunks[1].data + transfer->chunks[1].len,
                                                        transfer->chunks[1].len, delimiter_mask);
        if (delimiter != 0) {
            *code = MPV_CheckDelim(delimiter);
            return delimiter;
        }
        tail = transfer->chunks[0].len < 3 ? transfer->chunks[0].len : 3;
        head = transfer->chunks[1].len < 3 ? transfer->chunks[1].len : 3;
        memcpy(boundary, transfer->chunks[0].data + transfer->chunks[0].len - tail, tail);
        memcpy(boundary + tail, transfer->chunks[1].data, head);
        for (i = 0; i < tail + head - 3; i++) {
            int found_code = MPV_CheckDelim(boundary + i);

            if ((found_code & delimiter_mask) != 0) {
                *code = found_code;
                return transfer->chunks[0].data + transfer->chunks[0].len - tail + i;
            }
        }
    }
    delimiter = (const u8 *)MPV_BsearchDelim((char *)transfer->chunks[0].data + transfer->chunks[0].len,
                                                    transfer->chunks[0].len, delimiter_mask);
    if (delimiter != 0) {
        *code = MPV_CheckDelim(delimiter);
        return delimiter;
    }
    return 0;
}

static inline int sfmpv_ChkRingSpace(SfdHandle *handle) {
    int buffer = handle->transports[2].input_buffer;

    if (SFBUF_GetRingBufSiz(handle, buffer) - SFBUF_RingGetDataSiz(handle, buffer) <
        handle->create_config.buffer.pack_size) {
        return SFLIB_SetErr(handle, 0xFF000F1C);
    }
    return 0;
}

/* sfmpv_GetActiveSize (GX's version has no has_data output) */
int sfmpv_GetActiveSize(SfdHandle *handle, int *active_size, int *delimiter_type) {
    int buffer = handle->transports[2].input_buffer;
    SfdBufferTransfer transfer;
    const u8 *delimiter;
    u8 *cached_delimiter;
    u8 *cached_end;
    u8 *transfer_end;
    int type;
    int result;
    int ignored_code;

    *active_size = 0;
    *delimiter_type = 0;
    result = SFBUF_RingGetRead(handle, buffer, &transfer);
    if (result != 0) {
        return result;
    }
    if (transfer.chunks[0].len == 0) {
        return 0;
    }
    type = 0;
    delimiter = sfmpv_SearchTransferDelimiter(&transfer, 0xCE, &type);
    if (delimiter != transfer.chunks[0].data) {
        if (delimiter != 0) {
            *active_size = sfmpv_DelimiterOffset(&transfer, delimiter);
        } else {
            int size = transfer.chunks[0].len + transfer.chunks[1].len - 3;

            *active_size = size < 0 ? 0 : size;
        }
        return 0;
    }
    *delimiter_type = type;
    *active_size = 4;
    if ((type & SFMPV_DELIM_END) != 0) {
        return 0;
    }
    SFBUF_RingGetDlm(handle, buffer, &cached_delimiter, &cached_end);
    if (sfmpv_NeedSafeDlmRefresh(&transfer, type, cached_delimiter) != 0) {
        cached_delimiter = 0;
        if (transfer.chunks[1].len == 0) {
            transfer_end = transfer.chunks[0].data + transfer.chunks[0].len;
        } else {
            transfer_end = transfer.chunks[1].data + transfer.chunks[1].len;
        }
        if (cached_end != transfer_end) {
            cached_end = transfer_end;
            cached_delimiter = (u8 *)sfmpv_BsearchTransferDelimiter(&transfer, SFMPV_DELIM_HEADERS, &ignored_code);
            SFBUF_RingSetDlm(handle, buffer, cached_delimiter, cached_end);
        }
    }
    if (cached_delimiter == 0) {
        return sfmpv_ChkRingSpace(handle);
    }
    switch (MPV_CheckDelim(cached_delimiter)) {
    case SFMPV_DELIM_GROUP:
        if ((type & SFMPV_DELIM_SEQUENCE) != 0) {
            const u8 *next = sfmpv_SearchTransferDelimiter(&transfer, SFMPV_DELIM_GROUP, &ignored_code);

            if (next == 0 || next == cached_delimiter) {
                return sfmpv_ChkRingSpace(handle);
            }
        }
        break;
    case SFMPV_DELIM_PICTURE:
        if ((type & (SFMPV_DELIM_SEQUENCE | SFMPV_DELIM_GROUP)) != 0) {
            const u8 *next = sfmpv_SearchTransferDelimiter(&transfer, SFMPV_DELIM_PICTURE, &ignored_code);

            if (next == 0 || next == cached_delimiter) {
                return sfmpv_ChkRingSpace(handle);
            }
        }
        break;
    case SFMPV_DELIM_SEQUENCE:
    case SFMPV_DELIM_END:
    default:
        break;
    }
    *active_size = sfmpv_DelimiterOffset(&transfer, cached_delimiter);
    return 0;
}

/* Whether the cached position of a start code is out of date */
int sfmpv_NeedSafeDlmRefresh(SfdBufferTransfer *transfer, int current_type, const u8 *delimiter) {
    u8 delimiter_bytes[4];
    int type;
    int ignored_code;

    if (delimiter == 0) {
        return 1;
    }
    if (delimiter == transfer->chunks[0].data) {
        return 1;
    }
    if ((uintptr_t)delimiter >= (uintptr_t)transfer->chunks[0].data &&
        (uintptr_t)delimiter < (uintptr_t)transfer->chunks[0].data + transfer->chunks[0].len) {
        int overflow = (int)((uintptr_t)delimiter + 4 - ((uintptr_t)transfer->chunks[0].data + transfer->chunks[0].len));

        if (overflow > 0) {
            if (overflow > transfer->chunks[1].len) {
                return 1;
            }
            memcpy(delimiter_bytes, delimiter, 4 - overflow);
            memcpy(delimiter_bytes + 4 - overflow, transfer->chunks[1].data, overflow);
        } else {
            memcpy(delimiter_bytes, delimiter, 4);
        }
    } else if ((uintptr_t)delimiter >= (uintptr_t)transfer->chunks[1].data &&
               (uintptr_t)delimiter < (uintptr_t)transfer->chunks[1].data + transfer->chunks[1].len) {
        int overflow = (int)((uintptr_t)delimiter + 4 - ((uintptr_t)transfer->chunks[1].data + transfer->chunks[1].len));

        if (overflow > 0) {
            return 1;
        }
        memcpy(delimiter_bytes, delimiter, 4);
    } else {
        return 1;
    }
    type = MPV_CheckDelim(delimiter_bytes);
    switch (type) {
    case SFMPV_DELIM_GROUP:
        if ((current_type & SFMPV_DELIM_SEQUENCE) != 0) {
            const u8 *next = sfmpv_SearchTransferDelimiter(transfer, SFMPV_DELIM_GROUP, &ignored_code);

            if (next == 0 || next == delimiter) {
                return 1;
            }
        }
        break;
    case SFMPV_DELIM_PICTURE:
        if ((current_type & (SFMPV_DELIM_SEQUENCE | SFMPV_DELIM_GROUP)) != 0) {
            const u8 *next = sfmpv_SearchTransferDelimiter(transfer, SFMPV_DELIM_PICTURE, &ignored_code);

            if (next == 0 || next == delimiter) {
                return 1;
            }
        }
        break;
    case SFMPV_DELIM_SEQUENCE:
    case SFMPV_DELIM_END:
        break;
    default:
        return 1;
    }
    return 0;
}

static inline void sfmpv_SkipEndcode(SfdHandle *handle, SJ *stream) {
    for (;;) {
        SJCK chunk;

        stream->interface->get_chunk(stream, 1, 4, &chunk);
        if (chunk.len == 4 && MPV_CheckDelim(chunk.data) == SFMPV_DELIM_END) {
            stream->interface->put_chunk(stream, 0, &chunk);
            SFBUF_AddRtotSj(handle, handle->transports[2].input_buffer, 4);
        } else {
            stream->interface->unget_chunk(stream, 1, &chunk);
            break;
        }
    }
}

static inline int sfmpv_GetAudioConcatTime(SfdHandle *handle) {
    SfdTimerState *timer = &handle->timer_state;
    int samples;
    int sample_rate;
    int concat_time;

    if (handle->create_config.buffer.transport_setup->entries[3] != &SFD_tr_ad_adxt) {
        samples = 0;
        sample_rate = 44100;
    } else if (SFCON_ReadTotSmplQue(handle, &samples, &sample_rate) == 0) {
        return -1;
    }
    {
        int scale = timer->initial_time.scale;

        timer->total_fields[0] += samples;
        concat_time = UTY_MulDiv(timer->total_fields[0], scale, sample_rate) - timer->concat_fields[1];
    }
    if (concat_time < 0) {
        concat_time = 0;
    }
    return concat_time;
}

static inline int sfmpv_CalcConcatTime(SfdTimeUnit *maximum, SfdTimeUnit *initial) {
    SfdTimeCode timecode;
    s32 value;
    s32 scale;

    if (maximum->active == 0) {
        return 0;
    }
    timecode = maximum->timecode;
    timecode.frame_offset++;
    SFTIM_Tc2Time(&timecode, &value, &scale);
    return value - initial->value;
}

static inline int sfmpv_UpdateConcatTime(SfdHandle *handle) {
    SfdMpvFrameWork *work = SFMPV_WORK(handle);
    SfdTimerState *timer = &handle->timer_state;
    int concat_time;

    if (SFSET_GetCond(handle, 6) == 0) {
        concat_time = sfmpv_CalcConcatTime(&timer->maximum_time, &timer->initial_time);
    } else {
        concat_time = sfmpv_GetAudioConcatTime(handle);
        if (concat_time < 0) {
            return -1;
        }
    }
    if (concat_time > 0) {
        SFCON_UpdateConcatTime(handle, concat_time);
        work->concat_count++;
    }
    SFTIM_InitTtu(&timer->initial_time, 0x7FFFFFFF);
    SFTIM_InitTtu(&timer->maximum_time, -1);
    work->delimiter_mask = SFMPV_DELIM_END | SFMPV_DELIM_SEQUENCE;
    return 0;
}

static inline int sfmpv_Concat(SfdHandle *handle, SJ *stream) {
    if (sfmpv_UpdateConcatTime(handle) == -1) {
        return -1;
    }
    sfmpv_SkipEndcode(handle, stream);
    return 0;
}

/* A decoder error counts only when the decoder took no data. */
static inline int sfmpv_ChkDecRet(SfdHandle *handle, int result, int consumed, int error_code) {
    int error;

    switch (result) {
    case 0:
        error = 0;
        break;
    case -2:
        if (consumed > 0) {
            error = 0;
        } else {
            error = SFLIB_SetErr(handle, -2);
        }
        break;
    case -3:
        if (consumed > 0) {
            error = 0;
        } else {
            error = SFLIB_SetErr(handle, -3);
        }
        break;
    case -1:
    default:
        error = SFLIB_SetErr(handle, error_code);
        break;
    }
    return error;
}

static inline int sfmpv_SkipFrm(SfdHandle *handle, SJ *stream) {
    SfdMpvFrameWork *work = SFMPV_WORK(handle);
    SfdTimerState *timer = &handle->timer_state;
    MPVContext *decoder = work->decoder;
    int flow_before;
    int consumed;
    int result;
    SfdTimeUnit *current = &timer->current_time;
    SfdTimeUnit *previous = &timer->video_start_time;

    if (current->value < timer->output_start_time.value) {
        *previous = *current;
    }
    flow_before = SJRBF_GetFlowCnt(stream, 0, 1);
    result = MPV_SkipToFrame(decoder, stream);
    consumed = SJRBF_GetFlowCnt(stream, 0, 1) - flow_before;
    result = sfmpv_ChkDecRet(handle, result, consumed, 0xFF000F07);
    SFBUF_AddRtotSj(handle, handle->transports[2].input_buffer, consumed);
    if (result != 0) {
        return result;
    }
    SFPLY_AddSkipPic(handle, 1, work->picture.picture_type);
    return 0;
}

static inline int sfmpv_IsTermDec(SfdHandle *handle, int active_size, int delimiter_type) {
    if (delimiter_type == SFMPV_DELIM_END) {
        return 1;
    }
    if (active_size <= 4 && SFBUF_GetTermFlg(handle, handle->transports[2].input_buffer) == 1) {
        return 1;
    }
    return 0;
}

static inline void sfmpv_GoDdelim(SfdHandle *handle, int delimiter_mask) {
    SfdBufferTransfer transfer;
    const u8 *delimiter;
    int ignored_code;
    int consumed;

    if (SFBUF_RingGetRead(handle, handle->transports[2].input_buffer, &transfer) != 0 || transfer.chunks[0].len == 0) {
        return;
    }
    delimiter = sfmpv_SearchTransferDelimiter(&transfer, delimiter_mask, &ignored_code);
    if (delimiter == 0) {
        int size = transfer.chunks[0].len + transfer.chunks[1].len;

        size -= 3;
        consumed = size > 0 ? size : 0;
    } else {
        consumed = sfmpv_DelimiterOffset(&transfer, delimiter);
    }
    SFBUF_RingAddRead(handle, handle->transports[2].input_buffer, consumed);
}

/* sfmpv_DecodeOneUnit */
int sfmpv_DecodeOneUnit(SfdHandle *handle, int active_size, int delimiter_type, int *processed) {
    SfdMpvFrameWork *work;
    SfdTimerState *timer = &handle->timer_state;
    SJ *stream;
    SJCK chunk;
    int result;
    int buffer;

    *processed = 0;
    work = SFMPV_WORK(handle);
    buffer = handle->transports[2].input_buffer;
    handle->playback_runtime.input_short = 0;
    if (work->delimiter_mask != SFMPV_DELIM_HEADERS) {
        delimiter_type &= SFMPV_DELIM_HEADERS;
    }
    result = SFBUF_RingGetSj(handle, buffer, &stream);
    if (result != 0) {
        return 0;
    }
    if ((delimiter_type & (SFMPV_DELIM_END | SFMPV_DELIM_SEQUENCE | SFMPV_DELIM_GROUP)) != 0) {
        SFMPVF_SetGopStat(handle, 1);
    }
    if (delimiter_type == SFMPV_DELIM_END) {
        SfdTimeUnit *snapshot = &timer->stream_time;

        buffer = handle->transports[2].input_buffer;
        if (handle->transports[2].end_position < 0) {
            handle->transports[2].end_position = SFBUF_GetRTot(handle, buffer) + 4;
        }
        if (snapshot->value < 0) {
            *snapshot = timer->maximum_time;
        }
    }
    if (delimiter_type == SFMPV_DELIM_END && SFCON_IsEndcodeSkip(handle) != 0) {
        if (sfmpv_Concat(handle, stream) == 0) {
            *processed = 1;
        }
    } else if (delimiter_type == SFMPV_DELIM_END && SFCON_IsVideoEndcodeSkip(handle) != 0) {
        sfmpv_SkipEndcode(handle, stream);
        *processed = 1;
    } else if (sfmpv_IsTermDec(handle, active_size, delimiter_type)) {
        SFMPVF_TermDec(handle);
    } else if (active_size <= 4) {
        handle->playback_runtime.input_short = 1;
    } else if ((delimiter_type & (SFMPV_DELIM_SEQUENCE | SFMPV_DELIM_GROUP | SFMPV_DELIM_PICTURE)) != 0) {
        SfdBufferTransfer transfer;

        if (SFBUF_RingGetRead(handle, handle->transports[2].input_buffer, &transfer) != 0) {
            chunk.data = 0;
            chunk.len = 0;
        } else {
            chunk = transfer.chunks[0];
        }
        result = sfmpv_DecodeHeader(handle, &chunk, stream, (delimiter_type & work->delimiter_mask) != 0);
        if (result != 0) {
            return result;
        }
        if ((delimiter_type & work->delimiter_mask) != 0) {
            work->delimiter_mask = SFMPV_DELIM_HEADERS;
        }
        *processed = 1;
    } else if ((delimiter_type & SFMPV_DELIM_SLICE) != 0) {
        if (timer->concat_fields[1] < 0) {
            return 0;
        }
        if (sfmpv_IsFrmSkip(handle, &chunk) != 0) {
            result = sfmpv_SkipFrm(handle, stream);
            if (result == 0) {
                *processed = 1;
            }
        } else {
            result = sfmpv_DecodeFrm(handle, stream);
        }
    } else if (delimiter_type != SFMPV_DELIM_END) {
        sfmpv_GoDdelim(handle, SFMPV_DELIM_HEADERS);
        *processed = 1;
    }
    return result;
}

static inline void sfmpv_GetPicTc(MPVPictureAttributes *picture, SfdTimeCode *timecode) {
    timecode->frame_rate_code = picture->frame_rate_code;
    timecode->drop_frame = picture->drop_frame_flag;
    timecode->hours = picture->time_code_hours;
    timecode->minutes = picture->time_code_minutes;
    timecode->seconds = picture->time_code_seconds;
    timecode->frames = picture->time_code_pictures;
    timecode->frame_offset = picture->temporal_reference;
}

/* The time stamp of the first picture of a group, from the time stamp of the packet this picture is in */
static inline void sfmpv_CalcPts(SfdHandle *handle, MPVPictureAttributes *picture, SfdMpvFrameWork *work,
                                 SfdPtsEntry *entry, int changed, int *pts) {
    int count;
    int rate;
    int span;

    rate = SFTIM_prate[picture->frame_rate_code];
    count = picture->temporal_reference;
    if (handle->timer_state.scr_base < 0) {
        *pts = entry->pts - UTY_MulDiv(count, 22500000, rate);
        handle->timer_state.scr_base = *pts > 0 ? *pts : 0;
    }
    span = entry->pts - handle->timer_state.scr_base;
    *pts = span > 0 ? span : 0;
    if (memcmp(&work->pts, entry, sizeof(entry->pts)) != 0) {
        work->pts = *entry;
        work->pts_group_pictures = 0;
        work->pts_temporal_reference = count;
        if (picture->picture_type == 3) {
            work->pts_last_picture = 1;
        } else {
            work->pts_last_picture = 0;
        }
    } else {
        if (changed != 0) {
            work->pts_group_pictures += work->pts_last_picture + 1;
            work->pts_last_picture = 0;
            work->pts_temporal_reference = 0;
        }
        span = count - work->pts_temporal_reference;
        work->pts_last_picture = work->pts_last_picture > span ? work->pts_last_picture : span;
        *pts += UTY_MulDiv(work->pts_group_pictures + span, 22500000, rate);
        *pts = *pts > 0 ? *pts : 0;
    }
}

static inline int sfmpv_GetPts(SfdHandle *handle, MPVPictureAttributes *picture, SJCK *chunk, SfdMpvFrameWork *frame_work) {
    int pts;
    int changed;
    int buffer;
    const u8 *delimiter;
    SfdPtsEntry entry;
    SfdMpvFrameWork *work;

    changed = frame_work->group_changed;
    work = SFMPV_WORK(handle);
    pts = -1;
    buffer = handle->transports[2].input_buffer;
    delimiter = MPV_SearchDelim(chunk->data, chunk->len, SFMPV_DELIM_PICTURE);
    if (delimiter != 0) {
        SFPTS_ReadPtsQue(handle, buffer, (uintptr_t)delimiter, &entry);
        if (entry.pts >= 0) {
            sfmpv_CalcPts(handle, picture, work, &entry, changed, &pts);
        }
    }
    return pts;
}

static inline int sfmpv_IsPastMaximum(SfdHandle *handle, MPVPictureAttributes *picture) {
    SfdTimeCode timecode;
    s32 value;
    s32 maximum;
    s32 scale;
    int count;

    if (handle->timer_state.maximum_time.active == 0) {
        return 0;
    }
    sfmpv_GetPicTc(picture, &timecode);
    SFTIM_Tc2Time(&timecode, &value, &scale);
    SFTIM_Tc2Time(&handle->timer_state.maximum_time.timecode, &maximum, &scale);
    count = scale * SFSET_GetCond(handle, 0x35);
    if (value <= maximum) {
        return 1;
    }
    if (value >= maximum + count) {
        return 1;
    }
    return 0;
}

/* The seek work of the video, for the first of the joined movies only */
static inline SfdSeeVideo *sfmpv_GetSeeInf(SfdHandle *handle) {
    SfdSeeWork *seek = handle->seek_state.work;
    SfdMpvFrameWork *work = SFMPV_WORK(handle);

    if (seek == 0) {
        return 0;
    }
    if (work->concat_count > 0) {
        return 0;
    }
    return &seek->video;
}

static inline void sfmpv_SaveSeeInf(SfdHandle *handle, SJCK *chunk, int bit_rate) {
    SfdSeeVideo *video = sfmpv_GetSeeInf(handle);
    SfdRawHeader *header;
    int size;

    if (video != 0 && video->active == 0) {
        header = &video->raw_header;
        size = chunk->len;
        header->size = size < 0x200 ? size : 0x200;
        MEM_Copy(header->data, chunk->data, header->size);
        if (bit_rate == 0x3FFFF) {
            video->byte_rate = 0;
            video->fixed_flag = 0;
        } else {
            video->byte_rate = bit_rate * 50;
            video->fixed_flag = 1;
        }
        video->initial_time = handle->timer_state.initial_time;
        video->active = 1;
    }
}

static inline void sfmpv_SetHdrInf(SfdPlaybackSettings *settings, MPVPictureAttributes *picture, int bit_rate,
                                   int buffer_size) {
    settings->video_values[0] = picture->width;
    settings->video_values[1] = picture->height;
    settings->video_values[2] = picture->macroblocks_per_row;
    settings->video_values[3] = picture->macroblock_rows;
    settings->frame_rate_code = picture->frame_rate_code;
    settings->video_values[4] = bit_rate;
    settings->stream_values[2] = buffer_size;
}

static inline void sfmpv_ReformTc(SfdHandle *handle, MPVPictureAttributes *picture, int pts, int changed) {
    int ready = SFSET_GetCond(handle, 0x34);

    if (ready == 0 && (pts >= 0 || (changed != 0 && sfmpv_IsPastMaximum(handle, picture)))) {
        SFSET_SetCond(handle, 0x34, 1);
        ready = 1;
    }
    if (ready == 1) {
        sfmpv_DoReformTc(handle, picture, pts, changed);
    }
}

static inline int sfmpv_FirstHeader(SfdHandle *handle, MPVContext *decoder, MPVPictureAttributes *picture, SJCK *chunk) {
    SfdPlaybackSettings *settings;
    SfdMpvFrameWork *work;
    s32 bit_rate;
    s32 buffer_size;
    s32 delay;
    s32 buffer_fill;
    s32 limit;

    settings = &handle->playback_settings;
    work = SFMPV_WORK(handle);
    if (settings->video_values[4] != 0) {
        return 0;
    }
    if (MPV_GetBitRate(decoder, &bit_rate) != 0) {
        return SFLIB_SetErr(handle, 0xFF000F16);
    }
    MPV_GetVbvInfo(decoder, &buffer_size, &delay, &buffer_fill);
    if (SFSET_GetCond(handle, 0x3C) == 0) {
        work->enough_data = 0;
    } else {
        limit = SFBUF_GetRingBufSiz(handle, 1);
        if (buffer_fill == -1) {
            buffer_fill = buffer_size;
        }
        work->enough_data = buffer_fill < limit ? buffer_fill : limit;
    }
    sfmpv_SaveSeeInf(handle, chunk, bit_rate);
    sfmpv_SetHdrInf(settings, picture, bit_rate, buffer_size);
    return sfmpv_InitFrmBuf(handle, settings);
}

static inline void sfmpv_UpdateTtu(SfdHandle *handle, MPVPictureAttributes *picture) {
    SfdTimerState *timer;
    SfdTimeUnit *maximum;
    SfdTimeUnit *current;
    SfdTimeCode timecode;
    s32 value;
    s32 scale;

    timer = &handle->timer_state;
    maximum = &timer->maximum_time;
    current = &timer->current_time;
    sfmpv_GetPicTc(picture, &timecode);
    SFTIM_Tc2Time(&timecode, &value, &scale);
    current->timecode = timecode;
    current->value = value - timer->initial_time.value;
    current->scale = scale;
    current->active = 1;
    if (maximum->value <= current->value) {
        *maximum = *current;
    }
}

int sfmpv_DecodeHeader(SfdHandle *handle, SJCK *chunk, SJ *stream, int flag) {
    SfdMpvFrameWork *work;
    MPVContext *decoder;
    MPVPictureAttributes *picture;
    SfdTimeCode start;
    int before;
    int consumed;
    int error;
    int pts;
    s32 start_scale;
    s32 start_value;

    work = SFMPV_WORK(handle);
    decoder = work->decoder;
    picture = &work->picture;
    MPV_SetPicUsrBuf(decoder, work->picture_user.current, work->picture_user.element_size);
    before = SJRBF_GetFlowCnt(stream, 0, 1);
    error = MPVHDEC_DecHeader(decoder, stream);
    consumed = (int)SJRBF_GetFlowCnt(stream, 0, 1) - before;
    error = sfmpv_ChkDecRet(handle, error, consumed, 0xFF000F04);
    SFBUF_AddRtotSj(handle, handle->transports[2].input_buffer, consumed);
    if (error != 0) {
        return error;
    }
    MPV_GetPicUsr(decoder, 0, (s32 *)&work->picture_user.current_size);
    if (MPV_GetPictureAttrs(decoder, picture) != 0) {
        return SFLIB_SetErr(handle, 0xFF000F05);
    }
    if (work->group_count != picture->group_count) {
        work->group_count = picture->group_count;
        work->group_changed = 1;
    } else {
        work->group_changed = 0;
    }
    pts = sfmpv_GetPts(handle, picture, chunk, work);
    if (flag == 0) {
        return 0;
    }
    sfmpv_ReformTc(handle, picture, pts, work->group_changed);
    if (handle->timer_state.initial_time.active == 0) {
        sfmpv_GetPicTc(picture, &start);
        start.frame_offset = 0;
        SFTIM_Tc2Time(&start, &start_value, &start_scale);
        handle->timer_state.initial_time.timecode = start;
        handle->timer_state.initial_time.value = start_value;
        handle->timer_state.initial_time.scale = start_scale;
        handle->timer_state.initial_time.active = 1;
    }
    sfmpv_UpdateTtu(handle, picture);
    return sfmpv_FirstHeader(handle, decoder, picture, chunk);
}

static inline void sfmpv_SetPicTc(MPVPictureAttributes *picture, SfdTimeCode *timecode) {
    picture->time_code_hours = timecode->hours;
    picture->time_code_minutes = timecode->minutes;
    picture->time_code_seconds = timecode->seconds;
    picture->time_code_pictures = timecode->frames;
}

/* The time code of the next frame.
 * REVIEW NOTE: inferred helper.  This file has one site; later versions of the library have the same
 * code at two, and the CC0 Shadow the Hedgehog source writes it as a helper. */
static inline void sfmpv_NextTc(SfdTimeCode *source, int frame_rate_code, int drop_frame, SfdTimeCode *timecode) {
    int hours;
    int minutes;
    int seconds;
    int frame;
    int fps_round;

    fps_round = sfmpv_round_frame_rates[frame_rate_code];
    frame = source->frames + source->frame_offset + 1;
    seconds = source->seconds;
    minutes = source->minutes;
    hours = source->hours;
    seconds += frame / fps_round;
    frame %= fps_round;
    minutes += seconds / 60;
    seconds %= 60;
    hours += minutes / 60;
    minutes %= 60;
    if (drop_frame != 0 && seconds == 0 && minutes % 10 != 0 && (frame == 0 || frame == 1)) {
        frame = 2;
    }
    timecode->hours = hours;
    timecode->minutes = minutes;
    timecode->seconds = seconds;
    timecode->frames = frame;
}

/* sfmpv_DoReformTc */
void sfmpv_DoReformTc(SfdHandle *handle, MPVPictureAttributes *picture, int pts, int group_changed) {
    int frame_rate_code;
    SfdTimeCode timecode;
    SfdTimeCode *source;
    int drop_frame;
    int temporal_reference;
    SfdTimerState *timer;
    timer = &handle->timer_state;
    source = &timer->maximum_time.timecode;
    frame_rate_code = picture->frame_rate_code;
    drop_frame = picture->drop_frame_flag;
    temporal_reference = picture->temporal_reference;

    if (group_changed != 0 && pts >= 0) {
        sfmpv_Pts2Tc(pts, frame_rate_code, drop_frame, temporal_reference, &timecode);
        sfmpv_SetPicTc(picture, &timecode);
    } else if (timer->maximum_time.active == 0) {
        if (handle->seek_state.work == 0) {
            picture->drop_frame_flag = 0;
            picture->time_code_hours = 0;
            picture->time_code_minutes = 0;
            picture->time_code_seconds = 0;
            picture->time_code_pictures = 0;
        } else {
            return;
        }
    } else if (group_changed != 0) {
        sfmpv_NextTc(source, frame_rate_code, drop_frame, &timecode);
        sfmpv_SetPicTc(picture, &timecode);
    } else {
        sfmpv_SetPicTc(picture, source);
    }
}

void sfmpv_Pts2Tc(s32 value, s32 index, s32 drop, s32 offset, SfdTimeCode *out) {
    s32 rate;
    s32 scale;
    s32 frames;
    s32 fraction;
    s32 seconds;
    s32 rem;
    s32 minutes;
    s32 hours;
    s32 blocks;
    rate = sfmpv_round_frame_rates[index];
    scale = SFTIM_prate[index];
    frames = UTY_MulDivRound(value, scale, 22500000) - offset;
    frames = frames > 0 ? frames : 0;
    if (drop && (scale == 29970 || scale == 59940)) {
        const SfdDropFrameTiming *table = scale == 29970 ? &sfmpv_drop_frame_timing_29970 : &sfmpv_drop_frame_timing_59940;
        hours = frames / table->frames_per_hour;
        rem = frames % table->frames_per_hour;
        blocks = rem / table->frames_per_block;
        rem %= table->frames_per_block;
        if (rem < table->frames_first_minute) {
            minutes = 0;
            seconds = rem / table->frames_per_second;
            fraction = rem % table->frames_per_second;
        } else {
            rem -= table->frames_first_minute;
            minutes = rem / table->frames_per_drop_minute + 1;
            rem %= table->frames_per_drop_minute;
            if (rem < table->frames_first_second) {
                seconds = 0;
                fraction = rem + table->dropped_frames;
            } else {
                rem -= table->frames_first_second;
                seconds = rem / table->frames_per_second + 1;
                fraction = rem % table->frames_per_second;
            }
        }
        minutes += table->minutes_per_block * blocks;
    } else {
        seconds = frames / rate;
        fraction = frames % rate;
        minutes = seconds / 60;
        seconds %= 60;
        hours = minutes / 60;
        minutes %= 60;
    }
    out->hours = hours;
    out->minutes = minutes;
    out->seconds = seconds;
    out->frames = fraction;
}

static inline void sfmpv_InitFrame(SfdMpvFrame *frame, u8 **frame_buffer) {
    frame->state = 0;
    frame->frame_buffer = *frame_buffer;
    frame->time_value = 0;
    frame->time_scale = 1;
    frame->error_count = 0;
    frame->recovered_count = 0;
    frame->concat_count = 0;
    frame->stream_time_value = 0;
    frame->total_time_value = 0;
    UTY_MemsetDword((u32 *)&frame->picture, -1, sizeof(frame->picture) / sizeof(u32));
}

static inline void sfmpv_InitSavedFrames(SfdMpvFrameWork *work, SfdMpvFrame *frame) {
    int i;

    for (i = 0; i < 2; i++, frame++) {
        sfmpv_InitFrame(frame, &work->reference_buffers[i]);
    }
}

static inline void sfmpv_InitDecodedFrames(SfdMpvFrameWork *work, SfdMpvFrame *frame, int count) {
    int i;

    for (i = 0; i < count; i++, frame++) {
        sfmpv_InitFrame(frame, &work->frame_buffers[i]);
    }
}

static inline int sfmpv_CalcFrameSize(int width, int height) {
    int aligned_width = ((width + 15) / 16) * 16;
    int aligned_height = ((height + 15) / 16) * 16;
    int luma_size = aligned_height * (((aligned_width + 31) / 32) * 32);
    int chroma_size = (aligned_height / 2) * ((((aligned_width / 2) + 31) / 32) * 32);

    return luma_size + chroma_size * 2 + 0x20;
}

static inline void sfmpv_SetPlane(u8 **buffer, int luma_stride, int chroma_stride, int luma_size, int chroma_size,
                                  MPVPlaneSet *plane) {
    plane->luma_stride = luma_stride;
    plane->chroma_stride = chroma_stride;
    plane->planes[2] = *buffer;
    plane->planes[0] = plane->planes[2] + luma_size;
    plane->planes[1] = plane->planes[0] + chroma_size;
}

/* Divides the buffers into frames of the size that the stream has. */
int sfmpv_InitFrmBuf(SfdHandle *handle, SfdPlaybackSettings *settings) {
    SfdMpvFrameWork *work = SFMPV_WORK(handle);
    u8 *frame_buffer;
    int frame_size;
    int configured_width = work->parameters.width;
    int configured_height = work->parameters.height;
    int width;
    int height;
    int aligned_width;
    int aligned_height;
    int luma_stride;
    int chroma_stride;
    int luma_size;
    int chroma_size;
    int configured_size;
    int requested_count = work->parameters.frame_count;
    int frame_count;
    int decoded_count;
    int i;
    u8 *reference_buffer;
    SfdMpvFrame *frames = work->frames;

    width = settings->video_values[0];
    height = settings->video_values[1];
    aligned_width = ((width + 15) / 16) * 16;
    aligned_height = ((height + 15) / 16) * 16;
    luma_stride = ((aligned_width + 31) / 32) * 32;
    chroma_size = (aligned_height / 2) * (chroma_stride = (((aligned_width / 2) + 31) / 32) * 32);
    luma_size = aligned_height * luma_stride;
    frame_size = luma_size + chroma_size * 2 + 0x20;
    configured_size = sfmpv_CalcFrameSize(configured_width, configured_height);
    if (frame_size * 2 > configured_size * 2) {
        return SFLIB_SetErr(handle, 0xFF000F17);
    }
    frame_buffer = work->parameters.frame_buffer;
    if (frame_buffer == 0) {
        frame_count = requested_count;
    } else {
        int available_size = requested_count * configured_size;
        int used_size = frame_size;

        for (frame_count = 1; frame_count <= 16; frame_count++) {
            if (used_size > available_size) {
                frame_count--;
                break;
            }
            used_size += frame_size;
        }
        if (frame_count < requested_count) {
            return SFLIB_SetErr(handle, 0xFF000F17);
        }
        reference_buffer = work->parameters.reference_buffer;
        work->reference_buffers[0] = reference_buffer;
        work->reference_buffers[1] = reference_buffer + frame_size;
        for (i = 0; i < frame_count; i++) {
            work->frame_buffers[i] = frame_buffer + i * frame_size;
        }
    }
    sfmpv_SetPlane(&work->reference_buffers[0], luma_stride, chroma_stride, luma_size, chroma_size, &work->planes[0]);
    sfmpv_SetPlane(&work->reference_buffers[1], luma_stride, chroma_stride, luma_size, chroma_size, &work->planes[1]);
    if (handle->create_config.video_output_format == 3) {
        decoded_count = frame_count < 14 ? frame_count : 14;
        work->frame_count = decoded_count + 2;
        sfmpv_InitSavedFrames(work, frames);
        sfmpv_InitDecodedFrames(work, frames + 2, decoded_count);
        work->reference_frames[0] = SFMPVF_AllocFrm(handle);
        work->reference_frames[1] = SFMPVF_AllocFrm(handle);
    } else {
        decoded_count = frame_count < 16 ? frame_count : 16;
        work->frame_count = decoded_count;
        sfmpv_InitDecodedFrames(work, frames, decoded_count);
    }
    return 0;
}

/* The picture is before the position of the seek. */
static inline int sfmpv_IsBeforeSeek(SfdHandle *handle) {
    SfdTimerState *timer = &handle->timer_state;
    SfdTimeUnit *current = &timer->current_time;
    SfdTimeUnit *output_start = &timer->output_start_time;

    if (handle->seek_state.request.position < 0) {
        return 0;
    }
    if (output_start->active != 0) {
        return 0;
    }
    if (UTY_CmpTime(handle->seek_state.request.position, handle->seek_state.request.position_scale, current->value,
                    current->scale) != 0) {
        return 0;
    }
    return 1;
}

/* The conditions turn decoding off for this picture type. */
static inline int sfmpv_IsTypeOff(SfdHandle *handle, int picture_type) {
    int enabled;

    switch (picture_type) {
    case 1:
        enabled = handle->conditions[2];
        break;
    case 2:
        enabled = handle->conditions[3];
        break;
    case 3:
        enabled = handle->conditions[4];
        break;
    default:
        return 1;
    }
    if (enabled == 0) {
        return 1;
    }
    return 0;
}

static inline int sfmpv_IsEmptyBpic(SfdHandle *handle, SJCK *chunk, int picture_type) {
    int result;

    if (picture_type != 3) {
        return 0;
    }
    if (SFSET_GetCond(handle, 7) != 0) {
        return 0;
    }
    result = MPV_CheckEmptyMacroblocks(chunk->data, chunk->len,
                                       handle->playback_settings.video_values[2] * handle->playback_settings.video_values[3]);
    if (0 != result) {
        handle->playback_runtime.empty_macroblock_pictures++;
    }
    return result;
}

static inline int sfmpv_GetLinkState(SfdHandle *handle) {
    return SFMPV_WORK(handle)->link_state;
}

/* A picture that this one refers to was skipped. */
static inline int sfmpv_IsLinkLost(SfdHandle *handle, int picture_type) {
    int state = sfmpv_GetLinkState(handle);
    int result = 0;

    switch (state) {
    case 2:
        if (picture_type == 2 || picture_type == 3) {
            result = 1;
        }
        break;
    case 3:
        if (picture_type == 3) {
            result = 1;
        }
        break;
    case 4:
        result = 0;
        break;
    case 5:
    default:
        break;
    }
    return result;
}

static inline int sfmpv_IsLate(SfdHandle *handle, int picture_type) {
    SfdMpvFrameWork *work = SFMPV_WORK(handle);
    int time;
    int scale;
    SfdTimerState *timer = &handle->timer_state;
    SfdUserIsSkipFn is_skip;
    s32 now;
    s32 now_scale;

    if (timer->output_start_time.active == 0) {
        time = 0;
    } else {
        time = timer->concat_fields[1] + (timer->current_time.value - timer->output_start_time.value);
    }
    is_skip = timer->is_skip;
    scale = timer->current_time.scale;
    if (is_skip != 0) {
        return is_skip(handle, picture_type, time, scale);
    }
    if (picture_type == 1) {
        SFTIM_UpdateItime(timer, time);
    }
    if (picture_type == 1 || picture_type == 2) {
        time = SFTIM_GetNextItime(timer, time);
    }
    if (SFTIM_GetSpeed(handle) <= 1000 && work->skip_count >= handle->conditions[38]) {
        return 0;
    }
    SFTIM_GetTime(handle, &now, &now_scale);
    if (now < 0) {
        return 0;
    }
    time -= scale * handle->conditions[42] / handle->conditions[43];
    if (UTY_CmpTime(now, now_scale, time, scale) != 0) {
        return 0;
    }
    work->skip_count++;
    return 1;
}

static inline void sfmpv_UpdateLinkState(SfdHandle *handle, SfdMpvFrameWork *current, int skip) {
    SfdMpvFrameWork *work = SFMPV_WORK(handle);
    MPVContext *decoder = work->decoder;
    int state = sfmpv_GetLinkState(handle);

    if (work->group_changed != 0) {
        s32 closed;
        s32 broken;

        MPV_GetLinkFlags(decoder, &closed, &broken);
        if (closed == 0 && broken == 1) {
            state = 2;
        }
        if (closed == 1) {
            state = 5;
        }
    }
    if (skip == 1) {
        if (current->picture.picture_type == 1 || current->picture.picture_type == 2) {
            state = 2;
        }
    } else {
        if (state == 2) {
            state = 3;
        } else if (state == 3) {
            state = 5;
        }
    }
    work->link_state = state;
}

/* sfmpv_IsSkip */
int sfmpv_IsFrmSkip(SfdHandle *handle, SJCK *chunk) {
    SfdMpvFrameWork *work;
    int skip;
    int picture_type;

    work = SFMPV_WORK(handle);
    if (SFSET_GetCond(handle, 47) == 1) {
        return 1;
    }
    if (SFSET_GetCond(handle, 39) == 1) {
        return 0;
    }
    if (work->pending_frame != 0) {
        return 0;
    }
    picture_type = work->picture.picture_type;
    if (sfmpv_IsBeforeSeek(handle)) {
        skip = 1;
    } else if (sfmpv_IsTypeOff(handle, picture_type)) {
        skip = 1;
    } else if (sfmpv_IsEmptyBpic(handle, chunk, picture_type)) {
        skip = 1;
    } else if (sfmpv_IsLinkLost(handle, picture_type)) {
        skip = 1;
    } else if (sfmpv_IsLate(handle, picture_type)) {
        skip = 1;
    } else {
        skip = 0;
    }
    sfmpv_UpdateLinkState(handle, work, skip);
    return skip;
}

static inline void sfmpv_SetVofst(SfdHandle *handle) {
    SfdTimerState *timer = &handle->timer_state;
    SfdTimeUnit *initial = &timer->initial_time;
    SfdTimeUnit *output_start = &timer->output_start_time;
    int mode;
    SfdTimeUnit *current = &timer->current_time;

    if (output_start->active == 0) {
        SfdTimeCode timecode = current->timecode;
        SfdMpvFrameWork *work = SFMPV_WORK(handle);
        s32 value;
        s32 scale;

        mode = 0;
        switch (work->link_state) {
        case 2:
            mode = 1;
            break;
        case 3:
            mode = 1;
            break;
        case 4:
            mode = 0;
            break;
        case 5:
            break;
        default:
            break;
        }
        if (mode == 0 && handle->conditions[4] != 0) {
            timecode.frame_offset = 0;
        }
        SFTIM_Tc2Time(&timecode, &value, &scale);
        output_start->timecode = timecode;
        output_start->value = value - initial->value;
        output_start->scale = scale;
        output_start->active = 1;
    }
}

static inline void sfmpv_SetFrmTime(SfdHandle *handle, SfdMpvFrame *frame) {
    SfdTimerState *timer = &handle->timer_state;

    frame->time_scale = timer->current_time.scale;
    frame->time_value = timer->concat_fields[1] + (timer->current_time.value - timer->output_start_time.value);
    frame->stream_time_value = timer->current_time.value;
    frame->total_time_value = timer->current_time.value + timer->concat_fields[1];
    if (handle->timer_state.max_frame_time_value < frame->time_value) {
        handle->timer_state.max_frame_time_value = frame->time_value;
        handle->timer_state.max_frame_time_scale = frame->time_scale;
    }
}

/* sfmpv_DecodeFrm */
int sfmpv_DecodeFrm(SfdHandle *handle, SJ *stream) {
    int result;
    int flow_before;
    int consumed;
    SfdMpvFrameWork *work;
    MPVContext *decoder;
    MPVPictureAttributes *picture;
    MPVFrameBuffers buffers;
    SfdMpvFrame *frame;
    u64 start;
    int error;

    work = SFMPV_WORK(handle);
    picture = &work->picture;
    decoder = work->decoder;
    if (sfmpv_SetupDecFrm(handle, picture, &buffers, &frame) != 0) {
        return 0;
    }
    if (work->picture_user.current_size > 0) {
        memcpy(frame->picture_user->data, work->picture_user.current, work->picture_user.current_size);
        frame->picture_user->size = work->picture_user.current_size;
    }
    sfmpv_SetVofst(handle);

    start = UTY_GetTmr();
    flow_before = SJRBF_GetFlowCnt(stream, 0, 1);
    result = MPV_DecFrame(decoder, stream, &buffers);
    consumed = SJRBF_GetFlowCnt(stream, 0, 1) - flow_before;
    SFTMR_AddTsum(&handle->timer_summaries[picture->picture_type], UTY_GetTmr() - start);
    handle->error_info.error_count += buffers.error_count;
    handle->error_info.recovered_count += buffers.recovered_count;
    error = sfmpv_ChkDecRet(handle, result, consumed, 0xFF000F06);
    SFBUF_AddRtotSj(handle, handle->transports[2].input_buffer, consumed);
    if (error != 0) {
        SFMPVF_FreeFrm(frame);
        return error;
    }
    if (consumed > 0) {
        SFMPVF_SetGopStat(handle, 0);
        sfmpv_SetFrmTime(handle, frame);
        frame->concat_count = work->concat_count;
        frame->error_count = buffers.error_count;
        frame->recovered_count = buffers.recovered_count;
        if (picture->picture_structure != 3 && work->pending_frame == 0) {
            work->pending_frame = frame;
        } else {
            work->pending_frame = 0;
        }
        if (work->pending_frame == 0) {
            if (handle->create_config.video_output_format == 3 &&
                (picture->picture_type == 1 || picture->picture_type == 2)) {
                SFMPVF_RefStbyFrm(frame);
            } else {
                SFMPVF_StbyFrm(frame);
            }
            MPV_GetDecodeCounts(decoder, (s32 *)&handle->playback_runtime.mpv_decoded_count,
                                (s32 *)&handle->playback_runtime.mpv_skipped_count);
            SFPLY_AddDecPic(handle, 1, picture->picture_type);
            work->skip_count = 0;
        }
    } else if (work->pending_frame == 0) {
        SFMPVF_FreeFrm(frame);
    }
    return 0;
}

/* Row pitch of a plane: the width rounded up to a multiple of 32 bytes. */
static inline s32 sfmpv_Pitch(s32 width) {
    return (width + 31) / 32 << 5;
}

/* The frame to decode into and the planes of its references */
int sfmpv_SetupDecFrm(SfdHandle *handle, MPVPictureAttributes *picture, MPVFrameBuffers *target, SfdMpvFrame **frame) {
    SfdMpvFrameWork *work;
    MPVPlaneSet *planes;
    s32 chroma_pitch;
    s32 luma_pitch;
    s32 width_mb;
    s32 height_mb;
    s32 width;
    s32 height;
    s32 luma_size;
    s32 chroma_size;

    work = SFMPV_WORK(handle);
    if (work->pending_frame != 0) {
        *frame = work->pending_frame;
    } else {
        *frame = SFMPVF_AllocFrm(handle);
        if (*frame == 0) {
            handle->playback_runtime.no_free_frame = 1;
            return -1;
        }
    }
    (*frame)->picture = *picture;
    if (handle->create_config.video_output_format == 3) {
        if (picture->picture_type == 1 || picture->picture_type == 2) {
            if (work->pending_frame == 0) {
                SFMPVF_EndRefFrm(work->reference_frames[0]);
                work->reference_frames[0] = work->reference_frames[1];
                work->reference_frames[1] = *frame;
            }
        }
        width = picture->width;
        height = picture->height;
        width_mb = (width + 15) / 16;
        width = width_mb << 4;
        luma_pitch = sfmpv_Pitch(width);
        target->forward.luma_stride = luma_pitch;
        chroma_pitch = sfmpv_Pitch(width / 2);
        height_mb = (height + 15) / 16;
        target->forward.chroma_stride = chroma_pitch;
        height = height_mb << 4;
        luma_size = height * luma_pitch;
        target->forward.planes[2] = work->reference_frames[0]->frame_buffer;
        target->forward.planes[0] = target->forward.planes[2] + luma_size;
        chroma_size = height / 2 * chroma_pitch;
        target->forward.planes[1] = target->forward.planes[0] + chroma_size;
        target->backward.luma_stride = luma_pitch;
        target->backward.chroma_stride = chroma_pitch;
        target->backward.planes[2] = work->reference_frames[1]->frame_buffer;
        target->backward.planes[0] = target->backward.planes[2] + luma_size;
        target->backward.planes[1] = target->backward.planes[0] + chroma_size;
    } else {
        if (picture->picture_type == 1 || picture->picture_type == 2) {
            work->forward_plane ^= 1;
            work->backward_plane ^= 1;
        }
        planes = work->planes;
        target->forward = planes[work->forward_plane];
        target->backward = planes[work->backward_plane];
    }
    target->output_rfb = (*frame)->frame_buffer;
    target->picture_info = &(*frame)->picture;
    target->error_count = 0;
    target->recovered_count = 0;
    handle->playback_runtime.no_free_frame = 0;
    return 0;
}

int SFMPV_Create(SfdHandle *handle) {
    SfdMpvFrameWork *work;
    MPVContext *decoder;
    int result;

    if (SFSET_GetCond(handle, 5) == 0) {
        return 0;
    }
    work = &handle->mpv_work;
    handle->transports[2].context = work;
    result = sfmpv_InitWork(handle, work);
    if (result != 0) {
        return result;
    }
    decoder = MPV_Create();
    if (decoder == 0) {
        return SFLIB_SetErr(handle, 0xFF000F0A);
    }
    if (MPV_SetErrCallback(decoder, sfmpv_ErrFn, handle) != 0) {
        MPV_Destroy(decoder);
        return SFLIB_SetErr(handle, 0xFF000F0B);
    }
    MPV_SetCondition(decoder, 1, SFSET_GetCond(handle, 0));
    MPV_SetCondition(decoder, 2, SFSET_GetCond(handle, 1));
    MPV_SetCondition(decoder, 3, 0);
    MPV_SetCondition(decoder, 4, 0);
    MPV_SetCondition(decoder, 5, 0);
    MPV_SetCondition(decoder, 6, handle->create_config.video_output_format);
    MPV_SetCondition(decoder, 7, 0x7FFFFFFF);
    MPV_SetCondition(decoder, 8, 0);
    MPV_SetCondition(decoder, 9, 0);
    work->decoder = decoder;
    return 0;
}

int sfmpv_InitWork(SfdHandle *handle, SfdMpvFrameWork *work) {
    s32 i;
    u32 j;
    u32 k;
    int error;

    /* Either one buffer for all the frames, or a buffer for each of them. The loop counter is shared with the loop
     * over the frames below (retail reuses one variable). */
    if (sfmpv_params.frame_count <= 0 || sfmpv_params.frame_count > 16) {
        error = -1;
        goto done; /* fzgx-allow: S1 retail joins the four failures on one error value */
    }
    if (sfmpv_params.reference_buffer == 0 || sfmpv_params.frame_buffer == 0) {
        for (i = 0; i < 2; i++) {
            if (sfmpv_reference_buffers[i] == 0) {
                error = -1;
                goto done; /* fzgx-allow: S1 */
            }
        }
        for (i = 0; i < sfmpv_params.frame_count; i++) {
            if (sfmpv_para_buffers[i] == 0) {
                error = -1;
                goto done; /* fzgx-allow: S1 */
            }
        }
    }
    error = 0;
done:
    if (error != 0) {
        return SFLIB_SetErr(handle, 0xFF000F15);
    }

    work->parameters = sfmpv_params;
    memcpy(work->reference_buffers, sfmpv_reference_buffers, sizeof(work->reference_buffers));
    memcpy(work->frame_buffers, sfmpv_para_buffers, sizeof(work->frame_buffers));
    work->decoder = 0;
    work->drawn_frame = 0;
    work->link_state = 5;
    work->delimiter_mask = SFMPV_DELIM_END | SFMPV_DELIM_SEQUENCE;
    work->forward_plane = 0;
    work->backward_plane = 1;
    work->decoder_terminated = 0;
    work->gop_state = 0;
    work->reference_frames[0] = 0;
    work->reference_frames[1] = 0;
    work->pending_frame = 0;
    sfmpv_InitDecodedFrames(work, work->frames, 16);
    work->skip_count = 0;
    work->concat_count = 0;
    UTY_MemsetDword((u32 *)&work->picture, -1, sizeof(work->picture) / sizeof(u32));
    work->group_count = -1;
    work->group_changed = 0;
    work->enough_data = 0x7FFFFFFF;
    work->pts_temporal_reference = 0;
    work->pts_group_pictures = 0;
    work->pts_last_picture = 0;
    work->pts.pts = -1;
    work->pts.data = 0;
    work->pts.size = -1;
    work->picture_user.buffer = 0;
    work->picture_user.count = 0;
    work->picture_user.element_size = 0;
    work->picture_user.current = 0;
    work->picture_user.current_size = 0;
    for (j = 0; j < 16; j++) {
        work->picture_user.frames[j].data = 0;
        work->picture_user.frames[j].size = 0;
    }
    for (k = 0; k < 16; k++) {
        work->frames[k].picture_user = &work->picture_user.frames[k];
    }
    return 0;
}

void sfmpv_ErrFn(void *object, s32 error) {
    switch (error) {
    case -3:
    case -2:
    case 0:
        break;
    default:
        SFLIB_SetErr(object, error);
        break;
    }
}

int SFMPV_Destroy(SfdHandle *handle) {
    SfdMpvFrameWork *work;
    MPVContext *decoder;

    work = SFMPV_WORK(handle);
    decoder = work->decoder;
    if (decoder == 0) {
        return 0;
    }
    sfmpv_params = work->parameters;
    memcpy(sfmpv_reference_buffers, work->reference_buffers, sizeof(sfmpv_reference_buffers));
    memcpy(sfmpv_para_buffers, work->frame_buffers, sizeof(sfmpv_para_buffers));
    if (MPV_Destroy(decoder) != 0) {
        return SFLIB_SetErr(handle, 0xFF000F0C);
    }
    work->decoder = 0;
    return 0;
}

int SFMPV_Standby(SfdHandle *handle) {
    return 0;
}

int SFMPV_Start(SfdHandle *handle) {
    return 0;
}

static inline int sfmpv_StopSub(SfdHandle *handle) {
    int result;

    result = 0;
    if (handle->transports[2].context == 0) {
        result = 0;
    }
    return result;
}

int SFMPV_Stop(SfdHandle *handle) {
    return sfmpv_StopSub(handle);
}

int SFMPV_Pause(SfdHandle *handle, int state) {
    return 0;
}

int SFMPV_GetWrite(SfdHandle *handle, void *transfer) {
    return SFLIB_SetErr(handle, 0xFF000F0D);
}

int SFMPV_AddWrite(SfdHandle *handle, intptr_t parameter, int value) {
    return SFLIB_SetErr(handle, 0xFF000F0D);
}

int SFMPV_GetRead(SfdHandle *handle, void *output) {
    SfdVideoFrameInfo **info = output;
    int last_frame;
    SfdMpvFrame *frame;

    if (SFMPVF_GetNumFrm(handle) == -1) {
        *info = 0;
        return 0;
    }
    frame = SFMPVF_HoldFrm(handle, &last_frame);
    if (frame == 0) {
        *info = 0;
        return 0;
    }
    sfmpv_SetFrmInf(handle, frame, info);
    handle->timer_state.video_end_value = (*info)->display_time_value;
    handle->timer_state.video_end_scale = (*info)->display_time_scale;
    return 0;
}

/* Fills the frame of the output buffer. */
void sfmpv_SetFrmInf(SfdHandle *handle, SfdMpvFrame *frame, SfdVideoFrameInfo **output) {
    SfdMpvFrameWork *work;
    SfdVideoFrame *entry;

    entry = handle->buffers[handle->transports[2].output_buffer].work.video.frames;
    work = SFMPV_WORK(handle);
    *output = &entry->info;
    entry->state = 1;
    work->drawn_frame = frame;
    (*output)->width = frame->picture.width;
    (*output)->height = frame->picture.height;
    (*output)->macroblocks_per_row = frame->picture.macroblocks_per_row;
    (*output)->macroblock_rows = frame->picture.macroblock_rows;
    (*output)->picture_type = frame->picture.picture_type;
    (*output)->display_time_value = frame->time_value;
    (*output)->display_time_scale = frame->time_scale;
    (*output)->output_format = handle->create_config.video_output_format;
    (*output)->frame_buffer = frame->frame_buffer;
    (*output)->error_count = frame->error_count;
    (*output)->recovered_count = frame->recovered_count;
    (*output)->concat_count = frame->concat_count;
    (*output)->movie_time_value = frame->stream_time_value;
    (*output)->total_time_value = frame->total_time_value;
    (*output)->picture_user = frame->picture_user;
    (*output)->structure = frame->picture.picture_structure;
    (*output)->chroma_format = frame->picture.chroma_format;
    (*output)->progressive_frame = frame->picture.progressive_frame;
    (*output)->copied_word_48 = frame->picture.copied_word_40;
    (*output)->copied_word_4C = frame->picture.copied_word_44;
    (*output)->chroma_position_h = frame->picture.chroma_position_h;
    (*output)->chroma_position_v = frame->picture.chroma_position_v;
}

/* The parameter is the frame that SFMPV_GetRead gave out. */
int SFMPV_AddRead(SfdHandle *handle, intptr_t parameter, int value) {
    int token;
    int buffer;
    SfdMpvFrameWork *work;
    SfdVideoFrame *entry;
    int result;

    SFLIB_LockCs(&token);
    buffer = handle->transports[2].output_buffer;
    work = SFMPV_WORK(handle);
    entry = handle->buffers[buffer].work.video.frames;
    if (entry->state != 1) {
        result = SFLIB_SetErr(handle, 0xFF000F0E);
    } else if (&entry->info != (SfdVideoFrameInfo *)parameter) {
        result = SFLIB_SetErr(handle, 0xFF000F0F);
    } else {
        entry->state = 0;
        SFMPVF_EndDrawFrm(work->drawn_frame);
        result = 0;
    }
    SFLIB_UnlockCs(&token);
    return result;
}

/* Decodes the sequence header that the seek work keeps. */
static inline int sfmpv_SeekVhdr(SfdHandle *handle, int *restored) {
    SfdMpvFrameWork *work = SFMPV_WORK(handle);
    SfdSeeVideo *video;
    SfdRawHeader *raw_header;
    MPVContext *decoder;
    SJCK header;
    s32 consumed;

    if (handle->seek_state.work == 0) {
        video = 0;
    } else if (work->concat_count > 0) {
        video = 0;
    } else {
        video = &handle->seek_state.work->video;
    }
    if (video == 0) {
        return 0;
    }
    if (video->active == 0) {
        return 0;
    }
    decoder = work->decoder;
    handle->timer_state.initial_time = video->initial_time;
    raw_header = &video->raw_header;
    header.data = raw_header->data;
    header.len = raw_header->size;
    if (MPVHDEC_DecHeaderMem(decoder, &header, &consumed) != 0) {
        return SFLIB_SetErr(handle, 0xFF000F1B);
    }
    *restored = 1;
    return 0;
}

int SFMPV_Seek(SfdHandle *handle, intptr_t parameter, int value) {
    int restored = 0;
    SfdMpvFrameWork *work = SFMPV_WORK(handle);
    int result;

    result = sfmpv_SeekVhdr(handle, &restored);
    if (result != 0) {
        return result;
    }
    work->link_state = 2;
    if (restored == 0 || SFSET_GetCond(handle, 0x30) == 0) {
        work->delimiter_mask = SFMPV_DELIM_END | SFMPV_DELIM_SEQUENCE;
    } else {
        work->delimiter_mask = SFMPV_DELIM_END | SFMPV_DELIM_SEQUENCE | SFMPV_DELIM_GROUP;
    }
    return 0;
}
