#include "sofdec/mps.h"
#include "sofdec/sfd_handle.h"

/* sfd_con.c (CRI SFD): concatenated playback, and SFD_GetHdrInf, which finds what kind of movie the start
 * of a file is. Nothing in the retail code shows whether SFD_GetHdrInf is in a file of its own. The library
 * is compiled with deferred inlining, so this file is in the opposite order of the retail code. */

/* The header of an MPEG audio frame. */
typedef struct SfdAudioFrame {
    u8 layer;
    u8 protection;
    u8 bit_rate;
    u8 frequency;
    u8 padding;
    u8 private_bit;
    u8 mode;
    u8 mode_extension;
    u8 copyright;
    u8 original;
    u8 emphasis;
} SfdAudioFrame;

extern const SfdTransportInterface SFD_tr_ad_adxt; /* SFD_tr_ad_adxt */
extern const SfdTransportInterface SFD_tr_sd_mps; /* SFD_tr_sd_mps */
extern const SfdTransportInterface SFD_tr_vd_mpv; /* SFD_tr_vd_mpv */

#include "msl/string.h"
u8 *MPV_SearchDelim(u8 *data, int size, u32 mask);          /* MPV_SearchDelim */
int SFADXT_IsHeader(u8 *data, int size, int *header_size);       /* ADX header test */
void sfhds_ParseRawHeader(SfdHeaderState *header);
int SFHDS_IsSfdHeader(u8 *data, int size);
void *MEM_Copy(void *destination, const void *source, u32 size); /* MEM_Copy */

const int sfd_frame_rate_table[9] = {0, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000};
const int sfd_audio_channel_counts[4] = {2, 2, 2, 1};
const int sfd_audio_sample_rates[4] = {44100, 48000, 32000, 0};

u8 sfd_hds_adx_header_buffer[0x800];
SfdHeaderState sfd_hds_header_state;
SfdAudioFrame sfd_hds_audio_frame;

void sfd_AnalyzeHeaderInf(u8 *data, int size, SfdHeaderInf *inf);

/* SFD_GetHdrInf */
void SFD_GetHdrInf(u8 *data, int size, SfdHeaderInf *inf) {
    int token;

    SFLIB_LockCs(&token);
    sfd_AnalyzeHeaderInf(data, size, inf);
    if (inf->video != 0 || inf->audio != 0 || inf->pack_size == -1) {
        inf->is_sofdec = 1;
    }
    if (inf->video == &SFD_tr_vd_mpv) {
        int width = (inf->width + 15) / 16;
        int height = (inf->height + 15) / 16;

        if (width * height > 0x654) {
            inf->video = 0;
        }
    }
    if (inf->video != 0 || inf->audio != 0) {
        inf->is_valid = 1;
    }
    SFLIB_UnlockCs(&token);
}

static u8 *sfd_SearchAudioFrame(u8 *data, int size, SfdAudioFrame *frame) {
    for (; size >= 4; data++, size--) {
        if (data[0] != 0xFF) {
            continue;
        }
        if ((data[1] & 0xF8) != 0xF8) {
            continue;
        }
        frame->layer = (data[1] >> 1) & 3;
        frame->protection = data[1] & 1;
        frame->bit_rate = (data[2] >> 4) & 15;
        frame->frequency = (data[2] >> 2) & 3;
        frame->padding = (data[2] >> 1) & 1;
        frame->private_bit = data[2] & 1;
        frame->mode = (data[3] >> 6) & 3;
        frame->mode_extension = (data[3] >> 4) & 3;
        frame->copyright = (data[3] >> 3) & 1;
        frame->original = (data[3] >> 2) & 1;
        frame->emphasis = data[3] & 3;
        if (frame->layer == 0) {
            continue;
        }
        if (frame->bit_rate == 15) {
            continue;
        }
        if (frame->frequency == 3) {
            continue;
        }
        return data;
    }
    return 0;
}

