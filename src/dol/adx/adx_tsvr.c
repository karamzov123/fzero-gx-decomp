#include "types.h"
#include "msl/string.h"
#include "sofdec/adxt.h"
#include "sofdec/adx_basic.h"
#include "sofdec/sj.h"

enum {
    ADXT_STATUS_DECODING_HEADER = 1,
    ADXT_STATUS_BUFFERING = 2,
    ADXT_STATUS_PLAYING = 3,
    ADXT_STATUS_DRAINING = 4,
    ADXT_STATUS_END = 5,
    ADXT_STATUS_ERROR = 6,
    ADXT_STREAM_TYPE_FILE = 0,
    ADXT_STREAM_TYPE_RANGE = 1,
    ADXT_STREAM_TYPE_MEMORY = 2,
    ADXT_STREAM_TYPE_SJ = 3,
    ADXSJD_STATUS_HEADER_READY = 2,
    ADXSJD_STATUS_INPUT_END = 3,
    ADXSTM_STATUS_READING = 2,
    ADXSTM_STATUS_END = 3,
    ADXSTM_STATUS_ERROR = 4,
    ADXT_SECTOR_SIZE = 0x800,
    ADXT_MIN_PLAY_DATA = 0x40
};

u32 adxt_hndl_work[4];
extern s32 adxt_vsync_cnt;


extern void ADXERR_CallErrFunc1(const char *);
extern void ADXERR_CallErrFunc2(const char *, char *);
extern void ADXT_Stop(ADXTHandle *);
extern s32 ADXSJD_GetStat(void *);
extern s32 ADXSJD_GetNumChan(void *);
extern s32 ADXSJD_GetBlkSmpl(void *);
extern s32 ADXSJD_GetSfreq(void *);
extern s32 ADXSJD_GetNumLoop(void *);
extern s32 ADXSJD_GetLpEndOfst(void *);
extern s32 ADXSJD_GetLpEndPos(void *);
extern s32 ADXSJD_GetLpStartOfst(void *);
extern s32 ADXSJD_GetLpStartPos(void *);
extern s32 ADXSJD_GetTotalNumSmpl(void *);
extern s32 ADXSJD_GetOutBps(void *);
extern s32 ADXSJD_GetFormat(void *);
extern void *ADXSJD_GetSpsdInfo(void *);
extern s32 ADXSJD_GetDefPan(void *, s32);
extern s32 ADXSJD_GetDefOutVol(void *);
extern void ADXSJD_RestoreSnapshot(void *);
extern void ADXSJD_TakeSnapshot(AdxSjdHandle *handle);
extern void ADXSJD_SetTrapNumSmpl(void *, s32);
extern void ADXSJD_SetTrapDtLen(void *, s32);
extern void ADXSJD_SetTrapCnt(void *, s32);
extern void ADXSJD_EntryTrapFunc(void *, void (*)(void *), void *);
extern void ADXSJD_SetDecPos(void *, s32);
extern u32 ADXSJD_GetDecNumSmpl(void *);
extern void ADXSJD_Stop(void *);
extern void ADXSJD_Start(void *);
extern void ADXSJD_ExecHndl(void *);
extern void ADXSJD_TermSupply(void *);
extern void ADXSJD_SetMaxDecSmpl(void *, s32);
extern void ADXRNA_SetTransSw(AXRNAHandle *, s32);
extern s32 ADXRNA_GetNumData(AXRNAHandle *);
extern s32 ADXRNA_GetNumRoom(AXRNAHandle *);
extern void ADXRNA_SetPlaySw(AXRNAHandle *, s32);
extern void ADXRNA_SetBitPerSmpl(AXRNAHandle *, s32);
extern void ADXRNA_SetSfreq(AXRNAHandle *, s32);
extern void ADXRNA_SetNumChan(AXRNAHandle *, s32);
extern void ADXRNA_SetTotalNumSmpl(AXRNAHandle *, s32);
extern void ADXRNA_SetOutVol(AXRNAHandle *, s32);
extern void ADXRNA_SetStmHdInfo(AXRNAHandle *, void *);
extern void ADXRNA_SetOutPan(AXRNAHandle *, s32, s32);
extern s32 ADXT_GetNumChan(ADXTHandle *);
extern s32 ADXT_GetStat(ADXTHandle *);
extern void adxt_start_stm(ADXTHandle *, const char *, void *, s32, s32);
extern s32 ADXSTM_GetStat(void *);
extern void ADXSTM_SetEos(void *, s32);
extern void ADXSTM_EntryEosFunc(void *, void (*)(void *), void *);
extern s32 ADXSTM_Seek(void *, s32);
extern s32 LSC_GetStat(LSCObject *);
extern void ADXERR_ItoA2(s32, s32, char *, s32);
extern void ADXT_GetTranspose(ADXTHandle *, s32 *, s32 *);
extern void ADXT_SetTranspose(ADXTHandle *, s32, s32);
extern void ADXAMP_SetSfreq(void *, s32);
extern void SJ_SplitChunk(const SJCK *, s32, SJCK *, SJCK *);

