#ifndef SOFDEC_SFD_HANDLE_H
#define SOFDEC_SFD_HANDLE_H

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
    int field_0C;
    int field_10;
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
    int field_24;
    int ring_alignment;
} SfdBufferCreateConfig;

typedef struct SfdCreateConfig {
    SfdBufferCreateConfig buffer;
    int picture_user_buffer_minimum;
    int maximum_width;
    int maximum_height;
    int video_output_format;
    u8 *handle_memory;
    u32 handle_memory_size;
} SfdCreateConfig;

/* SFD_GetHdrInf: what the stream headers say. */
typedef struct SfdPlaybackSettings {
    int values_00[5];
    int frame_rate_code;
    int values_18[10];
} SfdPlaybackSettings;

/* SFD_GetPlyInf: counters of the playback. */
typedef struct SfdPlaybackRuntime {
    int decoded_pictures;
    int skipped_pictures;
    int field_08;
    int field_0C;
    int field_10;
    int frame_outstanding;
    int buffer_pause;
    int buffer_pause_count;
    int field_20;
    int field_24;
    int field_28[6];
} SfdPlaybackRuntime;

typedef int (*SfdTimeSourceFn)(SfdHandle *handle, int *value, int *scale);
typedef int (*SfdUserIsSkipFn)(SfdHandle *handle, int picture_type, int value, int scale);

typedef struct SfdTimeUnit {
    int active;
    SfdTimeCode timecode;
    int value;
    int scale;
} SfdTimeUnit;

typedef struct SfdTimerState {
    SfdTimeSourceFn time_sources[6];
    SfdUserIsSkipFn is_skip;
    SfdTimeUnit initial_time;
    SfdTimeUnit maximum_time;
    SfdTimeUnit stream_time;
    SfdTimeUnit current_time;
    SfdTimeUnit video_start_time;
    SfdTimeUnit elapsed_time;
    int start_time_value;
    int start_time_scale;
    int field_114;
    int audio_start_pts;
    int history_fields[3];
    int history_samples[32];
    int window_enabled;
    int window_fields[3];
    int window_samples[32];
    int video_end_value;
    int video_end_scale;
    int field_240;
    int field_244;
    int current_time_value;
    int current_time_scale;
    int interval_last;
    int interval_estimate;
    int interval_max;
    int interval_min;
    int field_260;
    int video_clock_sample;
    int speed;
    int field_26C;
    int field_270;
    int field_274;
    int frame_time_repeat_count;
    float previous_frame_time;
    int previous_frame_ready;
    float last_frame_time;
    volatile int frame_clock;
    int previous_clock_sample;
    SfdTimeSourceFn external_clock;
    volatile int previous_external_sample;
    volatile int current_clock_sample;
    volatile int clock_sample_scale;
    SFTST_Work test_work;
    u8 unknown_460[0x20];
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
    int field_14;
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
    int field_08;
    int field_0C;
    SfdVideoFrame *frames;
} SfdBufferVideo;

typedef struct SfdBufferAudio {
    u8 *buffer;
    int buffer_size;
    int fields_08[7];
    int field_24;
    int field_28;
    int field_2C;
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
    int field_54[8];
} SfdBufferState;

/* Data that a transport can take or give: two chunks and three words. */
typedef struct SfdBufferTransfer {
    SJCK chunks[2];
    int field_10;
    int total;
    int field_18;
} SfdBufferTransfer;

typedef struct SfdTransportState {
    int prepared;
    int terminated;
    void *context;
    const SfdTransportInterface *interface;
    int parameter_10;
    int parameter_14;
    int parameter_18;
    int parameter_1C;
    int state;
    u8 unknown_24[0x20];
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
    int field_08;
    SfdTimeUnit initial_time;
    SfdRawHeader raw_header;
} SfdSeeVideo;

/* What the audio transport (sfd_adxt.c) keeps of a stream for a seek. */
typedef struct SfdSeeAudio {
    int active;
    int byte_rate;
    int field_08;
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
    int field_18;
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
    int rate_bound;
    int video_bound;
    int audio_bound;
    int scr_base;
    int video_pts_baseline;
    int first_video_stream;
    int first_audio_stream;
    SfdSystemHeaders headers;
    u8 unknown_18C[0x98];
} SfdSeeSystem;

/* The work of a seek: what is known of the movie (the start of SFD_EntrySeek's buffer). */
typedef struct SfdSeeWork {
    int analyzed;
    int byte_rate;
    int field_08;
    SfdHeaderState header;
    SfdSeeSystem system;
    SfdSeeVideo video;
    SfdSeeAudio audio;
    u8 unknown_0D14[0x80];
    SfdSeeTiming timing;
} SfdSeeWork;

