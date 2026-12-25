#ifndef SOFDEC_SFD_HANDLE_H
#define SOFDEC_SFD_HANDLE_H

#include "sofdec/adxt.h"
#include "types.h"
#include "sofdec/sfd_header.h"
#include "sofdec/sfd_header_inf.h"
#include "sofdec/sfd_mpv.h"
#include "sofdec/sfd_tim.h"
#include "sofdec/sftst.h"
#include "sofdec/sj.h"

/* CRI SFD (Sofdec core), GX version 1.852. Names come from the CC0 MK Deception reconstruction of a
 * later version; the layout (0x29D8 bytes) is GX's. Fields that no recovered code names keep their
 * offset. */

typedef struct SfdHandle SfdHandle;

typedef void (*SfdErrorFn)(void *object, int error);
typedef void (*SfdBufferHandleFn)(SfdHandle *handle, int buffer);
typedef void (*SfdBufferObjectFn)(void *object, int buffer);

typedef struct SfdErrorInfo {
    SfdErrorFn callback;
    void *callback_object;
    int first_error;
    int error_count;
    int recovered_count;
} SfdErrorInfo;

typedef int (*SfdTransportFn)(SfdHandle *handle);
typedef int (*SfdTransportPauseFn)(SfdHandle *handle, int state);
typedef int (*SfdTransportBufferFn)(SfdHandle *handle, void *transfer);
typedef int (*SfdTransportTransferFn)(SfdHandle *handle, intptr_t parameter, int value);

typedef struct SfdTransportInterface {
    SfdTransportFn init;
    SfdTransportFn finish;
    SfdTransportFn exec_server;
    SfdTransportFn create;
    SfdTransportFn destroy;
    SfdTransportFn standby;
    SfdTransportFn start;
    SfdTransportFn stop;
    SfdTransportPauseFn pause;
    SfdTransportBufferFn get_write;
    SfdTransportTransferFn add_write;
    SfdTransportBufferFn get_read;
    SfdTransportTransferFn add_read;
    SfdTransportTransferFn seek;
} SfdTransportInterface;

typedef struct SfdTransportSetup {
    const SfdTransportInterface *entries[9];
} SfdTransportSetup;

typedef struct SfdTransportRegistry {
    const SfdTransportInterface *entries[15];
} SfdTransportRegistry;

typedef struct SfdBufferCreateConfig {
    const SfdTransportSetup *transport_setup;
    u8 *memory;
    int buffer_sizes[7];
    int unused_word;
    int pack_size;
} SfdBufferCreateConfig;

typedef struct SfdCreateConfig {
    SfdBufferCreateConfig buffer;
    int frame_count;
    int maximum_width;
    int maximum_height;
    int video_output_format;
    u8 *handle_memory;
    u32 handle_memory_size;
} SfdCreateConfig;

/* SFD_GetHdrInf: what the stream headers say. */
typedef struct SfdPlaybackSettings {
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int bit_rate;
    int frame_rate_code;
    int mux_rate;
    int fixed_flag;
    int vbv_buffer_size;
    int audio_element_count;   /* -1 until a header says it, like the next two */
    int video_element_count;
    int private_element_count;
    int unused[4];
} SfdPlaybackSettings;

/* SFD_GetPlyInf: counters of the playback. */
typedef struct SfdPlaybackRuntime {
    int decoded_pictures;
    int skipped_pictures;
    int mpv_decoded_count;
    int mpv_skipped_count;
    int empty_macroblock_pictures;
    int frame_outstanding;
    int buffer_pause;
    int buffer_pause_count;
    int input_short;
    int no_free_frame;
    int copied_words[6];
} SfdPlaybackRuntime;

typedef s32 (*SfdTimeSourceFn)(SfdHandle *handle, s32 *value, s32 *scale);
typedef s32 (*SfdUserIsSkipFn)(SfdHandle *handle, s32 picture_type, s32 value, s32 scale);

typedef struct SfdTimeUnit {
    s32 active;
    SfdTimeCode timecode;
    s32 value;
    s32 scale;
} SfdTimeUnit;

