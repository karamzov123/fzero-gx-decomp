#include "types.h"

typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

typedef struct SJ SJ;
typedef struct SJInterface SJInterface;
typedef void (*SJErrorCallback)(void *object, int error);

struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

struct SJ {
    const SJInterface *interface;
};

typedef struct AdxSjdHandle AdxSjdHandle;
typedef struct ADXStream ADXStream;
typedef struct AXRNAHandle AXRNAHandle;
typedef struct LSCObject LSCObject;
typedef struct ADX_AMP ADX_AMP;

typedef struct ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    AdxSjdHandle *decoder;
    ADXStream *stream;
    AXRNAHandle *rna;
    SJ *stream_sj;
    SJ *input_sj;
    SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 field_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 link_data_length;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 field_64;
    s16 field_68;
    s16 field_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amplifier;
    SJ *amplifier_input[2];
    SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *work_end;
    s32 pending_filename;
    s32 pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} ADXTHandle;

enum {
    ADXT_STATUS_DECODING_HEADER = 1,
    ADXT_STATUS_BUFFERING = 2,
    ADXT_STATUS_PLAYING = 3,
    ADXT_STATUS_DRAINING = 4,
    ADXT_STATUS_ERROR = 6,
    ADXT_STREAM_TYPE_FILE = 0,
    ADXT_STREAM_TYPE_RANGE = 1,
    ADXT_STREAM_TYPE_MEMORY = 2,
    ADXT_STREAM_TYPE_LINKED = 3,
    ADXSJD_STATUS_HEADER_READY = 2,
    ADXSJD_STATUS_INPUT_END = 3,
    ADXSTM_STATUS_READING = 2,
    ADXSTM_STATUS_END = 3,
    ADXSTM_STATUS_ERROR = 4,
    ADXT_SECTOR_SIZE = 0x800,
    ADXT_MIN_PLAY_DATA = 0x40
};

typedef s32 (*Fn1)(u32, s32);
typedef s32 (*Fn2)(u32, s32, u32, void *);
typedef s32 (*Fn3)(u32, s32, void *);

struct Vec {
    u32 *a;
    u32 b;
};

u32 lbl_8017E5A8[4];
extern u32 lbl_80178CB8[];

#pragma readonly_strings on

extern void ADXERR_CallErrFunc1(const char *);
extern void ADXERR_CallErrFunc2(const char *, char *);
extern void ADXT_Stop(ADXTHandle *);
extern void *memset(void *, int, u32);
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
extern s32 ADXSJD_GetSpsdInfo(void *);
extern s16 ADXSJD_GetDefPan(void *, s32);
extern s16 ADXSJD_GetDefOutVol(void *);
extern void ADXSJD_RestoreSnapshot(void *);
extern u32 ADXSJD_TakeSnapshot(void *);
extern void ADXSJD_SetTrapNumSmpl(void *, s32);
extern void ADXSJD_SetTrapDtLen(void *, s32);
extern void ADXSJD_SetTrapCnt(void *, s32);
extern void ADXSJD_EntryTrapFunc(void *, void (*)(void *), void *);
extern void ADXSJD_SetLnkSw(void *, s32);
extern u32 ADXSJD_SetDecPos(void *);
extern void ADXSJD_Stop(void *);
extern void ADXSJD_Start(void *);
extern void ADXSJD_ExecHndl(void *);
extern void ADXSJD_TermSupply(void *);
extern void ADXSJD_SetMaxDecSmpl(void *, s32);
extern void ADXRNA_SetTransSw(void *, s32);
extern s32 ADXRNA_GetNumData(void *);
extern s32 ADXRNA_GetNumRoom(void *);
extern void ADXRNA_SetPlaySw(void *, s32);
extern void ADXRNA_SetBitPerSmpl(void *, s32);
extern void ADXRNA_SetSfreq(void *, s32);
extern void ADXRNA_SetNumChan(void *, s32);
extern void ADXRNA_SetTotalNumSmpl(void *, s32);
extern void ADXRNA_SetOutVol(AXRNAHandle *, s32);
extern void ADXRNA_SetStmHdInfo(void *, s32);
extern void ADXRNA_SetOutPan(void *, s32, s32);
extern s32 ADXT_GetNumChan(void *);
extern s32 ADXT_GetStat(char *);
extern void adxt_start_stm(ADXTHandle *, s32, s32, s32, s32);
extern s32 ADXSTM_GetStat(void *);
extern void ADXSTM_SetEos(void *, s32);
extern void ADXSTM_EntryEosFunc(void *, void (*)(void *), void *);
extern s32 ADXSTM_Seek(void *, s32);
extern s32 LSC_GetStat(void *);
extern void ADXERR_ItoA2(s32, s32, char *, s32);
extern void ADXT_GetTranspose(ADXTHandle *, s32 *, s32 *);
extern void ADXT_SetTranspose(ADXTHandle *, s32, s32);
extern void ADXAMP_SetSfreq(void *, s32);
extern s32 ADX_DecodeFooter(void *, u32, s16 *);
extern s32 ADX_ScanInfoCode(signed char *, int, short *);
extern void SJ_SplitChunk(const SJCK *, s32, SJCK *, SJCK *);