typedef struct SfdSeekRequest {
    int field_00;
    int position;
    int field_08;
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
    int field_1C;
} SfdTimerSummary;

/* The context of transport 1 (sfd_mps.c). */
typedef void (*SfmpsElementFn)(void *argument, int element_id);

typedef struct SfmpsWork {
    struct MpsHandle *decoder;
    int max_video_bound;
    int max_audio_bound;
    int video_pts_baseline;
    int audio_pts_baseline;
    int concat_count;
    int previous_video_stream;
    int previous_audio_stream;
    int first_video_stream;
    int first_audio_stream;
    int selected_video_id;
    int selected_audio_id;
    int delimiter_state;
    SJ *element_outputs[0x44];
    SfmpsElementFn element_callback;
    void *element_argument;
    u8 unknown_14C[0x1C];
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
    int paused;
    int discarded_samples;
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
    u8 unknown_0058[0x20];
    SfdHeaderState header_state;
    SfdPlaybackSettings playback_settings;
    SfdPlaybackRuntime playback_runtime;
    SfdErrorInfo error_info;
    int conditions_primary[100];
    int conditions_secondary[100];
    SfdTimerState timer_state;
    SfdBufferState buffers[8];
    SfdVideoFrame video_frames[16];
    SfdTransportState transports[9];
    SfmpsWork mps_work;
    u8 unknown_1E6C[0x54];
    SfdMpvFrameWork mpv_work;
    SfadxtWork adxt_work;
    u8 unknown_2858[0x60];
    SfdAudioOutput audio_output;
    SfdUserOutput user_output;
    SfdSeekState seek_state;
    SfdTimerSummary timer_summaries[6];
};

typedef struct SfdTimerLibraryWork {
    int vsync_count;
    int field_04;
    int source;
} SfdTimerLibraryWork;

typedef struct SfdLibraryWork {
    int default_conditions[100];
    const SfdTransportRegistry *transport_registry_source;
    int timer_source;
    int field_198;
    SfdErrorInfo error_info;
    SfdTimerLibraryWork timer_work;
    int buffer_work;
    SfdTransportRegistry transport_registry;
    int reset_in_progress;
    void *retained_adxt;
    SfdHandle *handles[8];
} SfdLibraryWork;

extern SfdLibraryWork lbl_12_bss_7C64; /* SFLIB_libwork */

int sflib_CheckHandle(SfdHandle *handle);              /* SFLIB_CheckHn */
int sflib_RecordError(SfdHandle *handle, int error);   /* SFLIB_SetErr */
void sflib_ClearErrorInfo(SfdErrorInfo *info);            /* SFLIB_InitErrInf */
void sflib_Lock(int *token);                    /* SFLIB_UnlockCs */
void sflib_Unlock(int *token);                    /* SFLIB_LockCs */
int SFBUF_GetTermFlg(SfdHandle *handle, int buffer);                /* SFBUF_GetTermFlg */
void SFBUF_SetTermFlg(SfdHandle *handle, int buffer, int terminated); /* SFBUF_SetTermFlg */
int SFBUF_GetPrepFlg(SfdHandle *handle, int buffer);                /* SFBUF_GetPrepFlg */
void SFBUF_SetPrepFlg(SfdHandle *handle, int buffer, int prepared); /* SFBUF_SetPrepFlg */
int SFSET_GetCond(SfdHandle *handle, int condition);             /* SFSET_GetCond */
void SFSET_SetCond(SfdHandle *handle, int condition, int value); /* SFSET_SetCond */
int SFTRN_IsSetup(SfdHandle *handle, int transport);             /* SFTRN_IsSetup */
int SFTRN_GetTermFlg(SfdHandle *handle, int transport);             /* SFTRN_GetTermFlg */
void SFTRN_SetTermFlg(SfdHandle *handle, int transport, int terminated); /* SFTRN_SetTermFlg */
int SFTRN_GetPrepFlg(SfdHandle *handle, int transport);             /* SFTRN_GetPrepFlg */
void SFTRN_SetPrepFlg(SfdHandle *handle, int transport, int prepared); /* SFTRN_SetPrepFlg */
int SFTRN_CallTrtTrif(SfdHandle *handle, int transport, int callback, intptr_t parameter, int value); /* SFTRN_CallTrtTrif */
int SFTRN_CallTrSetup(SfdHandle *handle, int callback);              /* SFTRN_CallTrSetup */

#endif
