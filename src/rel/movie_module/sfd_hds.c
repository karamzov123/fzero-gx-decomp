#include "types.h"
#include "sofdec/sfd_header.h"
#include "sofdec/sfh.h"

typedef struct SfdSeekWork {
    u8 pad_00[0x0C];
    SfdHeaderState header_state;
} SfdSeekWork;

typedef struct SfdHandle {
    u8 pad_0000[0x78];
    SfdHeaderState header_state;
    u8 pad_090C[0x24];
    s32 audio_element_count;
    s32 video_element_count;
    s32 private_element_count;
    u8 pad_093C[0x2908 - 0x93C];
    SfdSeekWork *seek_work;
} SfdHandle;

s32 SFMPS_GetConcatCnt(SfdHandle *handle);
void *MEM_Copy(void *destination, const void *source, u32 size);

u8 sfd_hds_handle_work[0x208];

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

s32 SFHDS_GetMuxVerNum(SfdHandle *handle) {
    SfdHeaderState *header = &handle->header_state;

    if (header->processed != 0) {
        return header->mux_version_major * 100 + header->mux_version_minor;
    }
    return 0;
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
void sfhds_ParseHeader(SFHHandle *decoder, SfdHeaderState *header) {
    s32 number;
    s32 value;
    s32 is_sfd_header;
    s32 byte_rate;
    s32 version_major;
    s32 version_minor;
    s32 private_stream_1_exists;
    s32 private_stream_2_exists;
    s32 audio_stream_exists;
    s32 video_stream_exists;
    s32 effective_features;
    s32 header_size;
    s32 pack_type;
    s32 packet_size_length;
    s32 pack_size;
    s32 element_count;
    s32 audio_element_count;
    s32 video_element_count;
    s32 private_element_count;
    s32 maximum_audio_length;
    s32 maximum_video_length;
    s32 maximum_frame_count;
    s32 audio_codec;
    s32 audio_layer;
    s32 audio_channel_count;
    s32 audio_sample_rate;
    s32 video_codec;
    s32 video_bit_rate;
    s32 video_picture_rate;
    s32 color_type;
    s32 picture_type;
    s32 fixed_flag;
    s32 sequence_header_fixed_flag;
    s32 expand;
    s32 gop_n;
    s32 gop_m;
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
    if (SFH_AnlyHdrSize(decoder, &header_size) == 0) {
        value = -1;
    } else {
        value = header_size;
    }
    header->header_size = value;
    if (SFH_AnlyPackType(decoder, &pack_type) == 0) {
        value = -1;
    } else {
        value = pack_type;
    }
    header->pack_type = value;
    if (SFH_AnlyPketSizeLen(decoder, &packet_size_length) == 0) {
        value = -1;
    } else {
        value = packet_size_length;
    }
    header->packet_size_length = value;
    if (header->packet_size_length == -1) header->packet_size_length = 2;
    if (SFH_AnlyPackSize(decoder, &pack_size) == 0) {
        value = -1;
    } else {
        value = pack_size;
    }
    header->pack_size = value;
    if (SFH_AnlyElemNum(decoder, &element_count) == 0) {
        value = -1;
    } else {
        value = element_count;
    }
    header->element_count = value;
    if (SFH_AnlyAudioElemNum(decoder, &audio_element_count) == 0) {
        value = -1;
    } else {
        value = audio_element_count;
    }
    header->audio_element_count = value;
    if (SFH_AnlyVideoElemNum(decoder, &video_element_count) == 0) {
        value = -1;
    } else {
        value = video_element_count;
    }
    header->video_element_count = value;
    if (SFH_AnlyPrivateElemNum(decoder, &private_element_count) == 0) {
        value = -1;
    } else {
        value = private_element_count;
    }
    header->private_element_count = value;
    if (SFH_AnlyMaxAudioLen(decoder, &maximum_audio_length) == 0) {
        value = -1;
    } else {
        value = maximum_audio_length;
    }
    header->maximum_audio_length = value;
    if (SFH_AnlyMaxVideoLen(decoder, &maximum_video_length) == 0) {
        value = -1;
    } else {
        value = maximum_video_length;
    }
    header->maximum_video_length = value;
    if (SFH_AnlyMaxFrmNum(decoder, &maximum_frame_count) == 0) {
        value = -1;
    } else {
        value = maximum_frame_count;
    }
    header->maximum_frame_count = value;
    if (SFH_IsExistStmId(decoder, 0xbd, &private_stream_1_exists) != 0 && private_stream_1_exists != 0) value = 0xbd; else value = 0;
    header->private_stream_1 = value;
    if (SFH_IsExistStmId(decoder, 0xbf, &private_stream_2_exists) != 0 && private_stream_2_exists != 0) value = 0xbf; else value = 0;
    header->private_stream_2 = value;
    header->audio_stream = sfhds_SearchStmId(decoder, 0xc0, 0xdf, &audio_stream_exists);
    header->video_stream = sfhds_SearchStmId(decoder, 0xe0, 0xef, &video_stream_exists);
    number = header->audio_stream;
    if (number != 0) {
        if (SFH_AnlyAudioCodec(decoder, number, &audio_codec) == 0) {
        value = -1;
    } else {
        value = audio_codec;
    }
        header->audio.codec = value;
        if (SFH_AnlyAudioLayer(decoder, number, &audio_layer) == 0) {
        value = -1;
    } else {
        value = audio_layer;
    }
        header->audio.layer = value;
        if (SFH_AnlyAudioChNum(decoder, number, &audio_channel_count) == 0) {
        value = -1;
    } else {
        value = audio_channel_count;
    }
        header->audio.channel_count = value;
        if (SFH_AnlyAudioSmplRate(decoder, number, &audio_sample_rate) == 0) {
        value = -1;
    } else {
        value = audio_sample_rate;
    }
        header->audio.sample_rate = value;
    }
    number = header->video_stream;
    if (SFH_AnlyVideoCodec(decoder, number, &video_codec) == 0) {
        value = -1;
    } else {
        value = video_codec;
    }
    header->video.codec = value;
    if (SFH_AnlyVideoBitRate(decoder, number, &video_bit_rate) == 0) {
        value = -1;
    } else {
        value = video_bit_rate;
    }
    header->video.bit_rate = value;
    if (SFH_AnlyVideoSize(decoder, number, &header->video.width, &header->video.height) == 0) {
        header->video.width = -1; header->video.height = -1;
    }
    if (SFH_AnlyVideoPicRate(decoder, number, &video_picture_rate) == 0) {
        value = -1;
    } else {
        value = video_picture_rate;
    }
    header->video.picture_rate = value;
    if (SFH_IsEffFtrInf(decoder, number, &effective_features) == 0) effective_features = 0;
    header->video.has_effective_features = (effective_features != 0);
    if (effective_features != 0) {
        if (SFH_AnlyFtrColType(decoder, number, &color_type) == 0) {
        value = -1;
    } else {
        value = color_type;
    }
        header->video.color_type = value;
        if (SFH_AnlyFtrPicType(decoder, number, &picture_type) == 0) {
        value = -1;
    } else {
        value = picture_type;
    }
        header->video.picture_type = value;
        if (SFH_AnlyFtrFixFlag(decoder, number, &fixed_flag) == 0) {
        value = -1;
    } else {
        value = fixed_flag;
    }
        header->video.fixed_flag = value;
        if (SFH_AnlyFtrSeqHdrFix(decoder, number, &sequence_header_fixed_flag) == 0) {
        value = -1;
    } else {
        value = sequence_header_fixed_flag;
    }
        header->video.sequence_header_fixed_flag = value;
        if (SFH_AnlyFtrExpand(decoder, number, &expand) == 0) {
        value = -1;
    } else {
        value = expand;
    }
        header->video.expand = value;
        if (SFH_AnlyFtrGopN(decoder, number, &gop_n) == 0) {
        value = -1;
    } else {
        value = gop_n;
    }
        header->video.gop_n = value;
        if (SFH_AnlyFtrGopM(decoder, number, &gop_m) == 0) {
        value = -1;
    } else {
        value = gop_m;
    }
        header->video.gop_m = value;
    }
    header->processed = 1;
}

void sfhds_ParseRawHeader(SfdHeaderState *header) {
    SFHHandle *decoder = SFH_Create(header->raw_header, header->raw_header_size);

    if (decoder != 0) {
        sfhds_ParseHeader(decoder, header);
        SFH_Destroy(decoder);
    }
}

static inline SfdHeaderState *sfhds_GetSeekHeader(SfdHandle *handle) {
    if (handle->seek_work == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(handle) > 0) {
        return 0;
    }
    return &handle->seek_work->header_state;
}

static inline void sfhds_PublishElementCounts(SfdHandle *handle) {
    handle->audio_element_count = handle->header_state.audio_element_count;
    handle->video_element_count = handle->header_state.video_element_count;
    handle->private_element_count = handle->header_state.private_element_count;
}

void SFHDS_ReprocessHdr(SfdHandle *handle) {
    SfdHeaderState *seek_header = sfhds_GetSeekHeader(handle);

    if (seek_header != 0) {
        handle->header_state = *seek_header;
        sfhds_ParseRawHeader(&handle->header_state);
        sfhds_PublishElementCounts(handle);
    }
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

s32 SFHDS_IsSfdHeader(const u8 *data, s32 size) {
    return sfhds_IsSfdHeader(data, size);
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

void SFHDS_FinishFhd(SfdHeaderState *header) {
    header->processed = 0;
    header->byte_rate = 0;
    header->raw_header_size = 0;
}

void SFHDS_InitFhd(SfdHeaderState *header) {
    header->processed = 0;
    header->mux_version_major = 0;
    header->mux_version_minor = 0;
    header->byte_rate = 0;
    header->raw_header_size = 0;
}

void SFHDS_Finish(void) {
    SFH_Finish();
}

void SFHDS_Init(void) {
    SFH_Init(0x20, (SFHHandle *)sfd_hds_handle_work);
}