void adxt_stat_decinfo(ADXTHandle *adxt);
void adxt_nlp_trap_entry(void *object);
void adxt_set_outpan(ADXTHandle *handle);
void adxt_eos_entry(void *object);
void adxt_trap_entry(void *object);
void adxt_trap_entry_lps(void *object);

void ADXT_ExecHndl(u32 arg0) {
    struct Vec loc;
    u8 *g = (u8 *)&lbl_8017E5A8;

    if (arg0 == 0) {
        ADXERR_CallErrFunc1("E02080842 ADXT_ExecHndl: parameter error");
    } else {
        if (*(s8 *)(arg0 + 1) == 3) {
            if (ADXSJD_GetStat((void *)*(u32 *)(arg0 + 4)) == 3) {
                s32 n = ADXSJD_GetNumChan((void *)*(u32 *)(arg0 + 4));
                s32 i;
                u32 q = arg0;

                *(u32 *)(g + 8) = n;
                for (i = 0; i < n; i++) {
                    u32 v = *(u32 *)(q + 0x18);
                    s32 res = ((Fn1)*(u32 *)((u8 *)*(u32 *)v + 0x24))(v, 1);

                    *(u32 *)(g + 4) = res;
                    if (res >= 0x40) {
                        break;
                    }
                    q += 4;
                }
                if (i == n) {
                    ADXRNA_SetTransSw((void *)*(u32 *)(arg0 + 0xc), 0);
                    *(u8 *)((u8 *)arg0 + 1) = 4;
                }
            }
        } else if (*(s8 *)(arg0 + 1) == 1) {
            adxt_stat_decinfo((ADXTHandle *)arg0);
        } else if (*(s8 *)(arg0 + 1) == 2) {
            u32 b;
            u32 a = *(u32 *)(arg0 + 0xc);
            s32 n1;
            s32 n2;

            b = *(u32 *)(arg0 + 4);
            n1 = ADXRNA_GetNumData((void *)a);
            n2 = ADXRNA_GetNumRoom((void *)a);
            if (n1 < (*(s32 *)(arg0 + 0x48) << 1) &&
                n2 > ADXSJD_GetBlkSmpl((void *)b) &&
                ADXSJD_GetStat((void *)*(u32 *)(arg0 + 4)) != 3) {
                goto L390; /* Keep the verified branch to L390. */
            }
            if (*(s8 *)(arg0 + 0x70) == 0) {
                if (*(s8 *)(arg0 + 0x72) == 0) {
                    ADXRNA_SetPlaySw((void *)a, 1);
                    *(u32 *)((u8 *)arg0 + 0x9c) = 0;
                    *(u32 *)((u8 *)arg0 + 0xa0) = lbl_80178CB8[0];
                }
                *(u8 *)((u8 *)arg0 + 1) = 3;
            }
            *(u8 *)((u8 *)arg0 + 0x71) = 1;
        L390:
            if (ADXSJD_GetStat((void *)*(u32 *)(arg0 + 4)) == 3) {
                s32 cnt = ADXT_GetNumChan((void *)arg0);
                s32 i;
                u32 v;
                u32 sz;
                u32 q;

                q = arg0;
                i = 0;
                sz = (*(s32 *)(arg0 + 0x48) * cnt) << 1;
                while (i < cnt) {
                    v = *(u32 *)(q + 0x18);
                    ((Fn2)*(u32 *)((u8 *)*(u32 *)v + 0x18))(v, 0, sz, &loc);
                    memset(loc.a, 0, loc.b);
                    ((Fn3)*(u32 *)((u8 *)*(u32 *)v + 0x20))(v, 1, &loc);
                    q += 4;
                    i++;
                }
            }
        } else if (*(s8 *)(arg0 + 1) == 4) {
            *(u32 *)(g + 0) = ADXRNA_GetNumData((void *)*(u32 *)((u8 *)arg0 + 0xc));
            if (ADXRNA_GetNumData((void *)*(u32 *)(arg0 + 0xc)) <= 0) {
                ADXRNA_SetPlaySw((void *)*(u32 *)(arg0 + 0xc), 0);
                *(u8 *)((u8 *)arg0 + 1) = 5;
            }
        }

        if (*(u32 *)(arg0 + 8) != 0) {
            if (ADXT_GetStat((char *)arg0) != 0) {
                switch (*(s8 *)(arg0 + 2)) {
                case 0:
                case 1:
                    if (ADXSTM_GetStat((void *)*(u32 *)(arg0 + 8)) == 3) {
                        ADXSJD_TermSupply((void *)*(u32 *)(arg0 + 4));
                    }
                    break;
                case 2:
                    ADXSJD_TermSupply((void *)*(u32 *)(arg0 + 4));
                    break;
                case 3:
                    break;
                }
            }
        }
        if (*(u32 *)(arg0 + 8) != 0) {
            if (ADXSTM_GetStat((void *)*(u32 *)(arg0 + 8)) == 4) {
                *(s16 *)((u8 *)arg0 + 0x60) = -1;
                *(u8 *)((u8 *)arg0 + 1) = 6;
            }
        }
        if (*(u32 *)(arg0 + 0x94) != 0) {
            if (LSC_GetStat((void *)*(u32 *)(arg0 + 0x94)) == 3) {
                *(s16 *)((u8 *)arg0 + 0x60) = -1;
                *(u8 *)((u8 *)arg0 + 1) = 6;
            }
        }
    }
}

