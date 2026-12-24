#ifndef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#define GAME_MAIN_REL_ADXT_STOP_TYPES_H

// The ADXT handle layout recovered from ADXT_Stop's accesses (signature types), shared by game.c and
// live_camera.c, which carried identical copies. Hand-owned (librarian).

#include "types.h"

typedef struct AdxtStopSjdHandle AdxtStopSjdHandle;
typedef struct AdxtStopStream AdxtStopStream;
typedef struct AdxtStopRna AdxtStopRna;

typedef struct AdxtStopSjChunk {
    unsigned char *data;
    int len;
} AdxtStopSjChunk;

typedef void (*AdxtStopSjErrorFunc)(void *object, int error);
typedef struct AdxtStopSjInterface AdxtStopSjInterface;
typedef struct AdxtStopSj AdxtStopSj;

struct AdxtStopSjInterface {
    void *reserved[3];
    void (*destroy)(AdxtStopSj *sj);
    const void *(*get_uuid)(AdxtStopSj *sj);
    void (*reset)(AdxtStopSj *sj);
    void (*get_chunk)(AdxtStopSj *sj, int channel, int max_size, AdxtStopSjChunk *chunk);
    void (*unget_chunk)(AdxtStopSj *sj, int channel, AdxtStopSjChunk *chunk);
    void (*put_chunk)(AdxtStopSj *sj, int channel, AdxtStopSjChunk *chunk);
    int (*get_num_data)(AdxtStopSj *sj, int channel);
    int (*is_get_chunk)(AdxtStopSj *sj, int channel, int size, int *available);
    void (*entry_error_func)(AdxtStopSj *sj, AdxtStopSjErrorFunc callback, void *object);
};

struct AdxtStopSj {
    const AdxtStopSjInterface *interface;
};

typedef struct AdxtStopAmp AdxtStopAmp;
typedef struct AdxtStopLsc AdxtStopLsc;

typedef struct AdxtStopHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    AdxtStopSjdHandle *decoder;
    AdxtStopStream *stream;
    AdxtStopRna *rna;
    AdxtStopSj *stream_sj;
    AdxtStopSj *input_sj;
    AdxtStopSj *output_sj[2];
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
    s32 link_data_length;
    s32 cleared_54;
    s32 cleared_58;
    s32 cleared_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 cleared_64;
    s16 cleared_68;
    s16 cleared_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    AdxtStopAmp *amplifier;
    AdxtStopSj *amplifier_input[2];
    AdxtStopSj *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    AdxtStopLsc *linked_stream_controller;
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
    s32 pending_file_offset;
    s32 pending_file_sectors;
} AdxtStopHandle;

#endif  // GAME_MAIN_REL_ADXT_STOP_TYPES_H