static int sfd_AnalyzeMpegAudio(u8 *data, int size, SfdHeaderInf *inf) {
    SfdAudioFrame frame;

    data = sfd_SearchAudioFrame(data, size, &frame);
    if (data != 0) {
        if (frame.layer == 2 && frame.bit_rate != 0 && frame.frequency == 0) {
            inf->channel_count = sfd_audio_channel_counts[frame.mode];
            inf->sample_rate = sfd_audio_sample_rates[frame.frequency];
        }
        sfd_hds_audio_frame = frame;
        return 1;
    }
    return 0;
}

static void sfd_InitHeaderInf(SfdHeaderInf *inf) {
    memset(inf, 0, sizeof(*inf));
    inf->is_sofdec = 0;
    inf->is_valid = 0;
    inf->system = 0;
    inf->video = 0;
    inf->audio = 0;
    inf->pack_size = 0;
    inf->width = 0;
    inf->height = 0;
    inf->byte_rate = 0;
    inf->frame_rate = 0;
    inf->vbv_size = 0;
    inf->channel_count = 0;
    inf->sample_rate = 0;
}

int sfd_AnalyzeSystemStream(u8 *data, int size, SfdHeaderInf *inf);
int sfd_AnalyzeMpegVideo(u8 *data, int size, SfdHeaderInf *inf);
int sfd_AnalyzeAdxAllOffsets(u8 *data, int size, SfdHeaderInf *inf);

void sfd_AnalyzeHeaderInf(u8 *data, int size, SfdHeaderInf *inf) {
    sfd_InitHeaderInf(inf);
    if (sfd_AnalyzeSystemStream(data, size, inf) != 0) {
        return;
    }
    if (sfd_AnalyzeMpegVideo(data, size, inf) != 0) {
        return;
    }
    if (sfd_AnalyzeAdxAllOffsets(data, size, inf) != 0) {
        return;
    }
    if (sfd_AnalyzeMpegAudio(data, size, inf) != 0) {
        return;
    }
}

static u8 *sfd_SearchPack(u8 *data, int size) {
    while (size >= 4) {
        if (MPS_CheckDelim(data) == MPS_DELIM_PACK) {
            return data;
        }
        data++;
        size--;
    }
    return 0;
}

static void sfd_GetMuxRate(u8 *data, int size, int *mux_rate) {
    MpsHandle *decoder;
    MpsPackHeader pack;
    int consumed;
    int header_flags;

    decoder = MPS_Create();
    if (decoder != 0) {
        MPS_DecHd(decoder, data, size, &consumed, &header_flags);
        if ((header_flags & MPS_DELIM_PACK) != 0) {
            MPS_GetPackHd(decoder, &pack);
            MPS_Destroy(decoder);
            *mux_rate = pack.mux_rate;
        }
    }
}

/* The distance of the first packs, 0 if there is none, -1 if they differ. */
static int sfd_GetPackSize(u8 *data, int size, int *mux_rate) {
    u8 *first;
    u8 *second;
    u8 *third;
    int pack_size;

    first = sfd_SearchPack(data, size);
    if (first == 0) {
        return 0;
    }
    second = sfd_SearchPack(first + 1, size - (first - data) - 1);
    if (second == 0) {
        return 0;
    }
    third = sfd_SearchPack(second + 1, size - (second - data) - 1);
    if (third == 0) {
        return 0;
    }
    pack_size = second - first;
    if (pack_size != third - second) {
        return -1;
    }
    if ((first - data) % pack_size != 0) {
        return -1;
    }
    sfd_GetMuxRate(first, size - (first - data), mux_rate);
    return pack_size;
}

static void sfd_AnalyzeSfdHeader(u8 *data, int size, SfdHeaderInf *inf) {
    int step;
    int tries;
    SfdHeaderState *header;
    int copy_size;

    inf->system = &SFD_tr_sd_mps;
    tries = 0;
    step = inf->pack_size;
    for (;;) {
        if (SFHDS_IsSfdHeader(data, size) != 0) {
            break;
        }
        data += step;
        size -= step;
        if (tries >= 3 || size <= 0) {
            return;
        }
        tries++;
    }
    header = &sfd_hds_header_state;
    copy_size = 0x800;
    if (size < copy_size) {
        copy_size = size;
    }
    MEM_Copy(header->raw_header, data, copy_size);
    header->raw_header_size = copy_size;
    sfhds_ParseRawHeader(header);
    if (header->processed != 0 && header->byte_rate > 0) {
        inf->byte_rate = header->byte_rate;
    }
}

