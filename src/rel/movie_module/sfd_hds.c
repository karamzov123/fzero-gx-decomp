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

s32 fn_12_24E94(SfdHandle *handle);
void *fn_12_57F0(void *destination, const void *source, u32 size);

u8 lbl_12_bss_7A50[0x208];

/* fzgx:begin fn_12_23F00 */
s32 fn_12_23F00(SfdHandle *handle) {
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
/* fzgx:end fn_12_23F00 */

/* fzgx:begin fn_12_23F34 */
s32 fn_12_23F34(SfdHandle *handle) {
    SfdHeaderState *header = &handle->header_state;

    if (header->processed != 0) {
        return header->mux_version_major * 100 + header->mux_version_minor;
    }
    return 0;
}
/* fzgx:end fn_12_23F34 */

/* fzgx:begin fn_12_23F5C */
static inline s32 sfhds_SearchStmId(SFHHandle *decoder, s32 first, s32 last, s32 *value) {
    s32 index;
    for (index = first; index <= last; index++) {
        if (fn_12_32DBC(decoder, index, value) != 0 && *value != 0) {
            return index;
        }
    }
    return 0;
}
void fn_12_23F5C(SFHHandle *decoder, SfdHeaderState *header) {
    s32 index;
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
    if (fn_12_32EAC(decoder, &is_sfd_header) == 0) {
        is_sfd_header = 0;
    }
    if (is_sfd_header == 0) return;
    if (fn_12_328CC(decoder, &version_major, &version_minor) == 0) {
        version_major = 0; version_minor = 0;
    }
    header->mux_version_major = version_major;
    header->mux_version_minor = version_minor;
    index = header->mux_version_minor + header->mux_version_major * 0x64;
    if (fn_12_323B0(decoder, &byte_rate) == 0) byte_rate = 0;
    if (index < 0x6e) byte_rate = -byte_rate;
    header->byte_rate = byte_rate;
    if (fn_12_32834(decoder, &header_size) == 0) {
        value = -1;
    } else {
        value = header_size;
    }
    header->header_size = value;
    if (fn_12_327AC(decoder, &pack_type) == 0) {
        value = -1;
    } else {
        value = pack_type;
    }
    header->pack_type = value;
    if (fn_12_32714(decoder, &packet_size_length) == 0) {
        value = -1;
    } else {
        value = packet_size_length;
    }
    header->packet_size_length = value;
    if (header->packet_size_length == -1) header->packet_size_length = 2;
    if (fn_12_3267C(decoder, &pack_size) == 0) {
        value = -1;
    } else {
        value = pack_size;
    }
    header->pack_size = value;
    if (fn_12_325F4(decoder, &element_count) == 0) {
        value = -1;
    } else {
        value = element_count;
    }
    header->element_count = value;
    if (fn_12_3256C(decoder, &audio_element_count) == 0) {
        value = -1;
    } else {
        value = audio_element_count;
    }
    header->audio_element_count = value;
    if (fn_12_324E4(decoder, &video_element_count) == 0) {
        value = -1;
    } else {
        value = video_element_count;
    }
    header->video_element_count = value;
    if (fn_12_3245C(decoder, &private_element_count) == 0) {
        value = -1;
    } else {
        value = private_element_count;
    }
    header->private_element_count = value;
    if (fn_12_32318(decoder, &maximum_audio_length) == 0) {
        value = -1;
    } else {
        value = maximum_audio_length;
    }
    header->maximum_audio_length = value;
    if (fn_12_32280(decoder, &maximum_video_length) == 0) {
        value = -1;
    } else {
        value = maximum_video_length;
    }
    header->maximum_video_length = value;
    if (fn_12_321E8(decoder, &maximum_frame_count) == 0) {
        value = -1;
    } else {
        value = maximum_frame_count;
    }
    header->maximum_frame_count = value;
    if (fn_12_32DBC(decoder, 0xbd, &private_stream_1_exists) != 0 && private_stream_1_exists != 0) value = 0xbd; else value = 0;
    header->private_stream_1 = value;
    if (fn_12_32DBC(decoder, 0xbf, &private_stream_2_exists) != 0 && private_stream_2_exists != 0) value = 0xbf; else value = 0;
    header->private_stream_2 = value;
    header->audio_stream = sfhds_SearchStmId(decoder, 0xc0, 0xdf, &audio_stream_exists);
    header->video_stream = sfhds_SearchStmId(decoder, 0xe0, 0xef, &video_stream_exists);
    index = header->audio_stream;
    if (index != 0) {
        if (fn_12_320A0(decoder, index, &audio_codec) == 0) {
        value = -1;
    } else {
        value = audio_codec;
    }
        header->audio.codec = value;
        if (fn_12_31F44(decoder, index, &audio_layer) == 0) {
        value = -1;
    } else {
        value = audio_layer;
    }
        header->audio.layer = value;
        if (fn_12_31DFC(decoder, index, &audio_channel_count) == 0) {
        value = -1;
    } else {
        value = audio_channel_count;
    }
        header->audio.channel_count = value;
        if (fn_12_31CA4(decoder, index, &audio_sample_rate) == 0) {
        value = -1;
    } else {
        value = audio_sample_rate;
    }
        header->audio.sample_rate = value;
    }
    index = header->video_stream;
    if (fn_12_31B5C(decoder, index, &video_codec) == 0) {
        value = -1;
    } else {
        value = video_codec;
    }
    header->video.codec = value;
    if (fn_12_319EC(decoder, index, &video_bit_rate) == 0) {
        value = -1;
    } else {
        value = video_bit_rate;
    }
    header->video.bit_rate = value;
    if (fn_12_31860(decoder, index, &header->video.width, &header->video.height) == 0) {
        header->video.width = -1; header->video.height = -1;
    }
    if (fn_12_316A8(decoder, index, &video_picture_rate) == 0) {
        value = -1;
    } else {
        value = video_picture_rate;
    }
    header->video.picture_rate = value;
    if (fn_12_32A70(decoder, index, &effective_features) == 0) effective_features = 0;
    header->video.has_effective_features = (effective_features != 0);
    if (effective_features != 0) {
        if (fn_12_31528(decoder, index, &color_type) == 0) {
        value = -1;
    } else {
        value = color_type;
    }
        header->video.color_type = value;
        if (fn_12_313A8(decoder, index, &picture_type) == 0) {
        value = -1;
    } else {
        value = picture_type;
    }
        header->video.picture_type = value;
        if (fn_12_31224(decoder, index, &fixed_flag) == 0) {
        value = -1;
    } else {
        value = fixed_flag;
    }
        header->video.fixed_flag = value;
        if (fn_12_310A0(decoder, index, &sequence_header_fixed_flag) == 0) {
        value = -1;
    } else {
        value = sequence_header_fixed_flag;
    }
        header->video.sequence_header_fixed_flag = value;
        if (fn_12_30F20(decoder, index, &expand) == 0) {
        value = -1;
    } else {
        value = expand;
    }
        header->video.expand = value;
        if (fn_12_30D8C(decoder, index, &gop_n) == 0) {
        value = -1;
    } else {
        value = gop_n;
    }
        header->video.gop_n = value;
        if (fn_12_30BF8(decoder, index, &gop_m) == 0) {
        value = -1;
    } else {
        value = gop_m;
    }
        header->video.gop_m = value;
    }
    header->processed = 1;
}
/* fzgx:end fn_12_23F5C */

/* fzgx:begin fn_12_24570 */
void fn_12_24570(SfdHeaderState *header) {
    SFHHandle *decoder = fn_12_3310C(header->raw_header, header->raw_header_size);

    if (decoder != 0) {
        fn_12_23F5C(decoder, header);
        fn_12_330E0(decoder);
    }
}
/* fzgx:end fn_12_24570 */

/* fzgx:begin fn_12_245C4 */
static inline SfdHeaderState *sfhds_GetSeekHeader(SfdHandle *handle) {
    if (handle->seek_work == 0) {
        return 0;
    }
    if (fn_12_24E94(handle) > 0) {
        return 0;
    }
    return &handle->seek_work->header_state;
}

static inline void sfhds_PublishElementCounts(SfdHandle *handle) {
    handle->audio_element_count = handle->header_state.audio_element_count;
    handle->video_element_count = handle->header_state.video_element_count;
    handle->private_element_count = handle->header_state.private_element_count;
}

void fn_12_245C4(SfdHandle *handle) {
    SfdHeaderState *seek_header = sfhds_GetSeekHeader(handle);

    if (seek_header != 0) {
        handle->header_state = *seek_header;
        fn_12_24570(&handle->header_state);
        sfhds_PublishElementCounts(handle);
    }
}
/* fzgx:end fn_12_245C4 */

/* fzgx:begin fn_12_24670 */
s32 fn_12_24670(SfdHandle *handle, const u8 *data, s32 size) {
    SfdHeaderState *seek_header;
    s32 copy_size;

    if (handle->header_state.processed != 0) {
        return 0;
    }
    copy_size = sizeof(handle->header_state.raw_header);
    if (size < copy_size) {
        copy_size = size;
    }
    fn_12_57F0(handle->header_state.raw_header, data, copy_size);
    handle->header_state.raw_header_size = copy_size;
    fn_12_24570(&handle->header_state);
    sfhds_PublishElementCounts(handle);
    seek_header = sfhds_GetSeekHeader(handle);
    if (seek_header != 0) {
        *seek_header = handle->header_state;
    }
    return 1;
}
/* fzgx:end fn_12_24670 */

/* fzgx:begin fn_12_24760 */
static inline s32 sfhds_IsSfdHeader(const u8 *data, s32 size) {
    SFHHandle *decoder;
    s32 is_sfd_header;

    decoder = fn_12_3310C(data, size);
    if (decoder == 0) {
        return 0;
    }
    if (fn_12_32EAC(decoder, &is_sfd_header) == 0) {
        is_sfd_header = 0;
    }
    fn_12_330E0(decoder);
    return is_sfd_header;
}

s32 fn_12_24760(const u8 *data, s32 size) {
    return sfhds_IsSfdHeader(data, size);
}
/* fzgx:end fn_12_24760 */

/* fzgx:begin fn_12_247BC */
static inline s32 sfhds_ReadBytes(const u8 *data, s32 count) {
    s32 value = *data++;
    s32 i;

    for (i = 1; i < count; i++) {
        value <<= 8;
        value |= *data++;
    }
    return value;
}

s32 fn_12_247BC(SfdHandle *handle, s32 type, const u8 *data, s32 size, s32 *header_flag) {
    s32 code;

    *header_flag = 0;
    if (type != 2) {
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
    *header_flag = fn_12_24670(handle, data - 12, size + 12);
    return 1;
}
/* fzgx:end fn_12_247BC */

/* fzgx:begin fn_12_248D4 */
void fn_12_248D4(SfdHeaderState *header) {
    header->processed = 0;
    header->byte_rate = 0;
    header->raw_header_size = 0;
}
/* fzgx:end fn_12_248D4 */

/* fzgx:begin fn_12_248E8 */
void fn_12_248E8(SfdHeaderState *header) {
    header->processed = 0;
    header->mux_version_major = 0;
    header->mux_version_minor = 0;
    header->byte_rate = 0;
    header->raw_header_size = 0;
}
/* fzgx:end fn_12_248E8 */

/* fzgx:begin fn_12_24904 */
void fn_12_24904(void) {
    fn_12_33178();
}
/* fzgx:end fn_12_24904 */

/* fzgx:begin fn_12_24924 */
void fn_12_24924(void) {
    fn_12_331A8(0x20, (SFHHandle *)lbl_12_bss_7A50);
}
/* fzgx:end fn_12_24924 */