typedef struct SfdTimerState {
    SfdTimeSourceFn time_sources[6];
    SfdUserIsSkipFn is_skip;
    SfdTimeUnit initial_time;
    SfdTimeUnit maximum_time;
    SfdTimeUnit stream_time;
    SfdTimeUnit current_time;
    SfdTimeUnit video_start_time;
    SfdTimeUnit output_start_time;
    s32 start_time_value;
    s32 start_time_scale;
    s32 scr_base;
    s32 audio_start_pts;
    s32 concat_fields[3];
    s32 concat_times[32];
    s32 total_sample_rate;
    s32 total_fields[3];
    s32 total_samples[32];
    s32 video_end_value;
    s32 video_end_scale;
    s32 max_frame_time_value;
    s32 max_frame_time_scale;
    s32 current_time_value;
    s32 current_time_scale;
    s32 interval_last;
    s32 interval_estimate;
    s32 interval_max;
    s32 interval_min;
    s32 cleared_word_after_interval_min;
    s32 video_clock_sample;
    s32 speed;
    s32 force_startable;
    s32 cleared_word_after_force_startable;
    s32 unread_one;
    s32 frame_time_repeat_count;
    float previous_frame_time;
    s32 previous_frame_ready;
    float last_frame_time;
    volatile s32 frame_clock;
    s32 previous_clock_sample;
    SfdTimeSourceFn external_clock;
    volatile s32 previous_external_sample;
    volatile s32 current_clock_sample;
    volatile s32 clock_sample_scale;
    SFTST_Work test_work;
    u8 unused_tail[0x20];
} SfdTimerState;

typedef struct SfdPtsQueue {
    SfdPtsEntry *entries;
    int capacity;
    int count;
    int write_index;
    int read_index;
} SfdPtsQueue;

typedef struct SfdBufferSupply {
    int kind;
    SJ *stream_joint;
    u8 *buffer;
    int buffer_size;
    int extra_size;
    int nonpositive_word;
} SfdBufferSupply;

typedef struct SfdBufferRing {
    SfdBufferSupply supply;
    u8 *delimiter_position;
    u8 *delimiter_end;
    int write_total;
    int read_total;
    SfdPtsQueue pts_queue;
} SfdBufferRing;

typedef struct SfdBufferChannel {
    SJ *stream_joint;
    SfdBufferHandleFn handle_callback;
    SfdBufferObjectFn object_callback;
    void *object;
} SfdBufferChannel;

typedef struct SfdVideoFrame {
    int state;
    SfdVideoFrameInfo info;
} SfdVideoFrame;

typedef struct SfdBufferVideo {
    u8 *buffer;
    int buffer_size;
    int cleared_word_08;
    int cleared_word_0C;
    SfdVideoFrame *frames;
} SfdBufferVideo;

typedef struct SfdBufferAudio {
    u8 *buffer;
    int buffer_size;
    int cleared_words[7];
    int cleared_word_24;
    int cleared_word_28;
    int cleared_word_2C;
} SfdBufferAudio;

typedef union SfdBufferWork {
    SfdBufferRing ring;
    SfdBufferVideo video;
    SfdBufferAudio audio;
    SfdBufferChannel user_channels[3];
    u8 raw[0x3C];
} SfdBufferWork;

typedef struct SfdBufferState {
    int storage_mode;
    int active;
    int prepared;
    int terminated;
    SfdBufferWork work;
    int input_transport;
    int output_transport;
    int unused_words[8];
} SfdBufferState;

/* Data that a transport can take or give: two chunks and three words. */
typedef struct SfdBufferTransfer {
    SJCK chunks[2];
    int cleared_word_10;
    int total;
    int cleared_word_18;
} SfdBufferTransfer;

typedef struct SfdTransportState {
    int prepared;
    int terminated;
    void *context;
    const SfdTransportInterface *interface;
    int input_buffer;
    int output_buffer;
    int audio_output_buffer;
    int user_output_buffer;
    int end_position;
    u8 unused_tail[0x20];
} SfdTransportState;

