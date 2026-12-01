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

s32 fn_12_30BF8(SFHHandle *handle, u8 stream_id, s32 *gop_m);
s32 fn_12_30D8C(SFHHandle *handle, u8 stream_id, s32 *gop_n);
s32 fn_12_30F20(SFHHandle *handle, u8 stream_id, s32 *expand);
s32 fn_12_310A0(SFHHandle *handle, u8 stream_id, s32 *sequence_header_fixed_flag);
s32 fn_12_31224(SFHHandle *handle, u8 stream_id, s32 *fixed_flag);
s32 fn_12_313A8(SFHHandle *handle, u8 stream_id, s32 *picture_type);
s32 fn_12_31528(SFHHandle *handle, u8 stream_id, s32 *color_type);
s32 fn_12_316A8(SFHHandle *handle, u8 stream_id, s32 *picture_rate);
s32 fn_12_31860(SFHHandle *handle, u8 stream_id, s32 *width, s32 *height);
s32 fn_12_319EC(SFHHandle *handle, u8 stream_id, s32 *bit_rate);
s32 fn_12_31B5C(SFHHandle *handle, u8 stream_id, s32 *video_codec);
s32 fn_12_31CA4(SFHHandle *handle, u8 stream_id, s32 *sample_rate);
s32 fn_12_31DFC(SFHHandle *handle, u8 stream_id, s32 *channel_count);
s32 fn_12_31F44(SFHHandle *handle, u8 stream_id, s32 *layer);
s32 fn_12_320A0(SFHHandle *handle, u8 stream_id, s32 *audio_codec);
s32 fn_12_321E8(SFHHandle *handle, s32 *maximum_frame_count);
s32 fn_12_32280(SFHHandle *handle, s32 *maximum_video_length);
s32 fn_12_32318(SFHHandle *handle, s32 *maximum_audio_length);
s32 fn_12_323B0(SFHHandle *handle, s32 *byte_rate);
s32 fn_12_3245C(SFHHandle *handle, s32 *private_element_count);
s32 fn_12_324E4(SFHHandle *handle, s32 *video_element_count);
s32 fn_12_3256C(SFHHandle *handle, s32 *audio_element_count);
s32 fn_12_325F4(SFHHandle *handle, s32 *element_count);
s32 fn_12_3267C(SFHHandle *handle, s32 *pack_size);
s32 fn_12_32714(SFHHandle *handle, s32 *packet_size_length);
s32 fn_12_327AC(SFHHandle *handle, s32 *pack_type);
s32 fn_12_32834(SFHHandle *handle, s32 *header_size);
s32 fn_12_328CC(SFHHandle *handle, s32 *major, s32 *minor);
s32 fn_12_32A70(SFHHandle *handle, u8 stream_id, s32 *effective_features);
s32 fn_12_32DBC(SFHHandle *handle, u8 stream_id, s32 *exists);
s32 fn_12_32EAC(SFHHandle *handle, s32 *is_sfd_header);
void fn_12_330E0(SFHHandle *handle);
SFHHandle *fn_12_3310C(const void *header, s32 header_size);
void fn_12_33178(void);
void fn_12_331A8(s32 capacity, SFHHandle *objects);

#endif