void sfd_AnalyzeAudioPackets(u8 *data, int size, SfdHeaderInf *inf);

int sfd_AnalyzeSystemStream(u8 *data, int size, SfdHeaderInf *inf) {
    int mux_rate = 0;
    int pack_size;

    pack_size = sfd_GetPackSize(data, size, &mux_rate);
    if (pack_size == 0) {
        return 0;
    }
    inf->pack_size = pack_size;
    if (pack_size == -1) {
        return 1;
    }
    if (mux_rate != -1 && mux_rate > 0) {
        inf->byte_rate = mux_rate * 50;
    }
    sfd_AnalyzeSfdHeader(data, size, inf);
    sfd_AnalyzeAudioPackets(data, size, inf);
    sfd_AnalyzeMpegVideo(data, size, inf);
    return 1;
}

static u8 *sfd_SearchPacket(u8 *data, int size) {
    while (size >= 4) {
        if (MPS_CheckDelim(data) == MPS_DELIM_PKET) {
            return data;
        }
        data++;
        size--;
    }
    return 0;
}

static u8 *sfd_GetPayload(u8 *packet, u8 *end) {
    MpsHandle *decoder;
    int consumed;
    int header_flags;
    int rest;

    decoder = MPS_Create();
    if (decoder == 0) {
        rest = end - packet;
        return packet + (rest > 6 ? 6 : rest);
    }
    MPS_DecHd(decoder, packet, end - packet, &consumed, &header_flags);
    MPS_Destroy(decoder);
    return packet + consumed;
}

static int sfd_Min(int a, int b) {
    return a < b ? a : b;
}

void sfd_AnalyzeAudioPackets(u8 *data, int size, SfdHeaderInf *inf) {
    u8 *end = data + size;
    int pack_size = inf->pack_size;
    u8 *packet;
    u8 *audio;
    int audio_size;
    int skipped;

    while (size > 0) {
        packet = sfd_SearchPacket(data, size);
        if (packet == 0) {
            break;
        }
        if (packet[3] >= 0xC0 && packet[3] <= 0xDF) {
            audio = sfd_GetPayload(packet, end);
            audio_size = sfd_Min(end - audio, pack_size);
            if (sfd_AnalyzeAdxAllOffsets(audio, audio_size, inf) != 0) {
                break;
            }
            if (sfd_AnalyzeMpegAudio(audio, audio_size, inf) != 0) {
                break;
            }
        }
        skipped = packet - data;
        data = &data[skipped + 1];
        size -= skipped + 1;
    }
}

static int sfd_AnalyzeAdx(u8 *data, int size, SfdHeaderInf *inf) {
    int copy_size;
    u8 *adx;
    int header_size;

    copy_size = size < 0x800 ? size : 0x800;
    memcpy(sfd_hds_adx_header_buffer, data, copy_size);
    adx = sfd_hds_adx_header_buffer;
    while (copy_size > 0) {
        if (SFADXT_IsHeader(adx, copy_size, &header_size) != 0) {
            inf->audio = &SFD_tr_ad_adxt;
            inf->channel_count = adx[7];
            inf->sample_rate = (adx[8] << 24) | (adx[9] << 16) | (adx[10] << 8) | adx[11];
            return 1;
        }
        adx += 4;
        copy_size -= 4;
    }
    return 0;
}

int sfd_AnalyzeAdxAllOffsets(u8 *data, int size, SfdHeaderInf *inf) {
    if (sfd_AnalyzeAdx(data, size, inf) != 0) {
        return 1;
    }
    if (sfd_AnalyzeAdx(data + 2, size - 2, inf) != 0) {
        return 1;
    }
    if (sfd_AnalyzeAdx(data + 1, size - 1, inf) != 0) {
        return 1;
    }
    if (sfd_AnalyzeAdx(data + 3, size - 3, inf) != 0) {
        return 1;
    }
    return 0;
}