void adxt_stat_decinfo(ADXTHandle *adxt);
void adxt_nlp_trap_entry(void *object);
void adxt_set_outpan(ADXTHandle *handle);
void adxt_eos_entry(void *object);
void adxt_trap_entry(void *object);
void adxt_trap_entry_lps(void *object);

static inline void adxt_stat_playing(ADXTHandle *adxt, u32 *g) {
    s32 n, i;
    s32 res;
    SJ *sj;

    if (ADXSJD_GetStat(adxt->decoder) != ADXSJD_STATUS_INPUT_END) {
        return;
    }
    n = ADXSJD_GetNumChan(adxt->decoder);
    g[2] = n;
    for (i = 0; i < n; i++) {
        sj = adxt->output_sj[i];
        res = sj->interface->get_num_data(sj, 1);
        g[1] = res;
        if (res >= ADXT_MIN_PLAY_DATA) {
            break;
        }
    }
    if (i == n) {
        ADXRNA_SetTransSw(adxt->rna, 0);
        adxt->status = ADXT_STATUS_DRAINING;
    }
}

static inline void adxt_stat_prep(ADXTHandle *adxt) {
    SJCK chunk;
    s32 i;
    s32 room_num;
    AdxSjdHandle *decoder;
    AXRNAHandle *rna;
    s32 cnt;
    int sz;
    s32 data_num;
    SJ *sj;

    rna = adxt->rna;
    decoder = adxt->decoder;
    data_num = ADXRNA_GetNumData(rna);
    room_num = ADXRNA_GetNumRoom(rna);
    if (data_num >= (adxt->maximum_decode_samples << 1) || room_num <= ADXSJD_GetBlkSmpl(decoder) ||
        ADXSJD_GetStat(adxt->decoder) == ADXSJD_STATUS_INPUT_END) {
        if (adxt->suppress_playback == 0) {
            if (adxt->paused == 0) {
                ADXRNA_SetPlaySw(rna, 1);
                adxt->playback_time = 0;
                adxt->playback_start_vsync = adxt_vsync_cnt;
            }
            adxt->status = ADXT_STATUS_PLAYING;
        }
        adxt->play_start_ready = 1;
    }
    if (ADXSJD_GetStat(adxt->decoder) == ADXSJD_STATUS_INPUT_END) {
        cnt = ADXT_GetNumChan(adxt);
        sz = adxt->maximum_decode_samples * cnt * 2;
        for (i = 0; i < cnt; i++) {
            sj = adxt->output_sj[i];
            sj->interface->get_chunk(sj, 0, sz, &chunk);
            memset(chunk.data, 0, chunk.len);
            sj->interface->put_chunk(sj, 1, &chunk);
        }
    }
}

static inline void adxt_stat_decend(ADXTHandle *adxt, u32 *g) {
    g[0] = ADXRNA_GetNumData(adxt->rna);
    if (ADXRNA_GetNumData(adxt->rna) <= 0) {
        ADXRNA_SetPlaySw(adxt->rna, 0);
        adxt->status = ADXT_STATUS_END;
    }
}

void ADXT_ExecHndl(ADXTHandle *adxt) {
    u32 *g = adxt_hndl_work;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080842 ADXT_ExecHndl: parameter error");
    } else {
        if (adxt->status == ADXT_STATUS_PLAYING) {
            adxt_stat_playing(adxt, g);
        } else if (adxt->status == ADXT_STATUS_DECODING_HEADER) {
            adxt_stat_decinfo(adxt);
        } else if (adxt->status == ADXT_STATUS_BUFFERING) {
            adxt_stat_prep(adxt);
        } else if (adxt->status == ADXT_STATUS_DRAINING) {
            adxt_stat_decend(adxt, g);
        }

        if (adxt->stream != NULL) {
            if (ADXT_GetStat(adxt) != 0) {
                switch (adxt->stream_type) {
                case ADXT_STREAM_TYPE_FILE:
                case ADXT_STREAM_TYPE_RANGE:
                    if (ADXSTM_GetStat(adxt->stream) == ADXSTM_STATUS_END) {
                        ADXSJD_TermSupply(adxt->decoder);
                    }
                    break;
                case ADXT_STREAM_TYPE_MEMORY:
                    ADXSJD_TermSupply(adxt->decoder);
                    break;
                case ADXT_STREAM_TYPE_SJ:
                    break;
                }
            }
        }
        if (adxt->stream != NULL) {
            if (ADXSTM_GetStat(adxt->stream) == ADXSTM_STATUS_ERROR) {
                adxt->error_code = -1;
                adxt->status = ADXT_STATUS_ERROR;
            }
        }
        if (adxt->linked_stream_controller != NULL) {
            if (LSC_GetStat(adxt->linked_stream_controller) == 3) {
                adxt->error_code = -1;
                adxt->status = ADXT_STATUS_ERROR;
            }
        }
    }
}

