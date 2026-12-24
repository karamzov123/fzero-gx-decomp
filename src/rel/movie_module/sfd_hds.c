#include "sofdec/sfd_handle.h"
#include "sofdec/sfh.h"

s32 SFMPS_GetConcatCnt(SfdHandle *handle);
void *MEM_Copy(void *destination, const void *source, u32 size);

u8 sfd_hds_handle_work[0x20 * sizeof(SFHHandle) + 8] __attribute__((aligned(8)));

static inline SfdHeaderState *sfhds_GetSeekHeader(SfdHandle *handle) {
    if (handle->seek_state.work == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(handle) > 0) {
        return 0;
    }
    return &handle->seek_state.work->header;
}

static inline void sfhds_PublishElementCounts(SfdHandle *handle) {
    handle->playback_settings.stream_values[3] = handle->header_state.audio_element_count;
    handle->playback_settings.stream_values[4] = handle->header_state.video_element_count;
    handle->playback_settings.stream_values[5] = handle->header_state.private_element_count;
}

static inline s32 sfhds_IsSfdHeader(const u8 *data, s32 size) {
    SFHHandle *decoder;
    s32 is_sfd_header;

    decoder = SFH_Create(data, size);
    if (decoder == 0) {
        return 0;
    }
    if (SFH_IsSfdHeader(decoder, &is_sfd_header) == 0) {
        is_sfd_header = 0;
    }
    SFH_Destroy(decoder);
    return is_sfd_header;
}

s32 sfhds_ProcessHeaderData(SfdHandle *handle, const u8 *data, s32 size);
void sfhds_ParseRawHeader(SfdHeaderState *header);
void sfhds_ParseHeader(SFHHandle *decoder, SfdHeaderState *header);

void SFHDS_Init(void) {
    SFH_Init(0x20, (SFHHandle *)sfd_hds_handle_work);
}

void SFHDS_Finish(void) {
    SFH_Finish();
}

void SFHDS_InitFhd(SfdHeaderState *header) {
    header->processed = 0;
    header->mux_version_major = 0;
    header->mux_version_minor = 0;
    header->byte_rate = 0;
    header->raw_header_size = 0;
}

void SFHDS_FinishFhd(SfdHeaderState *header) {
    header->processed = 0;
    header->byte_rate = 0;
    header->raw_header_size = 0;
}

static inline s32 sfhds_ReadBytes(const u8 *data, s32 count) {
    s32 value = *data++;
    s32 i;

    for (i = 1; i < count; i++) {
        value <<= 8;
        value |= *data++;
    }
    return value;
}

s32 SFHDS_SetHdr(SfdHandle *handle, s32 stream_index, const u8 *data, s32 size, s32 *header_flag) {
    s32 code;

    *header_flag = 0;
    if (stream_index != 2) {
        return 0;
    }
    data -= 6;
    size += 6;
    code = sfhds_ReadBytes(data, 4);
    if (code != 0x1BF) {
        data -= 2;
        size += 2;
        code = sfhds_ReadBytes(data, 4);
        if (code != 0x1BF) {
            return 0;
        }
    }
    if (sfhds_IsSfdHeader(data - 12, size + 12) == 0) {
        return 0;
    }
    *header_flag = sfhds_ProcessHeaderData(handle, data - 12, size + 12);
    return 1;
}

s32 SFHDS_IsSfdHeader(const u8 *data, s32 size) {
    return sfhds_IsSfdHeader(data, size);
}

s32 sfhds_ProcessHeaderData(SfdHandle *handle, const u8 *data, s32 size) {
    SfdHeaderState *seek_header;
    s32 copy_size;

    if (handle->header_state.processed != 0) {
        return 0;
    }
    copy_size = sizeof(handle->header_state.raw_header);
    if (size < copy_size) {
        copy_size = size;
    }
    MEM_Copy(handle->header_state.raw_header, data, copy_size);
    handle->header_state.raw_header_size = copy_size;
    sfhds_ParseRawHeader(&handle->header_state);
    sfhds_PublishElementCounts(handle);
    seek_header = sfhds_GetSeekHeader(handle);
    if (seek_header != 0) {
        *seek_header = handle->header_state;
    }
    return 1;
}

