/* ADXT_StartFname. In retail it calls ADXT_Stop, which every adx_tlk.c caller inlines under the library's -inline
 * auto: so it was compiled in a translation unit of its own, after adx_tlk.c (its message is the last string of the
 * adx_tlk .rodata range, and it owns no data). */
#include "types.h"
#include "msl/string.h"
#include "sofdec/sj.h"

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
    const char *pending_filename;
    void *pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} ADXTHandle;

extern void ADXERR_CallErrFunc1(const char *message);
void ADXT_Stop(ADXTHandle *handle);

void ADXT_StartFname(ADXTHandle *arg0, char *arg1) {
    if (arg0 == 0 || arg1 == 0) {
        ADXERR_CallErrFunc1("E02080807 ADXT_StartFname: parameter error");
    } else {
        ADXT_Stop(arg0);
        strcpy((char *)arg0->work_end, (const char *)arg1);
        arg0->pending_filename = (const char *)arg0->work_end;
        arg0->pending_directory = 0;
        arg0->pending_file_offset = 0;
        arg0->pending_file_sectors = 0xFFFFF;
        arg0->status = 1;
        arg0->pending_stream_start = 1;
        arg0->stream_type = 0;
        arg0->link_enabled = 0;
    }
}