/* The sequence header of MPEG video. */
int sfd_AnalyzeMpegVideo(u8 *data, int size, SfdHeaderInf *inf) {
    u8 *header;
    u8 header_byte4, header_byte5, header_byte6, header_byte7, header_byte8, header_byte9, header_byte10, header_byte11;
    int skipped;

    while (size > 0) {
        header = MPV_SearchDelim(data, size, 0x40);
        if (header == 0) {
            return 0;
        }
        skipped = header - data;
        data = &data[skipped + 1];
        size -= skipped + 1;
        header_byte4 = header[4];
        header_byte5 = header[5];
        header_byte6 = header[6];
        header_byte7 = header[7];
        header_byte8 = header[8];
        header_byte9 = header[9];
        header_byte10 = header[10];
        header_byte11 = header[11];
        if ((header_byte7 >> 4) == 0) {
            continue;
        }
        header_byte7 &= 15;
        if (header_byte7 < 1 || header_byte7 > 8) {
            continue;
        }
        if (((header_byte10 >> 5) & 1) == 0) {
            continue;
        }
        inf->width = (header_byte4 << 4) | (header_byte5 >> 4);
        inf->height = ((header_byte5 & 15) << 8) | header_byte6;
        if (inf->byte_rate == 0) {
            inf->byte_rate = ((header_byte8 << 10) | (header_byte9 << 2) | ((u32)header_byte10 >> 6)) * 50;
        }
        inf->frame_rate = sfd_frame_rate_table[header_byte7];
        inf->vbv_size = (((header_byte10 & 31) << 5) | (header_byte11 >> 3)) << 11;
        inf->video = &SFD_tr_vd_mpv;
        break;
    }
    return 1;
}

int SFD_SetConcatPlay(SfdHandle *handle) {
    if (SFLIB_CheckHn(handle) != 0) {
        return SFLIB_SetErr(0, 0xFF000161);
    }
    SFSET_SetCond(handle, 49, 1);
    return 0;
}

int SFCON_IsEndcodeSkip(SfdHandle *handle) {
    return SFSET_GetCond(handle, 49) != 0;
}

int SFCON_IsSystemEndcodeSkip(SfdHandle *handle) {
    if (SFSET_GetCond(handle, 49) != 0 || SFSET_GetCond(handle, 56) != 0) {
        return 1;
    }
    return 0;
}

int SFCON_IsVideoEndcodeSkip(SfdHandle *handle) {
    if (SFSET_GetCond(handle, 49) != 0 || SFSET_GetCond(handle, 57) != 0) {
        return 1;
    }
    return 0;
}

void SFCON_UpdateConcatTime(SfdHandle *handle, int concat_time) {
    SfdTimerState *timer = &handle->timer_state;
    int token;
    int write_index;

    SFLIB_LockCs(&token);
    timer->concat_fields[1] += concat_time;
    write_index = timer->concat_fields[2];
    write_index++;
    timer->concat_times[write_index % 32] = timer->concat_fields[1];
    timer->concat_fields[2] = write_index;
    SFLIB_UnlockCs(&token);
}

int SFCON_WriteTotSmplQue(SfdHandle *handle, int samples, int sample_rate) {
    SfdTimerState *timer = &handle->timer_state;
    int token;
    int result;

    SFLIB_LockCs(&token);
    if (timer->total_fields[1] - timer->total_fields[2] >= 32) {
        result = 0;
    } else {
        timer->total_sample_rate = sample_rate;
        result = 1;
        timer->total_samples[timer->total_fields[1] % 32] = samples;
        timer->total_fields[1]++;
    }
    SFLIB_UnlockCs(&token);
    return result;
}

int SFCON_ReadTotSmplQue(SfdHandle *handle, int *samples, int *sample_rate) {
    SfdTimerState *timer = &handle->timer_state;
    int token;
    int result;

    SFLIB_LockCs(&token);
    if (timer->total_fields[1] - timer->total_fields[2] <= 0) {
        result = 0;
        *samples = -1;
    } else {
        result = 1;
        *sample_rate = timer->total_sample_rate;
        *samples = timer->total_samples[timer->total_fields[2] % 32];
        timer->total_fields[2]++;
    }
    SFLIB_UnlockCs(&token);
    return result;
}