void adxt_stat_decinfo(ADXTHandle *adxt) {
    void *sjd;
    s32 nch;
    s32 sfreq;
    s32 num_loops;
    s32 block;
    s32 offset;
    s32 nsmpl;
    s32 nsct;
    s32 bits_per_sample;
    void *spsd_info;
    s32 transpose;
    s32 detune;
    char buf[32];

    sjd = adxt->decoder;
    transpose = 0;
    detune = 0;
    if ((adxt->stream_type == 0 || adxt->stream_type == 1) && adxt->pending_stream_start == 1) {
        if (ADXSTM_GetStat(adxt->stream) == 2) {
            return;
        }
        if (adxt->stream_sj != NULL) {
            adxt->stream_sj->interface->reset(adxt->stream_sj);
        }
        adxt_start_stm(adxt, adxt->pending_filename, adxt->pending_directory,
                    adxt->pending_offset_sectors, adxt->pending_file_sectors);
        adxt->pending_stream_start = 0;
    }
    if (ADXSJD_GetStat(sjd) != 2) {
        return;
    }
    nch = ADXSJD_GetNumChan(sjd);
    if (nch > adxt->maximum_channels) {
        ADXERR_ItoA2(nch, adxt->maximum_channels, buf, 16);
        ADXERR_CallErrFunc2("E9081001 adxt_stat_decinfo: can't play this number of channels", buf);
        ADXT_Stop(adxt);
        return;
    }

    sfreq = ADXSJD_GetSfreq(sjd);
    num_loops = ADXSJD_GetNumLoop(sjd);
    if (num_loops > 0) {
        adxt->maximum_decode_samples = sfreq / adxt->server_frequency * 3;
    } else {
        adxt->maximum_decode_samples = sfreq / adxt->server_frequency * 3 / 2;
    }
    block = ADXSJD_GetBlkSmpl(sjd) * 2;
    adxt->maximum_decode_samples = (adxt->maximum_decode_samples + block) / block * block;
    ADXSJD_SetMaxDecSmpl(sjd, adxt->maximum_decode_samples);

    if (num_loops > 0) {
        if (adxt->stream_type == 2) {
            adxt->loop_end_padding = 0;
        } else {
            offset = ADXSJD_GetLpEndOfst(sjd);
            adxt->loop_end_padding = 0x800 - offset % 0x800;
            adxt->loop_end_padding = adxt->loop_end_padding % 0x800;
            nsct = (offset + 0x7FF) / 0x800;
            adxt->eos_sector = nsct;
            ADXSTM_SetEos(adxt->stream, nsct);
            ADXSTM_EntryEosFunc(adxt->stream, adxt_eos_entry, adxt);
        }
        ADXSJD_GetLpEndPos(sjd);
        adxt->trap_num_samples = ADXSJD_GetLpStartPos(sjd);
        ADXSJD_SetTrapNumSmpl(sjd, adxt->trap_num_samples);
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_trap_entry_lps, adxt);
    } else {
        if (adxt->stream != NULL) {
            ADXSTM_SetEos(adxt->stream, 0x7FFFFFFF);
        }
        ADXSJD_SetTrapNumSmpl(sjd, ADXSJD_GetTotalNumSmpl(sjd));
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_nlp_trap_entry, adxt);
    }

    sfreq = ADXSJD_GetSfreq(sjd);
    nch = ADXSJD_GetNumChan(sjd);
    nsmpl = ADXSJD_GetTotalNumSmpl(sjd);
    bits_per_sample = ADXSJD_GetOutBps(sjd);
    ADXRNA_SetBitPerSmpl(adxt->rna, bits_per_sample);
    ADXRNA_SetSfreq(adxt->rna, sfreq);
    ADXRNA_SetNumChan(adxt->rna, nch);
    ADXRNA_SetTotalNumSmpl(adxt->rna, nsmpl);
    ADXRNA_SetOutVol(adxt->rna, adxt->output_volume + (s16)ADXSJD_GetDefOutVol(adxt->decoder));
    ADXT_GetTranspose(adxt, &transpose, &detune);
    if (transpose != 0 || detune != 0) {
        ADXT_SetTranspose(adxt, transpose, detune);
    }
    adxt_set_outpan(adxt);
    if (adxt->amp != NULL) {
        ADXAMP_SetSfreq(adxt->amp, sfreq);
    }
    if (ADXSJD_GetFormat(sjd) == 2) {
        spsd_info = ADXSJD_GetSpsdInfo(sjd);
        ADXRNA_SetStmHdInfo(adxt->rna, spsd_info);
    }
    ADXRNA_SetTransSw(adxt->rna, 1);
    adxt->status = 2;
}