/* How the audio transport sets and gets pan and volume (SFD_tr_ao_auto_p). */
typedef struct SfdAudioOutput SfdAudioOutput;
struct SfdAudioOutput {
    void *context;
    void (*set_pan)(SfdHandle *handle, int channel, int pan, SfdAudioOutput *output);
    int (*get_pan)(SfdHandle *handle, int channel, SfdAudioOutput *output);
    void (*set_volume)(SfdHandle *handle, int volume, SfdAudioOutput *output);
    int (*get_volume)(SfdHandle *handle, SfdAudioOutput *output);
    void (*set_speed)(SfdHandle *handle, int speed);
    int reserved_18;
};

typedef struct SfdUserOutput {
    int state;
    SfdBufferChannel channels[3];
} SfdUserOutput;

/* What the first headers of one stream say: 0 until the headers are read. */
typedef struct SfdRawHeader {
    u8 data[0x200];
    int size;
} SfdRawHeader;

typedef struct SfdSeeVideo {
    int active;
    int byte_rate;
    int fixed_flag;
    SfdTimeUnit initial_time;
    SfdRawHeader raw_header;
} SfdSeeVideo;

/* What the audio transport (sfd_adxt.c) keeps of a stream for a seek. */
typedef struct SfdSeeAudio {
    int active;
    int byte_rate;
    int fixed_flag;
    int channel_count;
    int sample_rate;
    int sample_count;
} SfdSeeAudio;

typedef struct SfdSeeTiming {
    int byte_rate;
    int discovered_file_size;
    int discovered_time_value;
    int discovered_time_scale;
    int video_enabled;
    int audio_enabled;
    int unused_word;
    int file_size;
    int total_time_value;
    int total_time_scale;
    int requested_byte_rate;
    int seek_position;
} SfdSeeTiming;

/* The last system headers of a stream: one with video and one with audio. */
typedef struct SfdSystemHeaders {
    u8 data[2][0xB0];
    int length[2];
} SfdSystemHeaders;

/* What the system transport (sfd_mps.c) keeps of a stream for a seek. */
typedef struct SfdSeeSystem {
    int active;
    int byte_rate;
    int fixed_flag;
    int video_bound;
    int audio_bound;
    int scr_base;
    int pts_baseline;
    int first_video_stream;
    int first_audio_stream;
    SfdSystemHeaders headers;
    u8 unused_tail[0x98];
} SfdSeeSystem;

/* The work of a seek: what is known of the movie (the start of SFD_EntrySeek's buffer). */
typedef struct SfdSeeWork {
    int analyzed;
    int byte_rate;
    int fixed_flag;
    SfdHeaderState header;
    SfdSeeSystem system;
    SfdSeeVideo video;
    SfdSeeAudio audio;
    u8 unused_after_audio[0x80];
    SfdSeeTiming timing;
} SfdSeeWork;

typedef struct SfdSeekRequest {
    int cleared_word;
    int position;
    int position_scale;
} SfdSeekRequest;

typedef struct SfdSeekState {
    SfdSeeWork *work;
    SfdSeekRequest request;
} SfdSeekState;

typedef struct SfdTimerSummary {
    s64 total;
    s64 minimum;
    s64 maximum;
    int count;
    int unused_tail;
} SfdTimerSummary;

/* The context of transport 1 (sfd_mps.c). */
typedef void (*SfmpsElementFn)(void *argument, int element_id);

typedef struct SfmpsWork {
    struct MpsHandle *decoder;
    int max_video_bound;
    int max_audio_bound;
    int pts_baseline;
    int audio_pts_baseline;
    int concat_count;
    int previous_video_stream;
    int previous_audio_stream;
    int first_video_stream;
    int first_audio_stream;
    int selected_video_stream;
    int selected_audio_stream;
    int delimiter_state;
    SJ *element_outputs[0x44];
    SfmpsElementFn element_callback;
    void *element_argument;
    u8 unused_tail[0x1C];
} SfmpsWork;

/* The context of transport 3 (sfd_adxt.c). */
typedef struct SfdAdxtParameters {
    int stream_buffer_size;
    int stream_buffer_extra_size;
    void *stream_buffer;
    int maximum_channels;
    int decoder_work_size;
    int decoder_buffer_size;
    void *decoder_buffer;
} SfdAdxtParameters;

typedef void (*SfadxtCopyFn)(SfdHandle *handle, const u8 *data, int size, int *consumed);

