#ifndef SOFDEC_SFH_H
#define SOFDEC_SFH_H

#include "types.h"

/* Sofdec SFH header analyzer (sfh_main.c). */
typedef struct SFHHandle {
    s32 state;
    const u8 *header;
    s32 header_size;
    s32 version;
} SFHHandle;

s32 SFH_AnlyFtrGopM(SFHHandle *handle, u8 stream_id, s32 *gop_m);
s32 SFH_AnlyFtrGopN(SFHHandle *handle, u8 stream_id, s32 *gop_n);
s32 SFH_AnlyFtrExpand(SFHHandle *handle, u8 stream_id, s32 *expand);
s32 SFH_AnlyFtrSeqHdrFix(SFHHandle *handle, u8 stream_id, s32 *sequence_header_fixed_flag);
s32 SFH_AnlyFtrFixFlag(SFHHandle *handle, u8 stream_id, s32 *fixed_flag);
s32 SFH_AnlyFtrPicType(SFHHandle *handle, u8 stream_id, s32 *picture_type);
s32 SFH_AnlyFtrColType(SFHHandle *handle, u8 stream_id, s32 *color_type);
s32 SFH_AnlyVideoPicRate(SFHHandle *handle, u8 stream_id, s32 *picture_rate);
s32 SFH_AnlyVideoSize(SFHHandle *handle, u8 stream_id, s32 *width, s32 *height);
s32 SFH_AnlyVideoBitRate(SFHHandle *handle, u8 stream_id, s32 *bit_rate);
s32 SFH_AnlyVideoCodec(SFHHandle *handle, u8 stream_id, s32 *video_codec);
s32 SFH_AnlyAudioSmplRate(SFHHandle *handle, u8 stream_id, s32 *sample_rate);
s32 SFH_AnlyAudioChNum(SFHHandle *handle, u8 stream_id, s32 *channel_count);
s32 SFH_AnlyAudioLayer(SFHHandle *handle, u8 stream_id, s32 *layer);
s32 SFH_AnlyAudioCodec(SFHHandle *handle, u8 stream_id, s32 *audio_codec);
s32 SFH_AnlyMaxFrmNum(SFHHandle *handle, s32 *maximum_frame_count);
s32 SFH_AnlyMaxVideoLen(SFHHandle *handle, s32 *maximum_video_length);
s32 SFH_AnlyMaxAudioLen(SFHHandle *handle, s32 *maximum_audio_length);
s32 SFH_AnlyByteRate(SFHHandle *handle, s32 *byte_rate);
s32 SFH_AnlyPrivateElemNum(SFHHandle *handle, s32 *private_element_count);
s32 SFH_AnlyVideoElemNum(SFHHandle *handle, s32 *video_element_count);
s32 SFH_AnlyAudioElemNum(SFHHandle *handle, s32 *audio_element_count);
s32 SFH_AnlyElemNum(SFHHandle *handle, s32 *element_count);
s32 SFH_AnlyPackSize(SFHHandle *handle, s32 *pack_size);
s32 SFH_AnlyPketSizeLen(SFHHandle *handle, s32 *packet_size_length);
s32 SFH_AnlyPackType(SFHHandle *handle, s32 *pack_type);
s32 SFH_AnlyHdrSize(SFHHandle *handle, s32 *header_size);
s32 SFH_AnlyMuxVerNum(SFHHandle *handle, s32 *major, s32 *minor);
s32 SFH_IsEffFtrInf(SFHHandle *handle, u8 stream_id, s32 *effective_features);
s32 SFH_IsExistStmId(SFHHandle *handle, u8 stream_id, s32 *exists);
s32 SFH_IsSfdHeader(SFHHandle *handle, s32 *is_sfd_header);
void SFH_Destroy(SFHHandle *handle);
SFHHandle *SFH_Create(const void *header, u32 header_size);
void SFH_Finish(void);
void SFH_Init(s32 capacity, SFHHandle *objects);

#endif