void adxt_nlp_trap_entry(void *object) {
    ADXTHandle *handle = (ADXTHandle *)object;
    AdxSjdHandle *decoder = handle->decoder;
    SJ *input = handle->input_sj;
    SJCK chunk1;
    SJCK remainder1;
    SJCK chunk2;
    SJCK remainder2;
    s16 info1;
    s16 info2;
    s32 nbyte;
    s32 scan1;
    s32 scan2;
    s32 link_off;

    if (handle->link_enabled == 0) {
        return;
    }
    info2 = 0;
    input->interface->get_chunk(input, 1, 0x7FFFFFFF, &chunk1);
    input->interface->get_chunk(input, 1, 0x7FFFFFFF, &chunk2);
    if (ADX_DecodeFooter(chunk1.data, chunk1.len, &info1) != 0) {
        handle->link_enabled = 0;
        input->interface->unget_chunk(input, 1, &chunk2);
        input->interface->unget_chunk(input, 1, &chunk1);
        return;
    }
    nbyte = info1;
    scan1 = ADX_ScanInfoCode(chunk1.data + nbyte, chunk1.len - nbyte, &info1);
    if (scan1 == 0) {
        scan2 = -1;
    } else {
        scan2 = ADX_ScanInfoCode(chunk2.data, chunk2.len, &info2);
    }
    nbyte = nbyte + info1;
    link_off = (s16)(info2);
    if (scan1 != 0 && scan2 != 0) {
        input->interface->unget_chunk(input, 1, &chunk2);
        input->interface->unget_chunk(input, 1, &chunk1);
        handle->link_enabled = 0;
        return;
    }
    if (scan1 == 0) {
        input->interface->unget_chunk(input, 1, &chunk2);
        SJ_SplitChunk(&chunk1, nbyte, &chunk1, &remainder1);
        input->interface->put_chunk(input, 0, &chunk1);
        input->interface->unget_chunk(input, 1, &remainder1);
    } else {
        input->interface->put_chunk(input, 0, &chunk1);
        SJ_SplitChunk(&chunk2, link_off, &chunk2, &remainder2);
        input->interface->put_chunk(input, 0, &chunk2);
        input->interface->unget_chunk(input, 1, &remainder2);
    }
    handle->linked_decoded_samples += ADXSJD_GetDecNumSmpl(decoder);
    ADXSJD_Stop(decoder);
    ADXSJD_Start(decoder);
    ADXSJD_ExecHndl(decoder);
    if (ADXSJD_GetStat(decoder) != 2) {
        handle->link_enabled = 0;
        return;
    }
    ADXSJD_SetMaxDecSmpl(decoder, handle->maximum_decode_samples);
    ADXSJD_SetTrapNumSmpl(decoder, ADXSJD_GetTotalNumSmpl(decoder));
    ADXSJD_SetTrapDtLen(decoder, 0);
    ADXSJD_SetTrapCnt(decoder, 0);
}