typedef struct SfadxtWork {
    struct ADXTHandle *decoder;
    SJ *stream_joint;
    SfdAdxtParameters parameters;
    int maximum_time_value;
    int maximum_time_scale;
    int start_pending;
    int samples_to_discard;
    int header_inserted;
    int sample_offset;
    SfadxtCopyFn copy;
    int seek_depth;
    int server_frequency;
    int copied_bytes;
} SfadxtWork;

struct SfdHandle {
    SfdCreateConfig create_config;
    int server_request;
    int playback_state;
    int requested_state;
    int paused;
    int pause_count;
    u8 unused_after_pause_count[0x20];
    SfdHeaderState header_state;
    SfdPlaybackSettings playback_settings;
    SfdPlaybackRuntime playback_runtime;
    SfdErrorInfo error_info;
    intptr_t conditions[100];
    intptr_t default_conditions[100];
    SfdTimerState timer_state;
    SfdBufferState buffers[8];
    SfdVideoFrame video_frames[16];
    SfdTransportState transports[9];
    SfmpsWork mps_work;
    u8 unused_after_mps_work[0x54];
    SfdMpvFrameWork mpv_work;
    SfadxtWork adxt_work;
    u8 unused_after_adxt_work[0x60];
    SfdAudioOutput audio_output;
    SfdUserOutput user_output;
    SfdSeekState seek_state;
    SfdTimerSummary timer_summaries[6];
};

typedef struct SfdTimerLibraryWork {
    s32 vsync_count;
    s32 cleared_word;
    s32 vsync_frequency;
} SfdTimerLibraryWork;

typedef struct SfdLibraryWork {
    intptr_t default_conditions[100];
    const SfdTransportRegistry *transport_registry_source;
    int vsync_frequency;
    int cleared_word;
    SfdErrorInfo error_info;
    SfdTimerLibraryWork timer_work;
    int buffer_work;
    SfdTransportRegistry transport_registry;
    int reset_in_progress;
    ADXTHandle *retained_adxt;
    SfdHandle *handles[8];
} SfdLibraryWork;

extern SfdLibraryWork SFLIB_libwork; /* SFLIB_libwork */

int SFLIB_CheckHn(SfdHandle *handle);
int SFLIB_SetErr(SfdHandle *handle, int error);
void SFLIB_InitErrInf(SfdErrorInfo *info);
void SFLIB_UnlockCs(int *token);                    /* SFLIB_UnlockCs */
void SFLIB_LockCs(int *token);                    /* SFLIB_LockCs */
int SFBUF_GetTermFlg(SfdHandle *handle, int buffer);                /* SFBUF_GetTermFlg */
void SFBUF_SetTermFlg(SfdHandle *handle, int buffer, int terminated); /* SFBUF_SetTermFlg */
int SFBUF_GetPrepFlg(SfdHandle *handle, int buffer);                /* SFBUF_GetPrepFlg */
void SFBUF_SetPrepFlg(SfdHandle *handle, int buffer, int prepared); /* SFBUF_SetPrepFlg */
intptr_t SFSET_GetCond(SfdHandle *handle, int condition);             /* SFSET_GetCond */
void SFSET_SetCond(SfdHandle *handle, int condition, intptr_t value); /* SFSET_SetCond */
int SFTRN_IsSetup(SfdHandle *handle, int transport);             /* SFTRN_IsSetup */
int SFTRN_GetTermFlg(SfdHandle *handle, int transport);             /* SFTRN_GetTermFlg */
void SFTRN_SetTermFlg(SfdHandle *handle, int transport, int terminated); /* SFTRN_SetTermFlg */
int SFTRN_GetPrepFlg(SfdHandle *handle, int transport);             /* SFTRN_GetPrepFlg */
void SFTRN_SetPrepFlg(SfdHandle *handle, int transport, int prepared); /* SFTRN_SetPrepFlg */
int SFTRN_CallTrtTrif(SfdHandle *handle, int transport, int callback, intptr_t parameter, int value); /* SFTRN_CallTrtTrif */
int SFTRN_CallTrSetup(SfdHandle *handle, int callback);              /* SFTRN_CallTrSetup */

#endif