void SFHDS_ReprocessHdr(SfdHandle *handle) {
    SfdHeaderState *seek_header = sfhds_GetSeekHeader(handle);

    if (seek_header != 0) {
        handle->header_state = *seek_header;
        sfhds_ParseRawHeader(&handle->header_state);
        sfhds_PublishElementCounts(handle);
    }
}

void sfhds_ParseRawHeader(SfdHeaderState *header) {
    SFHHandle *decoder = SFH_Create(header->raw_header, header->raw_header_size);

    if (decoder != 0) {
        sfhds_ParseHeader(decoder, header);
        SFH_Destroy(decoder);
    }
}

static inline s32 sfhds_SearchStmId(SFHHandle *decoder, s32 first, s32 last, s32 *value) {
    s32 index;
    for (index = first; index <= last; index++) {
        if (SFH_IsExistStmId(decoder, index, value) != 0 && *value != 0) {
            return index;
        }
    }
    return 0;
}

static inline s32 sfhds_AnlyHdrSize(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyHdrSize(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyPackType(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyPackType(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyPketSizeLen(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyPketSizeLen(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyPackSize(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyPackSize(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyElemNum(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyElemNum(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyAudioElemNum(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyAudioElemNum(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyVideoElemNum(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyVideoElemNum(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyPrivateElemNum(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyPrivateElemNum(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyMaxAudioLen(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyMaxAudioLen(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyMaxVideoLen(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyMaxVideoLen(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyMaxFrmNum(SFHHandle *decoder) {
    s32 value;

    if (SFH_AnlyMaxFrmNum(decoder, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyAudioCodec(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyAudioCodec(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyAudioLayer(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyAudioLayer(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyAudioChNum(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyAudioChNum(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyAudioSmplRate(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyAudioSmplRate(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyVideoCodec(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyVideoCodec(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyVideoBitRate(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyVideoBitRate(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyVideoPicRate(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyVideoPicRate(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyFtrColType(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyFtrColType(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyFtrPicType(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyFtrPicType(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyFtrFixFlag(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyFtrFixFlag(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyFtrSeqHdrFix(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyFtrSeqHdrFix(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyFtrExpand(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyFtrExpand(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyFtrGopN(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyFtrGopN(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline s32 sfhds_AnlyFtrGopM(SFHHandle *decoder, s32 number) {
    s32 value;

    if (SFH_AnlyFtrGopM(decoder, number, &value) == 0) {
        return -1;
    }
    return value;
}

static inline void sfhds_ParseVideo(SFHHandle *decoder, SfdHeaderState *header) {
    s32 number = header->video_stream;
    s32 effective_features;

    header->video.codec = sfhds_AnlyVideoCodec(decoder, number);
    header->video.bit_rate = sfhds_AnlyVideoBitRate(decoder, number);
    if (SFH_AnlyVideoSize(decoder, number, &header->video.width, &header->video.height) == 0) {
        header->video.width = -1;
        header->video.height = -1;
    }
    header->video.picture_rate = sfhds_AnlyVideoPicRate(decoder, number);
    if (SFH_IsEffFtrInf(decoder, number, &effective_features) == 0) effective_features = 0;
    header->video.has_effective_features = (effective_features != 0);
    if (effective_features != 0) {
        header->video.color_type = sfhds_AnlyFtrColType(decoder, number);
        header->video.picture_type = sfhds_AnlyFtrPicType(decoder, number);
        header->video.fixed_flag = sfhds_AnlyFtrFixFlag(decoder, number);
        header->video.sequence_header_fixed_flag = sfhds_AnlyFtrSeqHdrFix(decoder, number);
        header->video.expand = sfhds_AnlyFtrExpand(decoder, number);
        header->video.gop_n = sfhds_AnlyFtrGopN(decoder, number);
        header->video.gop_m = sfhds_AnlyFtrGopM(decoder, number);
    }
}

static inline void sfhds_ParseAudio(SFHHandle *decoder, SfdHeaderState *header) {
    s32 number = header->audio_stream;

    if (number != 0) {
        header->audio.codec = sfhds_AnlyAudioCodec(decoder, number);
        header->audio.layer = sfhds_AnlyAudioLayer(decoder, number);
        header->audio.channel_count = sfhds_AnlyAudioChNum(decoder, number);
        header->audio.sample_rate = sfhds_AnlyAudioSmplRate(decoder, number);
    }
}

static inline void sfhds_ParseSystem(SFHHandle *decoder, SfdHeaderState *header) {
    header->header_size = sfhds_AnlyHdrSize(decoder);
    header->pack_type = sfhds_AnlyPackType(decoder);
    header->packet_size_length = sfhds_AnlyPketSizeLen(decoder);
    if (header->packet_size_length == -1) header->packet_size_length = 2;
    header->pack_size = sfhds_AnlyPackSize(decoder);
    header->element_count = sfhds_AnlyElemNum(decoder);
    header->audio_element_count = sfhds_AnlyAudioElemNum(decoder);
    header->video_element_count = sfhds_AnlyVideoElemNum(decoder);
    header->private_element_count = sfhds_AnlyPrivateElemNum(decoder);
    header->maximum_audio_length = sfhds_AnlyMaxAudioLen(decoder);
    header->maximum_video_length = sfhds_AnlyMaxVideoLen(decoder);
    header->maximum_frame_count = sfhds_AnlyMaxFrmNum(decoder);
}

void sfhds_ParseHeader(SFHHandle *decoder, SfdHeaderState *header) {
    s32 number;
    s32 is_sfd_header;
    s32 byte_rate;
    s32 version_major;
    s32 version_minor;
    s32 private_stream_1_exists;
    s32 private_stream_2_exists;
    s32 audio_stream_exists;
    s32 video_stream_exists;

    if (SFH_IsSfdHeader(decoder, &is_sfd_header) == 0) {
        is_sfd_header = 0;
    }
    if (is_sfd_header == 0) return;
    if (SFH_AnlyMuxVerNum(decoder, &version_major, &version_minor) == 0) {
        version_major = 0; version_minor = 0;
    }
    header->mux_version_major = version_major;
    header->mux_version_minor = version_minor;
    number = header->mux_version_minor + header->mux_version_major * 0x64;
    if (SFH_AnlyByteRate(decoder, &byte_rate) == 0) byte_rate = 0;
    if (number < 0x6e) byte_rate = -byte_rate;
    header->byte_rate = byte_rate;
    sfhds_ParseSystem(decoder, header);
    header->private_stream_1 = sfhds_SearchStmId(decoder, 0xbd, 0xbd, &private_stream_1_exists);
    header->private_stream_2 = sfhds_SearchStmId(decoder, 0xbf, 0xbf, &private_stream_2_exists);
    header->audio_stream = sfhds_SearchStmId(decoder, 0xc0, 0xdf, &audio_stream_exists);
    header->video_stream = sfhds_SearchStmId(decoder, 0xe0, 0xef, &video_stream_exists);
    sfhds_ParseAudio(decoder, header);
    sfhds_ParseVideo(decoder, header);
    header->processed = 1;
}

s32 SFHDS_GetMuxVerNum(SfdHandle *handle) {
    SfdHeaderState *header = &handle->header_state;

    if (header->processed != 0) {
        return header->mux_version_major * 100 + header->mux_version_minor;
    }
    return 0;
}

s32 SFHDS_GetColType(SfdHandle *handle) {
    SfdHeaderState *header = &handle->header_state;
    SfdHeaderVideoInfo *video = &header->video;

    if (header->processed == 0) {
        return -1;
    }
    if (video->has_effective_features != 0) {
        return video->color_type;
    }
    return -1;
}