void adxt_set_outpan(ADXTHandle *handle) {
    s32 default_pan[2];
    s32 channel_count;
    s32 channel;
    s32 pan;
    channel_count = ADXSJD_GetNumChan(handle->decoder);
    for (channel = 0; channel < 2; channel++) {
        default_pan[channel] = (s16)ADXSJD_GetDefPan(handle->decoder, channel);
    }
    if (channel_count == 1) {
        pan = handle->output_pan[0];
        if (pan == -128 && default_pan[0] == -128) {
            ADXRNA_SetOutPan(handle->rna, 0, 0);
        } else if (pan != -128 && default_pan[0] == -128) {
            ADXRNA_SetOutPan(handle->rna, 0, pan);
        } else if (pan == -128 && default_pan[0] != -128) {
            ADXRNA_SetOutPan(handle->rna, 0, default_pan[0]);
        } else {
            ADXRNA_SetOutPan(handle->rna, 0, pan + default_pan[0]);
        }
        return;
    }
    pan = handle->output_pan[0];
    if (pan == -128 && default_pan[0] == -128) {
        ADXRNA_SetOutPan(handle->rna, 0, -15);
    } else if (pan != -128 && default_pan[0] == -128) {
        ADXRNA_SetOutPan(handle->rna, 0, pan);
    } else if (pan == -128 && default_pan[0] != -128) {
        ADXRNA_SetOutPan(handle->rna, 0, default_pan[0]);
    } else {
        ADXRNA_SetOutPan(handle->rna, 0, pan + default_pan[0]);
    }
    pan = handle->output_pan[1];
    if (pan == -128 && default_pan[1] == -128) {
        ADXRNA_SetOutPan(handle->rna, 1, 15);
    } else if (pan != -128 && default_pan[1] == -128) {
        ADXRNA_SetOutPan(handle->rna, 1, pan);
    } else if (pan == -128 && default_pan[1] != -128) {
        ADXRNA_SetOutPan(handle->rna, 1, default_pan[1]);
    } else {
        ADXRNA_SetOutPan(handle->rna, 1, pan + default_pan[1]);
    }
}

void adxt_eos_entry(void *object) {
    ADXTHandle *handle = (ADXTHandle *)object;
    ADXStream *stream = handle->stream;
    AdxSjdHandle *decoder = handle->decoder;
    s32 loop_start_offset;
    if (stream == 0 || decoder == 0) {
        return;
    }
    loop_start_offset = ADXSJD_GetLpStartOfst(decoder);
    if (handle->stream_loop_enabled == 0) {
        ADXSJD_SetTrapNumSmpl(handle->decoder, -1);
        ADXSTM_SetEos(handle->stream, 0x7FFFFFFF);
    } else {
        ADXSTM_Seek(stream, loop_start_offset / ADXT_SECTOR_SIZE);
    }
}

void adxt_trap_entry(void *object) {
    ADXTHandle *handle = (ADXTHandle *)object;
    AdxSjdHandle *decoder = handle->decoder;
    SJ *input = handle->input_sj;
    SJCK chunk;
    s32 loop_start_position;
    s32 loop_start_offset;
    s32 loop_end_position;
    s32 loop_sample_count;

    loop_start_position = ADXSJD_GetLpStartPos(decoder);
    loop_start_offset = ADXSJD_GetLpStartOfst(decoder);
    loop_end_position = ADXSJD_GetLpEndPos(decoder);
    if (handle->stream == 0 && handle->stream_loop_enabled == 0) {
        ADXSJD_SetTrapNumSmpl(handle->decoder, -1);
        return;
    }
    input->interface->get_chunk(input, 1, handle->loop_end_padding, &chunk);
    if (chunk.len < handle->loop_end_padding) {
        ADXERR_CallErrFunc1("E8101201 adxt_trap_entry: not enough data");
    }
    input->interface->put_chunk(input, 0, &chunk);
    ADXSJD_SetTrapCnt(decoder, 0);
    loop_sample_count = loop_end_position - loop_start_position;
    handle->trap_num_samples = loop_sample_count;
    ADXSJD_SetTrapNumSmpl(decoder, loop_sample_count);
    ADXSJD_SetTrapDtLen(decoder, loop_start_offset);
    ADXSJD_SetDecPos(decoder, loop_start_position);
    if (handle->stream_type == ADXT_STREAM_TYPE_MEMORY) {
        input->interface->reset(input);
        input->interface->get_chunk(input, 1, loop_start_offset, &chunk);
        input->interface->put_chunk(input, 0, &chunk);
    }
    ADXSJD_RestoreSnapshot(decoder);
    handle->loop_count++;
}

void adxt_trap_entry_lps(void *object) {
    ADXTHandle *p = (ADXTHandle *)object;
    void *obj;
    u32 loop_start_pos;
    u32 loop_start_offset;
    u32 loop_end_pos;
    u32 diff;

    obj = p->decoder;
    loop_start_pos = ADXSJD_GetLpStartPos(obj);
    loop_start_offset = ADXSJD_GetLpStartOfst(obj);
    loop_end_pos = ADXSJD_GetLpEndPos(obj);
    ADXSJD_TakeSnapshot(obj);
    ADXSJD_SetTrapCnt(obj, 0);
    diff = loop_end_pos - loop_start_pos;
    p->trap_num_samples = diff;
    ADXSJD_SetTrapNumSmpl(obj, diff);
    ADXSJD_SetTrapDtLen(obj, loop_start_offset);
    ADXSJD_SetDecPos(obj, loop_start_pos);
    ADXSJD_EntryTrapFunc(obj, adxt_trap_entry, p);
}
