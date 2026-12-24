#ifndef SOFDEC_ADXT_H
#define SOFDEC_ADXT_H

#include "types.h"
#include "sofdec/sj.h"
#include "layout_check.h"

/* CRI ADX talker (ADXT) handle, shared by the ADXT_* / adxt_* units of the DOL. */
typedef struct AdxSjdHandle AdxSjdHandle;
typedef struct ADXStream ADXStream;
typedef struct AXRNAHandle AXRNAHandle;
typedef struct LSCObject LSCObject;
typedef struct ADX_AMP ADX_AMP;

#ifndef FZGX_TYPEDEF_ADXTHandle
#define FZGX_TYPEDEF_ADXTHandle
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
    s16 cleared_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 loop_end_padding;
    s32 cleared_54;
    s32 cleared_58;
    s32 cleared_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 cleared_64;
    s16 cleared_68;
    s16 cleared_6A;
    s8 stream_loop_enabled;
    s8 auto_recover;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 play_start_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amp;
    SJ *amp_input[2];
    SJ *amp_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 trap_num_samples;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *filename_buffer;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_offset_sectors;
    s32 pending_file_sectors;
} ADXTHandle;

CHECK_OFFSET(ADXTHandle, decoder, 0x4);
CHECK_OFFSET(ADXTHandle, output_volume, 0x40);
CHECK_OFFSET(ADXTHandle, error_code, 0x60);
CHECK_OFFSET(ADXTHandle, stream_loop_enabled, 0x6C);
CHECK_OFFSET(ADXTHandle, amp, 0x74);
CHECK_OFFSET(ADXTHandle, linked_stream_controller, 0x94);
CHECK_OFFSET(ADXTHandle, playback_time, 0x9C);
CHECK_OFFSET(ADXTHandle, pending_file_sectors, 0xBC);
CHECK_SIZE(ADXTHandle, 0xC0);
#endif

#endif