void adxt_stat_decinfo(ADXTHandle *adxt) {
    void *sjd;
    s32 nch;
    s32 sfreq;
    s32 total;
    s32 block;
    s32 offset;
    s32 nsmpl;
    s32 nsct;
    s32 format;
    s32 loop;
    s32 lvol;
    s32 rvol;
    char buf[32];

    sjd = adxt->decoder;
    lvol = 0;
    rvol = 0;
    if ((adxt->stream_type == 0 || adxt->stream_type == 1) && adxt->pending_stream_start == 1) {
        if (ADXSTM_GetStat(adxt->stream) == 2) {
            return;
        }
        if (adxt->stream_sj != NULL) {
            adxt->stream_sj->interface->reset(adxt->stream_sj);
        }
        adxt_start_stm(adxt, adxt->pending_filename, adxt->pending_directory,
                    adxt->pending_file_offset, adxt->pending_file_sectors);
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
    total = ADXSJD_GetNumLoop(sjd);
    if (total > 0) {
        adxt->maximum_decode_samples = sfreq / adxt->server_frequency * 3;
    } else {
        adxt->maximum_decode_samples = sfreq / adxt->server_frequency * 3 / 2;
    }
    block = ADXSJD_GetBlkSmpl(sjd) * 2;
    adxt->maximum_decode_samples = (adxt->maximum_decode_samples + block) / block * block;
    ADXSJD_SetMaxDecSmpl(sjd, adxt->maximum_decode_samples);

    if (total > 0) {
        if (adxt->stream_type == 2) {
            adxt->link_data_length = 0;
        } else {
            offset = ADXSJD_GetLpEndOfst(sjd);
            adxt->link_data_length = 0x800 - offset % 0x800;
            adxt->link_data_length = adxt->link_data_length % 0x800;
            nsct = (offset + 0x7FF) / 0x800;
            adxt->eos_sector = nsct;
            ADXSTM_SetEos(adxt->stream, nsct);
            ADXSTM_EntryEosFunc(adxt->stream, adxt_eos_entry, adxt);
        }
        ADXSJD_GetLpEndPos(sjd);
        adxt->loop_sample_count = ADXSJD_GetLpStartPos(sjd);
        ADXSJD_SetTrapNumSmpl(sjd, adxt->loop_sample_count);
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
    format = ADXSJD_GetOutBps(sjd);
    ADXRNA_SetBitPerSmpl(adxt->rna, format);
    ADXRNA_SetSfreq(adxt->rna, sfreq);
    ADXRNA_SetNumChan(adxt->rna, nch);
    ADXRNA_SetTotalNumSmpl(adxt->rna, nsmpl);
    ADXRNA_SetOutVol(adxt->rna, adxt->output_volume + ADXSJD_GetDefOutVol(adxt->decoder));
    ADXT_GetTranspose(adxt, &lvol, &rvol);
    if (lvol != 0 || rvol != 0) {
        ADXT_SetTranspose(adxt, lvol, rvol);
    }
    adxt_set_outpan(adxt);
    if (adxt->amplifier != NULL) {
        ADXAMP_SetSfreq(adxt->amplifier, sfreq);
    }
    if (ADXSJD_GetFormat(sjd) == 2) {
        loop = ADXSJD_GetSpsdInfo(sjd);
        ADXRNA_SetStmHdInfo(adxt->rna, loop);
    }
    ADXRNA_SetTransSw(adxt->rna, 1);
    adxt->status = 2;
}

void adxt_nlp_trap_entry(void *object) {
    ADXTHandle *handle = (ADXTHandle *)object;
    void (*fzgx_live_)(SJ *sj, int channel, int max_size, SJCK *chunk);
    const SJInterface *fzgx_live;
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
    fzgx_live = input->interface;
    fzgx_live_ = fzgx_live->get_chunk;
    fzgx_live_(input, 1, 0x7FFFFFFF, &chunk1);
    fzgx_live = input->interface;
    fzgx_live_ = fzgx_live->get_chunk;
    fzgx_live_(input, 1, 0x7FFFFFFF, &chunk2);
    if (ADX_DecodeFooter(chunk1.data, chunk1.len, &info1) != 0) {
        handle->link_enabled = 0;
        fzgx_live = input->interface;
        fzgx_live->unget_chunk(input, 1, &chunk2);
        fzgx_live = input->interface;
        fzgx_live->unget_chunk(input, 1, &chunk1);
        return;
    }
    nbyte = info1;
    scan1 = ADX_ScanInfoCode((signed char *)chunk1.data + nbyte, chunk1.len - nbyte, &info1);
    if (scan1 == 0) {
        scan2 = -1;
    } else {
        scan2 = ADX_ScanInfoCode((signed char *)chunk2.data, chunk2.len, &info2);
    }
    nbyte = nbyte + info1;
    link_off = (s16)(info2);
    if (scan1 != 0 && scan2 != 0) {
        fzgx_live = input->interface;
        fzgx_live->unget_chunk(input, 1, &chunk2);
        fzgx_live = input->interface;
        fzgx_live->unget_chunk(input, 1, &chunk1);
        handle->link_enabled = 0;
        return;
    }
    if (scan1 == 0) {
        fzgx_live = input->interface;
        fzgx_live->unget_chunk(input, 1, &chunk2);
        SJ_SplitChunk(&chunk1, nbyte, &chunk1, &remainder1);
        fzgx_live = input->interface;
        fzgx_live->put_chunk(input, 0, &chunk1);
        fzgx_live = input->interface;
        fzgx_live->unget_chunk(input, 1, &remainder1);
    } else {
        fzgx_live = input->interface;
        fzgx_live->put_chunk(input, 0, &chunk1);
        SJ_SplitChunk(&chunk2, link_off, &chunk2, &remainder2);
        fzgx_live = input->interface;
        fzgx_live->put_chunk(input, 0, &chunk2);
        fzgx_live = input->interface;
        fzgx_live->unget_chunk(input, 1, &remainder2);
    }
    handle->linked_decoded_samples += ADXSJD_SetDecPos(decoder);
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
        default_pan[channel] = ADXSJD_GetDefPan(handle->decoder, channel);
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
    input->interface->get_chunk(input, 1, handle->link_data_length, &chunk);
    if (chunk.len < handle->link_data_length) {
        ADXERR_CallErrFunc1("E8101201 adxt_trap_entry: not enough data");
    }
    input->interface->put_chunk(input, 0, &chunk);
    ADXSJD_SetTrapCnt(decoder, 0);
    loop_sample_count = loop_end_position - loop_start_position;
    handle->loop_sample_count = loop_sample_count;
    ADXSJD_SetTrapNumSmpl(decoder, loop_sample_count);
    ADXSJD_SetTrapDtLen(decoder, loop_start_offset);
    ADXSJD_SetLnkSw(decoder, loop_start_position);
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
    u32 value_1;
    u32 value_2;
    u32 value_3;
    u32 diff;

    obj = p->decoder;
    value_1 = ADXSJD_GetLpStartPos(obj);
    value_2 = ADXSJD_GetLpStartOfst(obj);
    value_3 = ADXSJD_GetLpEndPos(obj);
    ADXSJD_TakeSnapshot(obj);
    ADXSJD_SetTrapCnt(obj, 0);
    diff = value_3 - value_1;
    p->loop_sample_count = diff;
    ADXSJD_SetTrapNumSmpl(obj, diff);
    ADXSJD_SetTrapDtLen(obj, value_2);
    ADXSJD_SetLnkSw(obj, value_1);
    ADXSJD_EntryTrapFunc(obj, adxt_trap_entry, p);
}
