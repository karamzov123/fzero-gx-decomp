#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"
#include "font.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "game/vec3.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"




typedef void (*Sig_ADXT_Stop_SJErrorCallback)(void *object, int error);

struct fn_1_E174_lbl_1_rodata_4E0 {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x4];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
};

typedef struct {
    u32 flags;
    s32 unk_4;
    u32 unk_8;
    u32 unk_C;
} Sig_fn_1_45730_LoadEntry;

typedef struct {
    u32 unk_0;
    u8 pad_4[0x48];
    Sig_fn_1_45730_LoadEntry entry;
} Sig_fn_1_45730_LoadResult;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_11544_LiveCamVec;

typedef struct {
    u8 pad_0[0x13C];
    u32 unk_13C;
    u32 unk_140;
    u32 unk_144;
    s16 unk_148;
    s16 unk_14A;
    s16 unk_14C;
} Obj_1_data_43B8;

typedef struct {
    f32 m[3][4];
} LiveCamMtx;

typedef struct { f32 x, y, z; } V3;

typedef struct {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x34];
    f32 unk_4C;
} LcPool;

typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    u8 pad_C[0x8];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 pad_20[0x60];
    f32 unk_80;
    f32 unk_84;
    f32 unk_88;
    f32 unk_8C;
    f32 unk_90;
    f32 unk_94;
    f32 unk_98;
} fn_1_F3D0_Rodata;

struct fn_1_107B8_lbl_1_rodata_4E0 {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0xA0];
    f32 unk_B8;
    f32 unk_BC;
};

typedef struct Sig_ADXT_Stop_AdxSjdHandle Sig_ADXT_Stop_AdxSjdHandle;

typedef struct Sig_ADXT_Stop_ADXStream Sig_ADXT_Stop_ADXStream;

typedef struct Sig_ADXT_Stop_AXRNAHandle Sig_ADXT_Stop_AXRNAHandle;

typedef struct fn_1_E174_Sig_ADXT_Stop_SJ fn_1_E174_Sig_ADXT_Stop_SJ;

typedef struct fn_1_E174_Sig_ADXT_Stop_SJCK {
    unsigned char *data;
    int len;
} fn_1_E174_Sig_ADXT_Stop_SJCK;

typedef struct fn_1_E174_Sig_ADXT_Stop_SJInterface fn_1_E174_Sig_ADXT_Stop_SJInterface;

struct fn_1_E174_Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(fn_1_E174_Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(fn_1_E174_Sig_ADXT_Stop_SJ *sj);
    void (*reset)(fn_1_E174_Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(fn_1_E174_Sig_ADXT_Stop_SJ *sj, int channel, int max_size, fn_1_E174_Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(fn_1_E174_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_E174_Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(fn_1_E174_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_E174_Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(fn_1_E174_Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(fn_1_E174_Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(fn_1_E174_Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};

struct fn_1_E174_Sig_ADXT_Stop_SJ {
    const fn_1_E174_Sig_ADXT_Stop_SJInterface *interface;
};

typedef struct Sig_ADXT_Stop_ADX_AMP Sig_ADXT_Stop_ADX_AMP;

typedef struct Sig_ADXT_Stop_LSCObject Sig_ADXT_Stop_LSCObject;

typedef struct fn_1_E174_Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    fn_1_E174_Sig_ADXT_Stop_SJ *stream_sj;
    fn_1_E174_Sig_ADXT_Stop_SJ *input_sj;
    fn_1_E174_Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    fn_1_E174_Sig_ADXT_Stop_SJ *amplifier_input[2];
    fn_1_E174_Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} fn_1_E174_Sig_ADXT_Stop_ADXTHandle;

typedef struct fn_1_EBE4_Sig_ADXT_Stop_SJ fn_1_EBE4_Sig_ADXT_Stop_SJ;

typedef struct {
    unsigned char *data;
    int len;
} fn_1_EBE4_Sig_ADXT_Stop_SJCK;

typedef struct fn_1_EBE4_Sig_ADXT_Stop_SJInterface fn_1_EBE4_Sig_ADXT_Stop_SJInterface;

struct fn_1_EBE4_Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj);
    void (*reset)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj, int channel, int max_size, fn_1_EBE4_Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_EBE4_Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_EBE4_Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(fn_1_EBE4_Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};

struct fn_1_EBE4_Sig_ADXT_Stop_SJ {
    const fn_1_EBE4_Sig_ADXT_Stop_SJInterface *interface;
};

typedef struct fn_1_EBE4_Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    fn_1_EBE4_Sig_ADXT_Stop_SJ *stream_sj;
    fn_1_EBE4_Sig_ADXT_Stop_SJ *input_sj;
    fn_1_EBE4_Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    fn_1_EBE4_Sig_ADXT_Stop_SJ *amplifier_input[2];
    fn_1_EBE4_Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} fn_1_EBE4_Sig_ADXT_Stop_ADXTHandle;

typedef struct fn_1_EE44_Sig_ADXT_Stop_SJ fn_1_EE44_Sig_ADXT_Stop_SJ;

typedef struct fn_1_EE44_Sig_ADXT_Stop_SJCK {
    unsigned char *data;
    int len;
} fn_1_EE44_Sig_ADXT_Stop_SJCK;

typedef struct fn_1_EE44_Sig_ADXT_Stop_SJInterface fn_1_EE44_Sig_ADXT_Stop_SJInterface;

struct fn_1_EE44_Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj);
    void (*reset)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj, int channel, int max_size, fn_1_EE44_Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_EE44_Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_EE44_Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(fn_1_EE44_Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};

struct fn_1_EE44_Sig_ADXT_Stop_SJ {
    const fn_1_EE44_Sig_ADXT_Stop_SJInterface *interface;
};

typedef struct fn_1_EE44_Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    fn_1_EE44_Sig_ADXT_Stop_SJ *stream_sj;
    fn_1_EE44_Sig_ADXT_Stop_SJ *input_sj;
    fn_1_EE44_Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    fn_1_EE44_Sig_ADXT_Stop_SJ *amplifier_input[2];
    fn_1_EE44_Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} fn_1_EE44_Sig_ADXT_Stop_ADXTHandle;

typedef struct fn_1_103B0_Sig_ADXT_Stop_SJ fn_1_103B0_Sig_ADXT_Stop_SJ;

typedef struct fn_1_103B0_Sig_ADXT_Stop_SJCK {
    unsigned char *data;
    int len;
} fn_1_103B0_Sig_ADXT_Stop_SJCK;

typedef struct fn_1_103B0_Sig_ADXT_Stop_SJInterface fn_1_103B0_Sig_ADXT_Stop_SJInterface;

struct fn_1_103B0_Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj);
    void (*reset)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj, int channel, int max_size, fn_1_103B0_Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_103B0_Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_103B0_Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(fn_1_103B0_Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};

struct fn_1_103B0_Sig_ADXT_Stop_SJ {
    const fn_1_103B0_Sig_ADXT_Stop_SJInterface *interface;
};

typedef struct fn_1_103B0_Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    fn_1_103B0_Sig_ADXT_Stop_SJ *stream_sj;
    fn_1_103B0_Sig_ADXT_Stop_SJ *input_sj;
    fn_1_103B0_Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    fn_1_103B0_Sig_ADXT_Stop_SJ *amplifier_input[2];
    fn_1_103B0_Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} fn_1_103B0_Sig_ADXT_Stop_ADXTHandle;

typedef struct fn_1_12B88_Sig_ADXT_Stop_SJ fn_1_12B88_Sig_ADXT_Stop_SJ;

typedef struct fn_1_12B88_Sig_ADXT_Stop_SJCK {
    unsigned char *data;
    int len;
} fn_1_12B88_Sig_ADXT_Stop_SJCK;

typedef struct fn_1_12B88_Sig_ADXT_Stop_SJInterface fn_1_12B88_Sig_ADXT_Stop_SJInterface;

struct fn_1_12B88_Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj);
    void (*reset)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj, int channel, int max_size, fn_1_12B88_Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_12B88_Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj, int channel, fn_1_12B88_Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(fn_1_12B88_Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};

struct fn_1_12B88_Sig_ADXT_Stop_SJ {
    const fn_1_12B88_Sig_ADXT_Stop_SJInterface *interface;
};

typedef struct fn_1_12B88_Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    fn_1_12B88_Sig_ADXT_Stop_SJ *stream_sj;
    fn_1_12B88_Sig_ADXT_Stop_SJ *input_sj;
    fn_1_12B88_Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    fn_1_12B88_Sig_ADXT_Stop_SJ *amplifier_input[2];
    fn_1_12B88_Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} fn_1_12B88_Sig_ADXT_Stop_ADXTHandle;

typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0x4];
    u32 unk_C;
    u8 pad_10[0x4];
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    Vec3 unk_1C;
    u8 pad_28[0x24];
    Vec3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x8];
    s16 unk_66;
    u8 pad_68[0x8];
    Vec3 unk_70;
} fn_1_107B8_Sig_fn_1_101D0_Fn_1_101D0_State;

typedef struct {
    f32 x, y, z;
} LcVec;

typedef struct {
    f32 x, y, z;
} Lc1212CVec;

typedef struct {
    f32 x, y, z;
} fn_1_11C08_Vec;

typedef struct {
    u8 pad_0[0x6];
    u16 unk_6;
    u8 pad_8[0x8];
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} Fn_1_101D0_State;

typedef struct {
    u8 pad_0[0x6];
    s16 unk_6;
    u8 pad_8[0x8];
    u16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} fn_1_FCB0_Sig_fn_1_101D0_Fn_1_101D0_State;

typedef struct LiveCameraVec {
    f32 values[3];
} LiveCameraVec;

typedef struct fn_1_FB50_LiveCamera {
    u8 pad_00[0x1c];
    LiveCameraVec position;
    u8 pad_28[0x84];
    s32 mode;
    s32 timer;
    LiveCameraVec saved;
    LiveCameraVec offset;
    LiveCameraVec velocity;
} fn_1_FB50_LiveCamera;

typedef struct {
    f32 m[3][4];
} LcMtx;

typedef struct {
    u8 type;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1C[0x30];
    V3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    f32 unk_74;
    f32 unk_78;
    u8 unk_7C[0x40];
} fn_1_1138C_Cam;

typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1C[0x18];
    V3 unk_34;
    u8 pad_40[0x18];
    f32 unk_58;
    u8 pad_5C[0xC];
    s16 unk_68;
    u8 pad_6A[4];
    s16 unk_6E;
    V3 unk_70;
    u8 unk_7C[0x40];
} fn_1_11748_Cam;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[2];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    f32 unk_1C;
    u8 pad_20[0x14];
    Vec3 unk_34;
    u8 pad_40[0xC];
    Vec3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    u8 pad_74[8];
    f32 unk_7C;
} fn_1_11ABC_LiveCamera;

typedef struct {
    f32 x, y, z;
} Cam11E98Vec;

typedef struct {
    u8 state;          /* 0x00 */
    u8 pad_1[3];
    s16 unk_4;         /* 0x04 */
    s16 unk_6;         /* 0x06 */
    u8 pad_8[0xA];
    s16 unk_12;        /* 0x12 */
    s16 unk_14;        /* 0x14 */
    u8 pad_16[2];
    u32 unk_18;        /* 0x18 */
    Cam11E98Vec pos;   /* 0x1C */
    u8 pad_28[0x24];
    Cam11E98Vec unk_4C; /* 0x4C */
    u8 pad_58[0x24];
    u8 unk_7C[4];      /* 0x7C */
} Cam11E98;

typedef struct {
    u8 pad_0[4];
    s16 unk_4;
    u8 pad_6[0x16];
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u8 pad_28[0x24];
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x6];
    s16 unk_64;
} Camera_1_10268;

typedef struct LiveCam {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1c[0x30];
    Vec3f unk_4c;
    u8 pad_58[0x18];
    Vec3f unk_70;
} LiveCam;

typedef struct {
    u8 mode;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    LcVec unk_1C;
    u8 pad_28[0x24];
    LcVec unk_4C;
    u8 pad_58[4];
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    f32 unk_74;
    u8 pad_78[4];
    LcMtx unk_7C;
} LcState;

typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    fn_1_11C08_Vec unk_1C;
    u8 pad_28[0xC];
    fn_1_11C08_Vec unk_34;
    u8 pad_40[0xC];
    fn_1_11C08_Vec unk_4C;
    u8 pad_58[0x18];
    fn_1_11C08_Vec unk_70;
} fn_1_11C08_Camera;

typedef struct {
    u8 state;            /* 0x00 */
    u8 pad_1[3];
    s16 unk_4;           /* 0x04 */
    s16 unk_6;           /* 0x06 */
    u8 pad_8[0xA];
    s16 unk_12;          /* 0x12 */
    s16 unk_14;          /* 0x14 */
    u8 pad_16[2];
    u32 unk_18;          /* 0x18 */
    Lc1212CVec pos;      /* 0x1C */
    u8 pad_28[0x24];
    Lc1212CVec unk_4C;   /* 0x4C */
    f32 fov;             /* 0x58 */
    s16 unk_5C;          /* 0x5C */
    u8 pad_5E[0x12];
    Lc1212CVec target;   /* 0x70 */
    u8 mtx[0x30];        /* 0x7C */
} Lc1212C;

typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0x4];
    u32 unk_C;
    u8 pad_10[0x4];
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    Vec3 unk_1C;
    u8 pad_28[0x24];
    Vec3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x8];
    u16 unk_66;
} fn_1_10AF0_LiveCamState;

typedef struct {
    f32 x, y, z;
} fn_1_103B0_LiveCamVec;

typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    s16 unk_4;
    u8 pad_6[0xE];
    s16 unk_14;
    u8 pad_16[0x6];
    fn_1_103B0_LiveCamVec pos;
    u8 pad_28[0x24];
    fn_1_103B0_LiveCamVec target;
    f32 fov;
    s16 roll;
    u8 pad_5E[0x6];
    u16 unk_64;
} fn_1_103B0_LiveCamState;
extern void *fn_1_86254(int index);
extern s8 fn_1_86624(void);
extern void fn_1_8A0C(s16 index);
extern void fn_1_56B8(void);
extern u32 fn_1_864E8(int index);
extern void camera_set_selected_value(u8 value);
extern void camera_set_result(s16 value);
extern void *memset(void *, int, u32);
extern int sprintf(char *s, const char *format, ...);
extern s8 fn_1_A5DC4(void);
extern s32 fn_1_F7BE4(s16 arg0);
extern u8 fn_1_F8CF0(s32 shift);
extern const struct fn_1_107B8_lbl_1_rodata_4E0 lbl_1_rodata_4E0;
extern char *lbl_1_data_212A8[45];
extern void fn_1_A1588(void *h, u8 track);
extern void fn_1_A1964(u8 arg);
extern void fn_1_A1CE8(u32 arg0);
extern u32 fn_1_F2F34(void);
extern s32 fn_1_40BB4(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_49410(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_495A0(f32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_495B0(u32 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern f32 fn_1_4B068(const char *text);
extern void fn_1_49514(u32 *);
extern u16 fn_1_48690(u32 unused);
extern u16 fn_1_486C4(u32 value);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern f32 lbl_1_rodata_4F4[19];
extern s16 fn_1_7B054(void);
extern void fn_1_10138();
extern void fn_1_8840(void);
extern int fn_1_45730(char *, Sig_fn_1_45730_LoadResult *);
extern u32 fn_1_45B2C(Sig_fn_1_45730_LoadResult *);
extern void fn_1_458A0(Sig_fn_1_45730_LoadResult *, void *, u32, u32);
extern void fn_1_45850(Sig_fn_1_45730_LoadResult *);
extern void fn_1_107B8(fn_1_107B8_Sig_fn_1_101D0_Fn_1_101D0_State *cam);
extern void fn_1_862D4(int index, Vec3 *out);
extern void fn_1_15578(void *, fn_1_11544_LiveCamVec *, void *, void *, u32, void *, u32, u32, u32, u32);
extern void fn_8006E2B0(void *, Vec3 *);
extern u8 fn_1_A5848(void);
extern u8 lbl_1_bss_17C0;
extern void fn_1_101D0(Fn_1_101D0_State *self);
extern void fn_1_FCB0();
extern void fn_1_A5858(u8 value);
extern s32 camera_get_state(void);
extern u32 fn_1_8627C(s32 index);
extern u32 fn_1_584AC(void);
extern void fn_1_FB50(fn_1_FB50_LiveCamera *camera);
extern void lbl_8006DD14(void *, void *);
extern void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2);
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void lbl_8006DB74(void *);
extern void fn_8006F4E0(s16 *arg0);
extern void fn_1_549F4(void *, void *, f32, f32, f32, f32);
extern void fn_1_54DCC(u8 *data);
extern void fn_1_E688(f32 alpha);
extern void fn_1_494DC(s16 index);
extern void fn_1_A8F40(u8 arg0);
extern f32 fn_1_8652C(int index);
extern void fn_1_520A0(void);
extern void fn_1_52070(u32 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_520CC(void);
extern void fn_1_1138C(fn_1_1138C_Cam *c);
extern void fn_1_11748(fn_1_11748_Cam *c);
extern void fn_1_11ABC(fn_1_11ABC_LiveCamera *camera);
extern void fn_1_11E98(Cam11E98 *cam);
extern void fn_1_10268(Camera_1_10268 *arg);
extern void fn_1_DA34(void);
extern void fn_1_11544(LiveCam *cam);
extern void fn_1_1189C(LcState *state);
extern void fn_1_11C08(fn_1_11C08_Camera *cam);
extern void fn_1_1212C(Lc1212C *cam);
extern void fn_1_10AF0(fn_1_10AF0_LiveCamState *cam);
extern void fn_1_103B0(fn_1_103B0_LiveCamState *cam);
extern u8 fn_1_3F1F8(void);
extern u32 fn_1_4630();
extern void fn_80006E10(const char *path);
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern u32 lbl_1_bss_F5C;
extern const f64 lbl_1_rodata_580;
extern const f64 lbl_1_rodata_588;
extern const f64 lbl_1_rodata_558[5];
extern u32 fn_80008E30(u32);
extern u32 lbl_801A63C0;
extern s8 fn_1_5370(s8 arg0, s32 arg1);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_862A8(int, V3 *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern s32 fn_1_20A5C(Vec3 *pos, f32 *out_t);
extern int fn_1_4C10(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern void fn_1_6DD0(u8 index);
extern f32 lbl_1_bss_1160[403];
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u8 lbl_1_bss_17B4[12];
extern char *strcpy(char *dst, const char *src);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);
extern u32 *fn_1_1289C(u32 *raw_args);
extern const f64 lbl_1_rodata_548[2];
extern s32 lbl_8006D24C(f32, f32);
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D5F0(Vec3 *, Vec3 *, f32);
extern void live_camera_set_shake(s32 value, const f32 *delta);
extern const f64 lbl_1_rodata_540;
extern const f32 lbl_1_rodata_608[13];
extern const f32 lbl_1_rodata_604;
extern f32 lbl_1_bss_17F0;
extern f32 lbl_1_bss_17F4;
extern void fn_1_8645C(int index, void *arg);
extern void lbl_8006DBAC(void *);
extern void fn_8006FA24(void *, void *, void *, f32);
extern void lbl_8006E1F0(f32 *, f32, f32, f32);
extern Cam11E98Vec lbl_1_rodata_63C;
extern void fn_8006ED0C(Vec3 *arg0, Vec3 *arg1, s16 *arg2);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void lbl_8006D7DC(Lc1212CVec *);
extern u8 fn_1_1350C(void *arg0, u8 *arg1);

/* fzgx:begin fn_1_DA34 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern u32 fn_80008E30(u32);
extern u8 lbl_1_bss_17B4[12];
extern void strcpy(Obj_1_bss_3B30 *, void *);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);

extern void fn_1_6DD0(void *);
extern u32 *fn_1_1289C(u32 *);
extern s32 fn_1_4C10(void);
extern s32 fn_1_40BB4(void);
extern s32 fn_1_F2F34(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern f32 lbl_1_rodata_4E0[5];
extern f32 lbl_1_bss_1160[403];
extern void fn_1_5370(s32, s16);
extern f32 lbl_1_rodata_4F4[19];
extern const f64 lbl_1_rodata_548[2];
extern u32 lbl_801A63C0;
extern void fn_1_8636C(s16, void *);
extern void fn_1_862A8(s16, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern s32 lbl_8006D24C(f32, f32);
extern int sprintf(char *, const char *, ...);

// Reports the camera source location and message used by this routine.
void fn_1_DA34(void) {
    OSPanic(lbl_1_data_4420, 0x34, lbl_1_data_4430);
}
/* fzgx:end fn_1_DA34 */

/* fzgx:begin fn_1_DA6C noprologue */
extern void * fn_1_86254(int);
extern s8 fn_1_86624(void);
extern void fn_1_8A0C(u32);
extern u32 fn_1_56B8(void);
extern u32 fn_1_864E8(int);
extern void camera_set_selected_value(u8);
extern void camera_set_result(s16);

typedef struct {
    u8 pad_0[6];
    s16 unk_6;
    s16 unk_8;
} DA6CArg;

void fn_1_DA6C(DA6CArg *arg0) {
    s16 temp_r31;
    s32 var_r30;
    s32 var_r3;
    u32 flags;
    s32 n;

    if (lbl_1_bss_115C == 0) {
        return;
    }
    if (fn_1_4C10() != 0) {
        return;
    }
    if (fn_1_40BB4() != 0) {
        return;
    }
    if (fn_1_F2F34() == 0) {
        return;
    }
    if (fn_1_F4594() >= fn_1_F45A4() - 0x1e) {
        return;
    }

    var_r30 = 1;
    if ((lbl_1_bss_9F8.unk_A >> 6) & 1) {
        var_r30 = 1;
        (*(s8 *)((u8 *)(fn_1_86254(arg0->unk_6)) + 1141)) = -1;
        arg0->unk_6++;
        n = fn_1_86624();
        if (arg0->unk_6 > n - 1) {
            var_r3 = 0;
        } else if (arg0->unk_6 < 0) {
            var_r3 = fn_1_86624() - 1;
        } else {
            var_r3 = arg0->unk_6;
        }
        (*((u8 *)(fn_1_86254(var_r3)) + 1141)) = 0;
        fn_1_6DD0(0);
        fn_1_8A0C(0);
        fn_1_56B8();
    }
    if (arg0->unk_6 >= fn_1_86624()) {
        arg0->unk_6 = 0;
    }
    if (arg0->unk_6 < 0) {
        arg0->unk_6 = fn_1_86624() - 1;
    }
    arg0->unk_8 = arg0->unk_6;

    if ((lbl_1_bss_9F8.unk_A >> 7) & 1) {
        var_r30 = -1;
        (*(s8 *)((u8 *)(fn_1_86254(arg0->unk_6)) + 1141)) = -1;
        arg0->unk_6--;
        n = fn_1_86624();
        if (arg0->unk_6 > n - 1) {
            var_r3 = 0;
        } else if (arg0->unk_6 < 0) {
            var_r3 = fn_1_86624() - 1;
        } else {
            var_r3 = arg0->unk_6;
        }
        (*((u8 *)(fn_1_86254(var_r3)) + 1141)) = 0;
        fn_1_6DD0(0);
        fn_1_8A0C(0);
        fn_1_56B8();
    }
    if (arg0->unk_6 >= fn_1_86624()) {
        arg0->unk_6 = 0;
    }
    if (arg0->unk_6 < 0) {
        arg0->unk_6 = fn_1_86624() - 1;
    }
    arg0->unk_8 = arg0->unk_6;

    flags = fn_1_864E8(arg0->unk_6);
    if ((flags & 0x800) && !(flags & 1)) {
        temp_r31 = arg0->unk_6;
        do {
            (*(s8 *)((u8 *)(fn_1_86254(arg0->unk_6)) + 1141)) = -1;
            arg0->unk_6 += var_r30;
            if (arg0->unk_6 > fn_1_86624() - 1) {
                var_r3 = 0;
            } else if (arg0->unk_6 < 0) {
                var_r3 = fn_1_86624() - 1;
            } else {
                var_r3 = arg0->unk_6;
            }
            (*((u8 *)(fn_1_86254(var_r3)) + 1141)) = 0;
            if (arg0->unk_6 >= fn_1_86624()) {
                arg0->unk_6 = 0;
            }
            if (arg0->unk_6 < 0) {
                arg0->unk_6 = fn_1_86624() - 1;
            }
        } while ((fn_1_864E8(arg0->unk_6) & 0x800) && temp_r31 != arg0->unk_6);

        if (arg0->unk_6 >= fn_1_86624()) {
            arg0->unk_6 = 0;
        }
        if (arg0->unk_6 < 0) {
            arg0->unk_6 = fn_1_86624() - 1;
        }
        arg0->unk_8 = arg0->unk_6;
        if (temp_r31 == arg0->unk_6) {
            camera_set_selected_value(1);
            camera_set_result(arg0->unk_6);
            fn_1_5370(0, 0);
            camera_set_result(arg0->unk_6);
            camera_set_selected_value(0);
            return;
        }
        fn_1_56B8();
    }

    if (arg0->unk_6 >= fn_1_86624()) {
        arg0->unk_6 = 0;
    }
    if (arg0->unk_6 < 0) {
        arg0->unk_6 = fn_1_86624() - 1;
    }
    arg0->unk_8 = arg0->unk_6;
    camera_set_result(arg0->unk_6);
}
/* fzgx:end fn_1_DA6C */

/* fzgx:begin fn_1_DE14 noprologue */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[4];
    s16 unk_6;
    u8 pad_8[4];
    u32 unk_C;
    u8 pad_10[0x54];
    u16 unk_64;
} Fn1DE14State;

void fn_1_DE14(Fn1DE14State *state) {
    u8 enabled;

    if (lbl_1_bss_115C == 0) {
        return;
    }
    if (fn_1_4C10() != 0) {
        return;
    }
    if (fn_1_40BB4() != 0) {
        return;
    }
    if (fn_1_F2F34() == 0) {
        return;
    }
    if (fn_1_F4594() >= fn_1_F45A4() - 0x1e) {
        return;
    }

    enabled = 0;
    if ((lbl_1_bss_9F8.unk_8 >> 8) & 1) {
        enabled = 1;
    }
    if (enabled == 0) {
        return;
    }

    ((f32 *)&lbl_1_bss_1160)[0] = ((f32 *)&lbl_1_rodata_4E0)[0];
    if (state->unk_1 == 0) {
        state->unk_0++;
    } else {
        state->unk_1++;
    }
    if (state->unk_0 >= 4) {
        state->unk_0 = 0;
        state->unk_1 = 1;
    }

    switch (state->unk_1) {
    case 1:
        fn_1_5370(0, state->unk_6);
        break;
    case 2:
        fn_1_5370(1, state->unk_6);
        state->unk_1 = 0;
    default:
        fn_1_5370(1, state->unk_6);
    case 0:
        break;
    }

    state->unk_64 = 0;
    state->unk_C &= ~0x00200000;
    fn_1_6DD0(0);
}
/* fzgx:end fn_1_DE14 */

/* fzgx:begin fn_1_DF74 noprologue */
extern void *memset(void *, int, u32);
extern int sprintf(char *, const char *, ...);
extern s8 fn_1_A5DC4(void);
extern s32 fn_1_F7BE4(s16);
extern u8 fn_1_F8CF0(s32);
extern f32 lbl_1_rodata_4E0[5];
extern char *lbl_1_data_212A8[45];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn1DF74Vec;

/* local view of lbl_1_rodata_4E0 */
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
} Fn1DF74Rodata;

/* the retail TU's .data before the strings this function prints, so the strings land at their retail offsets */
u8 fzgx_obj_lbl_1_data_43B8[0xC] = {1};
u8 fzgx_pool_gap_43C4[0x1CC] = {1};

/* the strings this function prints, each led by the Shift-JIS note sign 0x81F4 (as bytes: MWCC re-encodes a
 * non-ASCII string literal) */
struct {
    u8 note[2];
    char text[6];
} fzgx_pool_data_4590 = {{0x81, 0xF4}, "%s"};
struct {
    u8 note[2];
    char text[14];
} fzgx_pool_data_4598 = {{0x81, 0xF4}, "Brain Cleaner"};
struct {
    u8 note[2];
    char text[30];
} fzgx_pool_data_45A8 = {{0x81, 0xF4}, "Cover of Mute City's theme"};
struct {
    u8 note[2];
    char text[26];
} fzgx_pool_data_45C8 = {{0x81, 0xF4}, "Cover of Big Blue's theme"};

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */
u8 fzgx_obj_lbl_1_bss_1148[8];
f32 lbl_1_bss_1148__fzgx_offset_8;
f32 lbl_1_bss_1148__fzgx_offset_C;
f32 lbl_1_bss_1148__fzgx_offset_10;
u8 fzgx_pool_gap_115C[4];
Fn1DF74Vec fzgx_obj_lbl_1_bss_1160;
f32 lbl_1_bss_1160__fzgx_offset_C;
f32 lbl_1_bss_1160__fzgx_offset_10;
s16 lbl_1_bss_1160__fzgx_offset_14;
s16 lbl_1_bss_1160__fzgx_offset_16;
char lbl_1_bss_1160__fzgx_offset_18[44][0x22];
s16 lbl_1_bss_1160__fzgx_offset_5F0;
s16 fzgx_pool_gap_1752;
s16 lbl_1_bss_1160__fzgx_offset_5F4[44];

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_DF74_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fzgx_obj_lbl_1_data_43B8[0];
    s = fzgx_pool_gap_43C4[0];
    s = fzgx_obj_lbl_1_bss_1148[0];
    s = lbl_1_bss_1148__fzgx_offset_8;
    s = lbl_1_bss_1148__fzgx_offset_C;
    s = lbl_1_bss_1148__fzgx_offset_10;
    s = fzgx_pool_gap_115C[0];
    s = fzgx_obj_lbl_1_bss_1160.x;
    s = lbl_1_bss_1160__fzgx_offset_C;
    s = lbl_1_bss_1160__fzgx_offset_10;
    s = lbl_1_bss_1160__fzgx_offset_14;
    s = lbl_1_bss_1160__fzgx_offset_16;
    s = lbl_1_bss_1160__fzgx_offset_18[0][0];
    s = lbl_1_bss_1160__fzgx_offset_5F0;
    s = fzgx_pool_gap_1752;
    s = lbl_1_bss_1160__fzgx_offset_5F4[0];
}
#pragma section code_type ".text"

/* opt_dead_assignments off keeps the read of k->unk_14 (0.0) into zero where it is written, ahead of the product's
 * loads, which gives retail's float registers */
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 12 disassembly lines (live_camera/fn_1_DA34.c) */
#pragma opt_dead_assignments off
void fn_1_DF74(void) {
    s16 i;
    s16 n;
    Fn1DF74Rodata *k;
    f32 zero;
    f32 half;

    k = (Fn1DF74Rodata *)lbl_1_rodata_4E0;
    if (fn_1_A5DC4()) {
        lbl_1_bss_1160__fzgx_offset_C = k->unk_4;
        lbl_1_bss_1160__fzgx_offset_10 = k->unk_8;
    } else {
        lbl_1_bss_1160__fzgx_offset_C = k->unk_C;
        lbl_1_bss_1160__fzgx_offset_10 = k->unk_10;
    }
    half = lbl_1_bss_1160__fzgx_offset_C * k->unk_18;
    lbl_1_bss_1160__fzgx_offset_14 = 0;
    lbl_1_bss_1160__fzgx_offset_16 = 0;
    zero = k->unk_14;
    lbl_1_bss_1148__fzgx_offset_C = zero;
    lbl_1_bss_1148__fzgx_offset_10 = half;
    memset(lbl_1_bss_1160__fzgx_offset_18, 0, sizeof(lbl_1_bss_1160__fzgx_offset_18));
    lbl_1_bss_1160__fzgx_offset_5F0 = 0;
    for (i = 0; i < 41; i++) {
        if (fn_1_F7BE4(i) != 0) {
            n = lbl_1_bss_1160__fzgx_offset_5F0;
            lbl_1_bss_1160__fzgx_offset_5F4[n] = i;
            sprintf(lbl_1_bss_1160__fzgx_offset_18[n], (char *)&fzgx_pool_data_4590, lbl_1_data_212A8[i]);
            lbl_1_bss_1160__fzgx_offset_5F0++;
        }
    }
    n = lbl_1_bss_1160__fzgx_offset_5F0;
    lbl_1_bss_1160__fzgx_offset_5F4[n] = 41;
    sprintf(lbl_1_bss_1160__fzgx_offset_18[n], (char *)&fzgx_pool_data_4598);
    lbl_1_bss_1160__fzgx_offset_16 = lbl_1_bss_1160__fzgx_offset_5F0++;
    if (fn_1_F8CF0(0)) {
        n = lbl_1_bss_1160__fzgx_offset_5F0;
        lbl_1_bss_1160__fzgx_offset_5F4[n] = 42;
        sprintf(lbl_1_bss_1160__fzgx_offset_18[n], (char *)&fzgx_pool_data_45A8);
        lbl_1_bss_1160__fzgx_offset_5F0++;
    }
    if (fn_1_F8CF0(1)) {
        n = lbl_1_bss_1160__fzgx_offset_5F0;
        lbl_1_bss_1160__fzgx_offset_5F4[n] = 43;
        sprintf(lbl_1_bss_1160__fzgx_offset_18[n], (char *)&fzgx_pool_data_45C8);
        lbl_1_bss_1160__fzgx_offset_5F0++;
    }
    lbl_1_bss_1148__fzgx_offset_8 = k->unk_14;
    /* through a pointer, so x is stored off the vector's address (addi r3,r30,0x18) as in retail */
    {
        f32 *v = &fzgx_obj_lbl_1_bss_1160.x;

        *v++ = k->unk_14;
        *v++ = k->unk_14;
        *v = k->unk_14;
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_DF74 */

/* fzgx:begin fn_1_E174 noprologue */
#include "types.h"

typedef struct Sig_ADXT_Stop_AdxSjdHandle Sig_ADXT_Stop_AdxSjdHandle;
typedef struct Sig_ADXT_Stop_ADXStream Sig_ADXT_Stop_ADXStream;
typedef struct Sig_ADXT_Stop_AXRNAHandle Sig_ADXT_Stop_AXRNAHandle;
typedef struct Sig_ADXT_Stop_SJInterface Sig_ADXT_Stop_SJInterface;
typedef struct Sig_ADXT_Stop_SJ Sig_ADXT_Stop_SJ;
typedef struct Sig_ADXT_Stop_ADX_AMP Sig_ADXT_Stop_ADX_AMP;
typedef struct Sig_ADXT_Stop_LSCObject Sig_ADXT_Stop_LSCObject;
typedef struct Sig_ADXT_Stop_SJCK {
    unsigned char *data;
    int len;
} Sig_ADXT_Stop_SJCK;
typedef void (*Sig_ADXT_Stop_SJErrorCallback)(void *object, int error);
struct Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(Sig_ADXT_Stop_SJ *sj);
    void (*reset)(Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int max_size, Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};
struct Sig_ADXT_Stop_SJ {
    const Sig_ADXT_Stop_SJInterface *interface;
};
typedef struct Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    Sig_ADXT_Stop_SJ *stream_sj;
    Sig_ADXT_Stop_SJ *input_sj;
    Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    Sig_ADXT_Stop_SJ *amplifier_input[2];
    Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} Sig_ADXT_Stop_ADXTHandle;

struct fn_1_E174_lbl_1_bss_1148 {
    u8 pad_0[0x8];
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xF];
    f32 unk_24;
    u8 pad_28[0x4];
    s16 unk_2C;
    s16 unk_2E;
    u8 pad_30[0x5D8];
    s16 unk_608;
    u8 pad_60A[0x5A];
    u8 unk_664;
};
struct fn_1_E174_lbl_1_data_43B8 {
    u8 pad_0[0x148];
    s16 unk_148;
    s16 unk_14A;
    s16 unk_14C;
};
struct fn_1_E174_lbl_1_rodata_4E0 {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x4];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
};
struct fn_1_E174_lbl_1_bss_9F8 {
    u8 pad_0[0x12];
    u16 unk_12;
};

extern s16 lbl_1_bss_960;
extern struct fn_1_E174_lbl_1_bss_1148 lbl_1_bss_1148;
extern struct fn_1_E174_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern struct fn_1_E174_lbl_1_data_43B8 lbl_1_data_43B8;
extern struct fn_1_E174_lbl_1_rodata_4E0 lbl_1_rodata_4E0;
extern u32 fn_1_A1588(Sig_ADXT_Stop_ADXTHandle *, u32);
extern u32 fn_1_A1964(u32);
extern u32 fn_1_A1CE8(u32);
extern u32 fn_1_F2F34(void);
extern u32 lbl_1_bss_6EAD0;
extern s32 fn_1_40BB4(void);
extern u8 lbl_1_bss_6F243;
extern void fn_1_A2D84(u32);

/* WARNING: compiler-diff device, not original code: opt_lifetimes off; removal changes 158 disassembly lines (live_camera/fn_1_E174.c) */
#pragma opt_lifetimes off
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 50 disassembly lines (live_camera/fn_1_E174.c) */
#pragma opt_propagation off
void fn_1_E174(f32 arg0) {
    /* WARNING: compiler-diff device, not original code: f32 load carrier; reading the member directly changes 12 disassembly lines */
    f32 fzgx_live;
    struct fn_1_E174_lbl_1_bss_1148 *p_lbl_1_bss_1148;
    struct fn_1_E174_lbl_1_data_43B8 *p_lbl_1_data_43B8;
    struct fn_1_E174_lbl_1_rodata_4E0 *p_lbl_1_rodata_4E0;
    struct fn_1_E174_lbl_1_bss_9F8 *p_lbl_1_bss_9F8;
    s16 v0;
    u32 v1;
    s32 v2;
    f32 v3;
    u32 v5;
    s16 v4;
    u32 v6;
    f32 v7;
    u32 v8;
    f32 v9;
    s32 v10;
    s16 v11;
    u32 v12;
    u32 v13;
    f32 v14;
    f32 v15;
    f32 v16;
    s32 v17;
    u32 t7;
    u32 t8;
    u32 t9;
    u32 t10;
    u32 t11;
    u32 t12;
    u32 t13;
    u32 t14;
    u32 t15;
    u32 t16;
    u32 t19;
    u32 t20;
    u32 t21;
    u32 t22;
    u32 t23;
    u32 t24;
    u32 t25;
    u32 t26;
    p_lbl_1_data_43B8 = (struct fn_1_E174_lbl_1_data_43B8 *)&lbl_1_data_43B8;
    p_lbl_1_bss_1148 = (struct fn_1_E174_lbl_1_bss_1148 *)&lbl_1_bss_1148;
    p_lbl_1_rodata_4E0 = (struct fn_1_E174_lbl_1_rodata_4E0 *)&lbl_1_rodata_4E0;
    if (((10) == lbl_1_bss_960)) {
    fn_1_A1CE8((p_lbl_1_data_43B8->unk_148 & 0xFF));
    } else {
    if (((12) == lbl_1_bss_960) || (s32)fn_1_F2F34() != 0) {
    v0 = p_lbl_1_data_43B8->unk_148;
    v1 = (v0 - 41);
    switch (v1) {
    case 1:
    fn_1_A1CE8(((((1) + v0)) & 0xFF));
    break;
    case 2:
    fn_1_A1CE8(((((1) + v0)) & 0xFF));
    break;
    default:
    fn_1_A1CE8((v0 & 0xFF));
    }
    }
    }
    v3 = arg0;
    if (p_lbl_1_bss_1148->unk_14 != 0 && fn_1_40BB4() == 0 && (s32)fn_1_F2F34() != 0) {
    if (p_lbl_1_bss_1148->unk_664 != 0) {
    p_lbl_1_data_43B8->unk_14A = 41;
    p_lbl_1_bss_1148->unk_664 = 0;
    if (p_lbl_1_data_43B8->unk_148 != 41) {
    p_lbl_1_data_43B8->unk_148 = 41;
    lbl_1_bss_6F243 = 0;
    }
    v2 = p_lbl_1_data_43B8->unk_148;
    if (v2 < 41) {
    v2 = (v2 & 0xFF);
    t7 = fn_1_A1964(v2);
    v2 = t7;
    v2 = (p_lbl_1_data_43B8->unk_148 & 0xFF);
    t8 = fn_1_A1CE8(v2);
    v2 = t8;
    } else {
    v5 = (v2 - 41);
    switch (v5) {
    case 0:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t9 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 38);
    v2 = t9;
    v2 = (p_lbl_1_data_43B8->unk_148 & 0xFF);
    t10 = fn_1_A1CE8(v2);
    v2 = t10;
    break;
    case 1:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t11 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 44);
    v2 = t11;
    v2 = p_lbl_1_data_43B8->unk_148;
    v2 = ((v2 + 1) & 0xFF);
    t12 = fn_1_A1CE8(v2);
    v2 = t12;
    break;
    case 2:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t13 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 43);
    v2 = t13;
    v2 = p_lbl_1_data_43B8->unk_148;
    v2 = ((v2 + 1) & 0xFF);
    t14 = fn_1_A1CE8(v2);
    v2 = t14;
    break;
    default:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t15 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 38);
    v2 = t15;
    v2 = (p_lbl_1_data_43B8->unk_148 & 0xFF);
    t16 = fn_1_A1CE8(v2);
    v2 = t16;
    }
    }
    }
    if (((12) == lbl_1_bss_960)) {
    p_lbl_1_bss_9F8 = (struct fn_1_E174_lbl_1_bss_9F8 *)&lbl_1_bss_9F8;
    if (((p_lbl_1_bss_9F8->unk_12 >> 9) & 0x1) != 0) {
    v3 = p_lbl_1_rodata_4E0->unk_1C;
    v2 = 0xA9010000;
    v6 = (p_lbl_1_bss_1148->unk_2E + 1);
    v7 = p_lbl_1_bss_1148->unk_24;
    p_lbl_1_bss_1148->unk_2E = v6;
    v2 += 1536;
    p_lbl_1_data_43B8->unk_14C = 60;
    p_lbl_1_bss_1148->unk_8 = v3;
    p_lbl_1_bss_1148->unk_C = v7;
    fn_1_A2D84(v2);
    }
    if (((p_lbl_1_bss_9F8->unk_12 >> 8) & 0x1) != 0) {
    v2 = 0xA9010000;
    v3 = p_lbl_1_rodata_4E0->unk_1C;
    v8 = (p_lbl_1_bss_1148->unk_2E - 1);
    v9 = (-p_lbl_1_bss_1148->unk_24);
    (p_lbl_1_data_43B8->unk_14C = (60));
    v2 += 1536;
    p_lbl_1_bss_1148->unk_2E = v8;
    p_lbl_1_bss_1148->unk_8 = v3;
    p_lbl_1_bss_1148->unk_C = v9;
    fn_1_A2D84(v2);
    }
    }
    v2 = p_lbl_1_data_43B8->unk_14C;
    if (v2 != 0) {
    p_lbl_1_data_43B8->unk_14C = (v2 - 1);
    } else {
    v3 = p_lbl_1_bss_1148->unk_8;
    if (v3 != p_lbl_1_rodata_4E0->unk_14) {
    p_lbl_1_bss_1148->unk_8 = (v3 - p_lbl_1_rodata_4E0->unk_20);
    }
    }
    if (p_lbl_1_bss_1148->unk_2E < 0) {
    v2 = p_lbl_1_bss_1148->unk_608;
    p_lbl_1_bss_1148->unk_2E = (v2 - 1);
    }
    v2 = p_lbl_1_bss_1148->unk_608;
    if (p_lbl_1_bss_1148->unk_2E > (v2 - 1)) {
    p_lbl_1_bss_1148->unk_2E = 0;
    }
    v2 = (u32)((u8 *)p_lbl_1_bss_1148 + 1548);
    v10 = (*(s16 *)(v2 + (p_lbl_1_bss_1148->unk_2E << 1)));
    p_lbl_1_data_43B8->unk_14A = v10;
    if (v10 < 0) {
    p_lbl_1_data_43B8->unk_14A = 43;
    }
    if (p_lbl_1_data_43B8->unk_14A >= 44) {
    p_lbl_1_data_43B8->unk_14A = 0;
    }
    if (p_lbl_1_data_43B8->unk_148 != (v11 = p_lbl_1_data_43B8->unk_14A) && ((0) == p_lbl_1_data_43B8->unk_14C)) {
    p_lbl_1_data_43B8->unk_148 = v11;
    lbl_1_bss_6F243 = 0;
    if (v11 < 41) {
    v2 = (v11 & 0xFF);
    t19 = fn_1_A1964(v2);
    v2 = t19;
    } else {
    v12 = (v11 - 41);
    switch (v12) {
    case 0:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t20 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 38);
    v2 = t20;
    break;
    case 1:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t21 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 44);
    v2 = t21;
    break;
    case 2:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t22 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 43);
    v2 = t22;
    break;
    default:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t23 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 38);
    v2 = t23;
    }
    }
    }
    v2 = p_lbl_1_data_43B8->unk_148;
    v13 = (v2 - 41);
    switch (v13) {
    case 1:
    v2 = ((v2 + 1) & 0xFF);
    t24 = fn_1_A1CE8(v2);
    v2 = t24;
    break;
    case 2:
    v2 = ((v2 + 1) & 0xFF);
    t25 = fn_1_A1CE8(v2);
    v2 = t25;
    break;
    default:
    v2 = (v2 & 0xFF);
    t26 = fn_1_A1CE8(v2);
    v2 = t26;
    }
    if (((*(u16 *)((u8 *)&lbl_1_bss_9F8 + 16) >> 4) & 0x1) != 0) {
    v2 = p_lbl_1_bss_1148->unk_2C;
    p_lbl_1_bss_1148->unk_2C = (v2 + 1);
    }
    if (p_lbl_1_bss_1148->unk_2C >= 4) {
    p_lbl_1_bss_1148->unk_2C = 0;
    }
    v4 = p_lbl_1_bss_1148->unk_2C;
    v2 = (u32)((u8 *)p_lbl_1_bss_1148 + 24);
    v14 = p_lbl_1_rodata_4E0->unk_14;
    fzgx_live = p_lbl_1_rodata_4E0->unk_0;
    v15 = fzgx_live;
    v16 = p_lbl_1_rodata_4E0->unk_24;
    v17 = 0;
    while ((s16)v17 < 3) {
    if (((s16)v17) == v4) {
    v3 = *(f32 *)(v2);
    v3 = (v3 + v16);
    *(f32 *)((u8 *)v2 + 0) = v3;
    } else {
    v3 = *(f32 *)(v2);
    v3 = (v3 - v16);
    *(f32 *)((u8 *)v2 + 0) = v3;
    }
    v3 = *(f32 *)(v2);
    if (v3 < v14) {
    *(f32 *)((u8 *)v2 + 0) = v14;
    }
    v3 = *(f32 *)(v2);
    if (v3 > v15) {
    *(f32 *)((u8 *)v2 + 0) = v15;
    }
    v2 = (v2 + 4);
    v17++;
    }
    }
}

#pragma opt_propagation reset

#pragma opt_lifetimes reset
/* fzgx:end fn_1_E174 */

/* fzgx:begin fn_1_E688 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern u32 fn_80008E30(u32);
extern u8 lbl_1_bss_17B4[12];
extern void strcpy(Obj_1_bss_3B30 *, void *);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);

extern void fn_1_6DD0(void *);
extern u32 *fn_1_1289C(u32 *);
extern s32 fn_1_4C10(void);
extern s32 fn_1_40BB4(void);
extern s32 fn_1_F2F34(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern f32 lbl_1_rodata_4E0[5];
extern f32 lbl_1_bss_1160[403];
extern void fn_1_5370(s32, s16);
extern f32 lbl_1_rodata_4F4[19];
extern const f64 lbl_1_rodata_548[2];
extern u32 lbl_801A63C0;
extern void fn_1_8636C(s16, void *);
extern void fn_1_862A8(s16, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern s32 lbl_8006D24C(f32, f32);
extern int sprintf(char *, const char *, ...);

#include "font.h"

extern int sprintf(char *, const char *, ...);
extern void fn_1_49410(void);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495A0(f32);
extern void fn_1_49590(f32);
extern void fn_1_495C8(u8);
extern void fn_1_495B0(u32);
extern void fn_1_496FC(f32, f32);
extern f32 fn_1_4B068(const char *);
extern void fn_1_49514(u32 *);
extern s8 fn_1_A5DC4(void);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern const FontDrawPacket lbl_1_rodata_26F8;

typedef struct {
    u8 r, g, b, a;
} Fn1E688Color;

/* the retail TU's .data before the strings this function prints, so the strings land at their retail offsets */
u8 fzgx_obj_lbl_1_data_43B8[0xC] = {1};
u8 fzgx_pool_gap_43C4[0x220] = {1};

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */
u8 fzgx_obj_lbl_1_bss_1148[0xC];
f32 lbl_1_bss_1148__fzgx_offset_C;
f32 lbl_1_bss_1148__fzgx_offset_10;
u8 fzgx_pool_gap_115C[4];
u8 fzgx_obj_lbl_1_bss_1160[0xC];
f32 lbl_1_bss_1160__fzgx_offset_C;
f32 lbl_1_bss_1160__fzgx_offset_10;
s16 fzgx_pool_gap_1174;
s16 lbl_1_bss_1160__fzgx_offset_16;
char lbl_1_bss_1160__fzgx_offset_18[44][0x22];
s16 lbl_1_bss_1160__fzgx_offset_5F0;

/* the literals earlier functions of the TU put in the .rodata pool (0x4E0..0x507), so this function's own
 * literals and conversion constants land at their retail offsets */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime(void) {
    volatile f32 s;  /* fzgx-allow: S2 primer sink */
    s = 1.0f;
    s = 300.0f;
    s = 320.0f;
    s = 234.0f;
    s = 230.0f;
    s = 0.0f;
    s = 0.5f;
    s = 2.0f;
    s = 0.01f;
    s = 0.02f;
}
__declspec(section ".fzgxpool") static void fn_1_E688_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fzgx_obj_lbl_1_data_43B8[0];
    s = fzgx_pool_gap_43C4[0];
    s = fzgx_obj_lbl_1_bss_1148[0];
    s = lbl_1_bss_1148__fzgx_offset_C;
    s = lbl_1_bss_1148__fzgx_offset_10;
    s = fzgx_pool_gap_115C[0];
    s = fzgx_obj_lbl_1_bss_1160[0];
    s = lbl_1_bss_1160__fzgx_offset_C;
    s = lbl_1_bss_1160__fzgx_offset_10;
    s = fzgx_pool_gap_1174;
    s = lbl_1_bss_1160__fzgx_offset_16;
    s = lbl_1_bss_1160__fzgx_offset_18[0][0];
    s = lbl_1_bss_1160__fzgx_offset_5F0;
}
#pragma section code_type ".text"

/* retail keeps every product separate (fmuls; fadds), with no fused multiply-add */
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 347 disassembly lines (live_camera/fn_1_E688.c) */
#pragma fp_contract off
void fn_1_E688(f32 alpha) {
    char text[5][35];
    FontDrawPacket packet;
    s16 i;
    s16 idx;
    f32 width;

    alpha = (alpha < 0.0f) ? 0.0f : ((alpha > 1.0f) ? 1.0f : alpha);
    lbl_1_bss_1148__fzgx_offset_C += 0.2 * -lbl_1_bss_1148__fzgx_offset_C;
    for (i = 0; i < 5; i++) {
        idx = i - 2 + lbl_1_bss_1160__fzgx_offset_16;
        if (idx < 0) {
            idx = idx + lbl_1_bss_1160__fzgx_offset_5F0;
        } else if (idx > lbl_1_bss_1160__fzgx_offset_5F0 - 1) {
            idx = idx - lbl_1_bss_1160__fzgx_offset_5F0;
        }
        if (i == 2) {
            sprintf(text[i], "%s", lbl_1_bss_1160__fzgx_offset_18[idx]);
        } else {
            sprintf(text[i], "%s", lbl_1_bss_1160__fzgx_offset_18[idx]);
        }
    }
    if (alpha <= 0.0f) {
        return;
    }
    fn_1_49410();
    fn_1_4954C(2.0f);
    fn_1_4955C(0.6f, 0.6f);
    fn_1_495A0(alpha);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_495B0((1U << 31) | (1U << 30));
    for (i = 0; i < 5; i++) {
        fn_1_496FC(lbl_1_bss_1148__fzgx_offset_C + (320.0f + lbl_1_bss_1160__fzgx_offset_C * (i - 2)), 62.0f);
        fn_1_4A0D8(text[i]);
    }
    width = fn_1_4B068(text[2]);
    {
        Fn1E688Color color = {0x00, 0x32, 0xFF, 0xFF};

        width = (16.0f + width) / 2.0f;
        lbl_1_bss_1148__fzgx_offset_10 +=0.2f * (width - lbl_1_bss_1148__fzgx_offset_10);
        fn_1_49514((u32 *)&color);
    }
    fn_1_496FC(320.0f + lbl_1_bss_1148__fzgx_offset_10, 62.0f);
    fn_1_4A0D8("]");
    fn_1_496FC(320.0f - lbl_1_bss_1148__fzgx_offset_10, 62.0f);
    fn_1_4A0D8("[");
    /* retail has both branches, word for word, each with its own pooled colour */
    if (fn_1_A5DC4()) {
        Fn1E688Color color = {0x00, 0x00, 0x00, 0xFF};

        packet = lbl_1_rodata_26F8;
        packet.image = 5;
        packet.x = 320.0f - lbl_1_bss_1160__fzgx_offset_C / 2.0f;
        packet.y = 62.0f;
        *(Fn1E688Color *)packet.color = color;
        packet.scale_x *= lbl_1_bss_1160__fzgx_offset_10 / fn_1_48690(packet.image);
        packet.scale_y *= 32 / fn_1_486C4(packet.image);
        packet.alpha = alpha;
        packet.z = 1.0f;
        packet.flags = 0x8000B;
        fn_1_4F734(&packet);
        packet.flags = 9;
        packet.x = 320.0f + lbl_1_bss_1160__fzgx_offset_C / 2.0f;
        fn_1_4F734(&packet);
    } else {
        Fn1E688Color color = {0x00, 0x00, 0x00, 0xFF};

        packet = lbl_1_rodata_26F8;
        packet.image = 5;
        packet.x = 320.0f - lbl_1_bss_1160__fzgx_offset_C / 2.0f;
        packet.y = 62.0f;
        *(Fn1E688Color *)packet.color = color;
        packet.scale_x *= lbl_1_bss_1160__fzgx_offset_10 / fn_1_48690(packet.image);
        packet.scale_y *= 32 / fn_1_486C4(packet.image);
        packet.alpha = alpha;
        packet.z = 1.0f;
        packet.flags = 0x8000B;
        fn_1_4F734(&packet);
        packet.flags = 9;
        packet.x = 320.0f + lbl_1_bss_1160__fzgx_offset_C / 2.0f;
        fn_1_4F734(&packet);
    }
    packet = lbl_1_rodata_26F8;
    packet.image = 0x9607;
    packet.x = 320.0f;
    packet.y = 62.0f;
    packet.z = 3.0f;
    packet.flags = 10;
    packet.alpha = alpha;
    fn_1_50190(&packet, fn_1_A5DC4() ? 940.0f : 650.0f, 36.0f, 0.0f, 0.0f, 3.0f, 3.0f);
}
#pragma fp_contract reset
/* fzgx:end fn_1_E688 */

/* fzgx:begin fn_1_EBE4 noprologue */
#include "types.h"

typedef struct Sig_ADXT_Stop_AdxSjdHandle Sig_ADXT_Stop_AdxSjdHandle;
typedef struct Sig_ADXT_Stop_ADXStream Sig_ADXT_Stop_ADXStream;
typedef struct Sig_ADXT_Stop_AXRNAHandle Sig_ADXT_Stop_AXRNAHandle;
typedef struct Sig_ADXT_Stop_SJInterface Sig_ADXT_Stop_SJInterface;
typedef struct Sig_ADXT_Stop_SJ Sig_ADXT_Stop_SJ;
typedef struct Sig_ADXT_Stop_ADX_AMP Sig_ADXT_Stop_ADX_AMP;
typedef struct Sig_ADXT_Stop_LSCObject Sig_ADXT_Stop_LSCObject;
typedef struct {
    unsigned char *data;
    int len;
} Sig_ADXT_Stop_SJCK;
typedef void (*Sig_ADXT_Stop_SJErrorCallback)(void *object, int error);
struct Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(Sig_ADXT_Stop_SJ *sj);
    void (*reset)(Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int max_size, Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};
struct Sig_ADXT_Stop_SJ {
    const Sig_ADXT_Stop_SJInterface *interface;
};
typedef struct Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    Sig_ADXT_Stop_SJ *stream_sj;
    Sig_ADXT_Stop_SJ *input_sj;
    Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    Sig_ADXT_Stop_SJ *amplifier_input[2];
    Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} Sig_ADXT_Stop_ADXTHandle;

struct fn_1_EBE4_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};
struct fn_1_EBE4_lbl_1_bss_1148 {
    u8 unk_0;
    u8 pad_1[0xB];
    f32 unk_C;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0x64F];
    u8 unk_664;
    u8 pad_665[0x1];
    u16 unk_666;
    u32 unk_668;
    u8 unk_66C;
    u8 pad_66D[0x3];
    u32 unk_670;
    u32 unk_674;
    u8 unk_678;
};
struct fn_1_EBE4_lbl_1_data_43B8 {
    u8 pad_0[0x148];
    s16 unk_148;
    u16 unk_14A;
    u16 unk_14C;
};

typedef struct {
    u32 w0;
    u32 w1;
} EBE4Pair;

extern f32 lbl_1_rodata_4F4;
extern s16 fn_1_7B054(void);
extern s16 lbl_1_bss_960;
extern struct fn_1_EBE4_lbl_1_bss_1148 lbl_1_bss_1148;
extern struct fn_1_EBE4_lbl_1_data_43B8 lbl_1_data_43B8;
extern u32 fn_1_A1588(Sig_ADXT_Stop_ADXTHandle *, u32);
extern u32 fn_1_A1CE8(u32);
extern u32 fn_1_F2F34(void);
extern u32 lbl_1_bss_6EAD0;
extern u8 lbl_1_bss_6F243;
extern void fn_1_10138(void *);
extern void fn_1_8840(void);

u32 fn_1_EBE4(struct fn_1_EBE4_Arg0 *arg0, s32 arg1, u32 arg2, f32 arg3) {
    void * v2;
    struct fn_1_EBE4_lbl_1_bss_1148 *p_lbl_1_bss_1148;
    void * v0;
    struct fn_1_EBE4_lbl_1_data_43B8 *p_lbl_1_data_43B8;
    u32 v3;
    u32 v1;
    u32 v6;
    s16 t0;
    u32 t3;
    u32 t4;
    u32 t5;
    p_lbl_1_data_43B8 = (struct fn_1_EBE4_lbl_1_data_43B8 *)&lbl_1_data_43B8;
    p_lbl_1_bss_1148 = (struct fn_1_EBE4_lbl_1_bss_1148 *)&lbl_1_bss_1148;
    p_lbl_1_bss_1148->unk_666 = 0;
    p_lbl_1_bss_1148->unk_668 = -1;
    v0 = (((u8 *)p_lbl_1_data_43B8 + 208));
    p_lbl_1_data_43B8->unk_14C = 60;
    p_lbl_1_bss_1148->unk_C = lbl_1_rodata_4F4;
    p_lbl_1_bss_1148->unk_14 = 0;
    p_lbl_1_bss_1148->unk_0 = 0;
    p_lbl_1_bss_1148->unk_66C = 0;
    arg0->unk_C = (arg0->unk_C & 0xFFF7FFFF);
    v1 = 0;
    v2 = v0;
    v3 = (u32)arg0;
    do {
    t0 = fn_1_7B054();
    v3 = t0;
    v3 = (s16)v3;
    if (*(s32 *)(v2) == (s32)v3) {
    *(u32 *)((u8 *)(u32)arg0 + 12) = (*(u32 *)((u8 *)(u32)arg0 + 12) | 0x80000);
    }
    v1++;
    v2 = (((u8 *)v2 + 4));
    } while (v1 < 26);
    if ((s32)arg2 != 0) {
    *(u8 *)((u8 *)arg0 + 0) = 6;
    *(u16 *)((u8 *)arg0 + 18) = 5;
    *(u16 *)((u8 *)arg0 + 20) = 0;
    *(u32 *)((u8 *)arg0 + 24) = 0;
    *(u16 *)((u8 *)arg0 + 16) = 0;
    fn_1_10138(arg0);
    } else {
    *(u8 *)((u8 *)arg0 + 0) = 5;
    *(u16 *)((u8 *)arg0 + 18) = 2;
    *(u16 *)((u8 *)arg0 + 20) = 9;
    *(u32 *)((u8 *)arg0 + 24) = 0;
    *(u16 *)((u8 *)arg0 + 16) = 0;
    }
    *(u8 *)((u8 *)arg0 + 1) = 0;
    *(u16 *)((u8 *)arg0 + 100) = 210;
    *(u16 *)((u8 *)arg0 + 106) = 0;
    *(u32 *)((u8 *)arg0 + 12) = (*(u32 *)((u8 *)arg0 + 12) & 0xFFDFFFFF);
    *(f32 *)((u8 *)arg0 + 96) = arg3;
    *(u16 *)((u8 *)arg0 + 92) = 0;
    *(EBE4Pair *)((u8 *)arg0 + 0x28) = *(EBE4Pair *)((u8 *)arg0 + 0x1C);
    *(u32 *)((u8 *)arg0 + 48) = *(u32 *)((u8 *)arg0 + 36);
    *(u16 *)((u8 *)arg0 + 8) = arg1;
    *(u16 *)((u8 *)arg0 + 6) = arg1;
    p_lbl_1_bss_1148->unk_670 = 0;
    p_lbl_1_bss_1148->unk_674 = 0;
    fn_1_8840();
    if (lbl_1_bss_960 == 10 && (s32)arg2 == 0) {
    p_lbl_1_bss_1148->unk_664 = 0;
    p_lbl_1_bss_1148->unk_678 = 2;
    *(u8 *)((u8 *)arg0 + 0) = 0;
    p_lbl_1_data_43B8->unk_14A = 42;
    lbl_1_bss_6F243 = 0;
    if ((p_lbl_1_data_43B8->unk_148) != 42) {
    p_lbl_1_data_43B8->unk_148 = 42;
    }
    v6 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t3 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v6, 1);
    v6 = t3;
    v6 = (p_lbl_1_data_43B8->unk_148 & 0xFF);
    t4 = fn_1_A1CE8(v6);
    v6 = t4;
    } else {
    t5 = fn_1_F2F34();
    v6 = t5;
    if ((s32)v6 != 0 && (s32)arg2 == 0) {
    *(u8 *)((u8 *)arg0 + 0) = 0;
    }
    }
    if (p_lbl_1_bss_1148->unk_664 != 0) {
    p_lbl_1_bss_1148->unk_678 = 2;
    }
    return v6;
}
/* fzgx:end fn_1_EBE4 */

/* fzgx:begin fn_1_EE04 */
typedef struct {
    u8 pad[2];
    s16 state;
} Fn1EE04Context;

typedef void (*Fn1EE04Handler)(Fn1EE04Context *, void *);

// Dispatch the active live-camera handler, then advance camera processing.
void fn_1_EE04(Fn1EE04Context *context) {
    ((Fn1EE04Handler *)&lbl_1_data_4440)[context->state](
        context, &lbl_1_data_4440);
    fn_1_6DD0( (u8)(void *)(0));
}
/* fzgx:end fn_1_EE04 */

/* fzgx:begin fn_1_EE44 */
/* begin game/main_rel/live_camera_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
#define GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

// Types (and the externs that name them) of live_camera.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).



/* begin game/main_rel/adxt_stop_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#define GAME_MAIN_REL_ADXT_STOP_TYPES_H

// The ADXT handle layout recovered from ADXT_Stop's accesses (signature types), shared by game.c and
// live_camera.c, which carried identical copies. Hand-owned (librarian).





#endif  // GAME_MAIN_REL_ADXT_STOP_TYPES_H

/* end game/main_rel/adxt_stop_types.h */


/* Obj_1_data_43B8: from deltawave784/fzgx (CC0) */



typedef struct {
    u8 unk_0;
    u8 pad_1;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u16 unk_8;
    u8 pad_A[0x2];
    u32 unk_C;
    u16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State;




#endif  // GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

/* end game/main_rel/live_camera_types.h */

struct fn_1_EE44_Arg0 {
    u8 unk_0;
    u8 pad_1;
    s16 unk_2, unk_4, unk_6, unk_8;
    u8 pad_A[2];
    u32 unk_C;
    u8 pad_10[2];
    s16 unk_12, unk_14;
    u8 pad_16[6];
    Vec3 unk_1C;
    Vec3 unk_28;
    u8 pad_34[0x18];
    f32 unk_4C[3];
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[2];
    f32 unk_60;
    u16 unk_64;
    u8 pad_66[4];
    u16 unk_6A;
    u8 pad_6C[4];
    f32 unk_70[3];
    u8 pad_7C[0x80];
    u8 unk_FC[0x30];
    u8 unk_12C[0x30];
    u8 unk_15C[4];
};
struct fn_1_EE44_Object {
    u8 pad_0[0x7C];
    u32 unk_7C;
    u8 pad_80[0x80];
    f32 unk_100;
};
typedef void (*Fn1EE44Handler)(struct fn_1_EE44_Arg0 *, void *);

static inline void update_mode(struct fn_1_EE44_Arg0 *arg0, u8 *pool) {
    struct fn_1_EE44_Object *obj;
    if (arg0->unk_6 != 255 && arg0->unk_6 >= 0 &&
        arg0->unk_2 != 5 && arg0->unk_2 != -1) {
        obj = ((void *)fn_1_8627C(arg0->unk_6));
        if (obj != 0) {
            if (obj->unk_7C & 0x01000000) {
                if ((obj->unk_7C & 1) && fn_1_7B054() != 35)
                    return;
                if ((u16)fn_1_584AC() % 2)
                    arg0->unk_12 = 1;
                else
                    arg0->unk_12 = 3;
                arg0->unk_C &= 0xFFDFFFFF;
            }
            if (fn_1_7B054() != 11)
                return;
            if (*(f32 *)(pool + 0x70) < obj->unk_100)
                return;
            if (obj->unk_100 < *(f32 *)(pool + 0x74))
                return;
            {
                if ((u16)fn_1_584AC() % 2)
                    arg0->unk_12 = 1;
                else
                    arg0->unk_12 = 3;
                arg0->unk_C &= 0xFFDFFFFF;
            }
        }
    }
}

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 6 disassembly lines (live_camera/fn_1_EE04.c) */
#pragma opt_propagation off
void fn_1_EE44(struct fn_1_EE44_Arg0 *arg0, f32 arg1) {
    Obj_1_data_43B8 *p_lbl_1_data_43B8;
    u8 *p_lbl_1_rodata_4E0;
    u16 v1;
    u8 v2;
    u16 v3;
    f64 value;
    s16 rotation;
    /* WARNING: compiler-diff device, not original code: hand-built int-to-double conversion against the rodata pool base; not rewritten (pool-mapped constants) */
    union { f64 d; struct { u32 hi, lo; } w; } conversion;
    p_lbl_1_data_43B8 = (Obj_1_data_43B8 *)&lbl_1_data_43B8;
    p_lbl_1_rodata_4E0 = (u8 *)((f32 *)&lbl_1_rodata_4E0);
    arg0->unk_C &= 0x7FFFFFFF;
    arg0->unk_28 = arg0->unk_1C;
    v1 = arg0->unk_64;
    if (v1 != 0)
        arg0->unk_64 = v1 - *(s16 *)((u8 *)p_lbl_1_data_43B8 + 0xCC);
    v2 = arg0->unk_0;
    switch (v2) {
    case 3:
        if (fn_1_40BB4() == 0) {
            if ((lbl_1_bss_9F8.unk_A >> 2) & 1) {
                arg0->unk_12++;
                arg0->unk_14 = 0;
            }
            if ((lbl_1_bss_9F8.unk_A >> 3) & 1) {
                arg0->unk_12--;
                arg0->unk_14 = 0;
            }
            if (arg0->unk_12 >= 4)
                arg0->unk_12 = 0;
            if (arg0->unk_12 < 0)
                arg0->unk_12 = 3;
        }
        break;
    case 6:
        fn_1_101D0( (Fn_1_101D0_State *)((fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State *)arg0));
        break;
    case 0:
    case 1:
    case 2:
    case 5:
        if (v2 == 0) {
            v3 = arg0->unk_6A;
            arg0->unk_6A = v3 + 1;
            arg0->unk_C &= 0xFFDFFFFF;
            if (fn_1_A5848()) {
                if (lbl_1_bss_17C0)
                    lbl_1_bss_17C0--;
                else {
                    fn_1_FCB0((fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State *)arg0);
                    fn_1_A5858(0);
                    arg0->unk_6A = 0;
                }
            }
            if (arg0->unk_6A > 240) {
                arg0->unk_6A = 0;
                fn_1_FCB0((fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State *)arg0);
                fn_1_A5858(0);
            }
        } else {
            if (arg0->unk_64 != 0) {
                f64 bias = *(f64 *)(p_lbl_1_rodata_4E0 + 0x68);
                conversion.w.lo = arg0->unk_64;
                conversion.w.hi = 0x43300000;
                {
                    value = conversion.d;
                    if (!(value - bias >
                        *(f64 *)(p_lbl_1_rodata_4E0 + 0x78)))
                        goto mode_done; /* Join the common per-frame update. */
                }
            }
            if (!(arg0->unk_C & 0x00200000))
                fn_1_FCB0((fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State *)arg0);
        }
        break;
    }
mode_done:
    if ((s8)camera_get_state() == 6 && arg0->unk_12 == 2)
        arg0->unk_12 = (arg0->unk_12 + 1) % 3;
    if (arg0->unk_2 != arg0->unk_12) {
        update_mode(arg0, p_lbl_1_rodata_4E0);
        arg0->unk_2 = arg0->unk_12;
        ((Fn1EE44Handler *)((u8 *)p_lbl_1_data_43B8 + 0x88))[arg0->unk_2](arg0, (u8 *)p_lbl_1_data_43B8 + 0x88);
        fn_1_6DD0( (u8)(void *)(0));
    }
    if (arg0->unk_4 != arg0->unk_14) {
        update_mode(arg0, p_lbl_1_rodata_4E0);
        arg0->unk_4 = arg0->unk_14;
        ((Fn1EE44Handler *)((u8 *)p_lbl_1_data_43B8 + 0x88))[arg0->unk_2](arg0, (u8 *)p_lbl_1_data_43B8 + 0x88);
        fn_1_6DD0( (u8)(void *)(0));
    }
    if (arg0->unk_2 == 5 || arg0->unk_2 == -1)
        arg0->unk_6 = -1;
    else
        arg0->unk_6 = arg0->unk_8;
    ((Fn1EE44Handler *)((u8 *)p_lbl_1_data_43B8 + 0xA4))[arg0->unk_2](arg0, (u8 *)p_lbl_1_data_43B8 + 0xA4);
    fn_1_FB50( (fn_1_FB50_LiveCamera *)(void *)(arg0));
    lbl_8006DD14(arg0->unk_12C, arg0->unk_FC);
    if (arg0->unk_2 == 1 || arg0->unk_2 == 2)
        fn_8006F1F0( (Vec3 *)(void *)(&arg0->unk_1C), (Vec3 *)(void *)(arg0->unk_70), (Vec3 *)(void *)(arg0->unk_4C));
    else
        fn_8006F038( (Vec3 *)(void *)(&arg0->unk_1C), (Vec3 *)(void *)(arg0->unk_4C), arg0->unk_5C);
    lbl_8006DB74(arg0->unk_12C);
    fn_8006F4E0(&rotation);
    fn_1_549F4(&arg0->unk_1C, &rotation, arg0->unk_58, arg0->unk_60,
        *(f32 *)(p_lbl_1_rodata_4E0 + 0x14), *(f32 *)(p_lbl_1_rodata_4E0 + 0x14));
    fn_1_54DCC(arg0->unk_15C);
}
/* fzgx:end fn_1_EE44 */

/* fzgx:begin fn_1_F3D0 noprologue */
#include "types.h"
#include "font.h"

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[0x4];
    s16 unk_6;
    u8 pad_8[0xA];
    s16 unk_12;
} fn_1_F3D0_Arg;

typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    u8 pad_C[0x8];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 pad_20[0x60];
    f32 unk_80;
    f32 unk_84;
    f32 unk_88;
    f32 unk_8C;
    f32 unk_90;
    f32 unk_94;
    f32 unk_98;
} fn_1_F3D0_Rodata;

extern fn_1_F3D0_Rodata lbl_1_rodata_4E0;
extern const FontDrawPacket lbl_1_rodata_26F8;
extern s16 lbl_1_bss_960;

extern s32 fn_1_F2F34(void);
extern s32 fn_1_40BB4(void);
extern u32 fn_1_E688(f32);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_49590(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_495A0(f32);
extern void fn_1_A8F40(u8);
extern f32 fn_1_8652C(int);
extern void fn_1_520A0(void);
extern void fn_1_52070(u32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_520CC(void);

/* camera mode handlers stored in the retail .data table at lbl_1_data_43B8+0x88 */
extern void fn_1_1138C(void);
extern void fn_1_11748(void);
extern void fn_1_11ABC(void);
extern void fn_1_11E98(void);
extern void fn_1_107B8(void);
extern void fn_1_10268(void);
extern void fn_1_DA34(void);
extern void fn_1_11544(void);
extern void fn_1_1189C(void);
extern void fn_1_11C08(void);
extern void fn_1_1212C(void);
extern void fn_1_10AF0(void);
extern void fn_1_103B0(void);

/* file-scope .data objects of the retail TU (lbl_1_data_43B8 .. +0x39C), in retail order:
 * MWCC addresses them off one section base, and the name table at +0x1BC is its own object */
char fzgx_obj_lbl_1_data_43B8[12] = "OVERTAKE";
char fzgx_obj_lbl_1_data_43C4[5] = "JUMP";
char fzgx_obj_lbl_1_data_43CC[9] = "ENEMYHIT";
char fzgx_obj_lbl_1_data_43D8[8] = "WALLHIT";
char fzgx_obj_lbl_1_data_43E0[11] = "SIDEBYSIDE";
char fzgx_obj_lbl_1_data_43EC[6] = "START";
char fzgx_obj_lbl_1_data_43F4[5] = "GOAL";
char fzgx_obj_lbl_1_data_43FC[4] = "LAP";
const char *fzgx_pool_fzgx_obj_lbl_1_data_4400[8] = {
    fzgx_obj_lbl_1_data_43B8, fzgx_obj_lbl_1_data_43C4, fzgx_obj_lbl_1_data_43CC,
    fzgx_obj_lbl_1_data_43D8, fzgx_obj_lbl_1_data_43E0, fzgx_obj_lbl_1_data_43EC,
    fzgx_obj_lbl_1_data_43F4, fzgx_obj_lbl_1_data_43FC,
};
char fzgx_pool_fzgx_obj_lbl_1_data_4420[16] = "live_camera.c";
char fzgx_pool_fzgx_obj_lbl_1_data_4430[16] = "livecam error\n";
void (*fzgx_obj_lbl_1_data_4440[14])(void) = {
    fn_1_1138C, fn_1_11748, fn_1_11ABC, fn_1_11E98, fn_1_107B8, fn_1_10268, fn_1_DA34,
    fn_1_11544, fn_1_1189C, fn_1_11C08, fn_1_1212C, fn_1_10AF0, fn_1_103B0, fn_1_DA34,
};
u32 lbl_1_data_4440__fzgx_offset_38[3] = { 0x00110000, 0x000C1100, 0x000C1100 };
u32 fzgx_obj_lbl_1_data_4484[28] = {
    0x00010000, 0x1, 0x3, 0x5, 0x7, 0x8, 0x9, 0xA, 0xB, 0xD, 0xE, 0xF, 0x10, 0x11,
    0x15, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x1,
};
u32 fzgx_obj_lbl_1_data_44F4[3] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
u16 lbl_1_data_44F4__fzgx_offset_C[4] = { 0x2A, 0x2A, 0x3C, 0 };
char fzgx_obj_lbl_1_data_4508[12] = "AUTO CAMERA";
char fzgx_obj_lbl_1_data_4514[14] = "COURSE CAMERA";
char fzgx_obj_lbl_1_data_4524[11] = "CAR CAMERA";
char fzgx_obj_lbl_1_data_4530[14] = "SELECT CAMERA";
char fzgx_obj_lbl_1_data_4540[17] = "LIVECAM MODE MAX";
char fzgx_obj_lbl_1_data_4554[18] = "OLD RANDOM CAMERA";
char fzgx_obj_lbl_1_data_4568[12] = "TABLE MODE";
const char *lbl_1_data_4568__fzgx_offset_C[7] = {
    fzgx_obj_lbl_1_data_4508, fzgx_obj_lbl_1_data_4514, fzgx_obj_lbl_1_data_4524,
    fzgx_obj_lbl_1_data_4530, fzgx_obj_lbl_1_data_4540, fzgx_obj_lbl_1_data_4554,
    fzgx_obj_lbl_1_data_4568,
};
char lbl_1_data_4568__fzgx_offset_28[8] = "\x81\xF4%s";
char lbl_1_data_4568__fzgx_offset_30[16] = "\x81\xF4" "Brain Cleaner";
char lbl_1_data_4568__fzgx_offset_40[32] = "\x81\xF4" "Cover of Mute City's theme";
char lbl_1_data_4568__fzgx_offset_60[28] = "\x81\xF4" "Cover of Big Blue's theme";
char lbl_1_data_4568__fzgx_offset_7C[4] = "%s";
char lbl_1_data_4568__fzgx_offset_80[4] = "]";
char lbl_1_data_4568__fzgx_offset_84[4] = "[";
char lbl_1_data_4568__fzgx_offset_88[8] = "\t\n\v\f\r";
char lbl_1_data_4568__fzgx_offset_90[16] = "GAME CAMERA\n";
char lbl_1_data_4568__fzgx_offset_A0[24] = "LIVE WITH GAME CAMERA\n";
char lbl_1_data_4568__fzgx_offset_B8[16] = "SELECT CAMERA\n";
char lbl_1_data_4568__fzgx_offset_C8[4] = "%s\n";
char lbl_1_data_4568__fzgx_offset_CC[4] = "%4d";
char lbl_1_data_4568__fzgx_offset_D0[4] = "cam";
char lbl_1_data_4568__fzgx_offset_D4[28] = "livecam_stage_demo_%d.bin";
char lbl_1_data_4568__fzgx_offset_F0[28] = "livecam_stage_demo_1.bin";
char lbl_1_data_4568__fzgx_offset_10C[24] = "livecam_stage_50_4p.bin";
char lbl_1_data_4568__fzgx_offset_124[24] = "livecam_stage_50_3p.bin";
char lbl_1_data_4568__fzgx_offset_13C[24] = "livecam_stage_50_2p.bin";
char lbl_1_data_4568__fzgx_offset_154[32] = "livecam_stage_demo_50_end.bin";
char lbl_1_data_4568__fzgx_offset_174[24] = "livecam_stage_%d.bin";
char lbl_1_data_4568__fzgx_offset_18C[20] = "livecam_stage_1.bin";
char lbl_1_data_4568__fzgx_offset_1A0[4] = "..";
char lbl_1_data_4568__fzgx_offset_1A4[16] = "livecam_%d.bin";
char lbl_1_data_4568__fzgx_offset_1B4[16] = "livecam_1.bin";
char lbl_1_data_4568__fzgx_offset_1C4[20] = "livecam_ball_%d.bin";
char lbl_1_data_4568__fzgx_offset_1D8[20] = "livecam_ball_1.bin";

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_1148[2];
f32 lbl_1_bss_1148__fzgx_offset_8;
u32 lbl_1_bss_1148__fzgx_offset_C[2];
u8 fzgx_obj_lbl_1_bss_115C;
u8 fzgx_pool_gap_bss_115D;
u16 fzgx_pool_lbl_1_bss_1148_gap_115D_fill_115E;
f32 lbl_1_bss_1160[3];
u32 lbl_1_bss_1160__fzgx_offset_C[400];
u8 fzgx_obj_lbl_1_bss_17AC;
u8 fzgx_pool_gap_bss_17AD;
u16 fzgx_pool_lbl_1_bss_1148_gap_17AD_fill_17AE;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_1148;
    s = *(u8 *)&lbl_1_bss_1148__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_1148__fzgx_offset_C;
    s = fzgx_obj_lbl_1_bss_115C;
    s = *(u8 *)&fzgx_pool_gap_bss_115D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_1148_gap_115D_fill_115E;
    s = *(u8 *)&lbl_1_bss_1160;
    s = *(u8 *)&lbl_1_bss_1160__fzgx_offset_C;
    s = fzgx_obj_lbl_1_bss_17AC;
    s = *(u8 *)&fzgx_pool_gap_bss_17AD;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_1148_gap_17AD_fill_17AE;
}
#pragma section code_type ".text"

void fn_1_F3D0(fn_1_F3D0_Arg *arg) {
    fn_1_F3D0_Rodata *ro = &lbl_1_rodata_4E0;
    f32 alpha;
    s32 value;
    FontDrawPacket packet1;
    FontDrawPacket packet2;

    if (fn_1_F2F34() != 0 && arg->unk_12 != 5 && fn_1_40BB4() == 0) {
        fzgx_obj_lbl_1_bss_115C = 1;
        fn_1_E688(lbl_1_bss_1148__fzgx_offset_8);
        alpha = lbl_1_bss_1160[0];
        fn_1_49410();
        fn_1_494DC(6);
        fn_1_495B0((u32)0xC0 << 24);  /* colour/flag word, not an address */
        fn_1_495C8(9);
        fn_1_49590(ro->unk_18);
        fn_1_496FC(ro->unk_8, ro->unk_80);
        fn_1_495A0(alpha);

        if (arg->unk_1 != 0) {
            switch (arg->unk_1) {
            case 1:
                fn_1_4AE0C(lbl_1_data_4568__fzgx_offset_90);
                break;
            case 2:
                fn_1_4AE0C(lbl_1_data_4568__fzgx_offset_A0);
                break;
            case 0:
                break;
            }
        } else {
            switch (arg->unk_0) {
            case 3:
                fn_1_4AE0C(lbl_1_data_4568__fzgx_offset_B8);
                break;
            default:
                fn_1_A8F40(0x33);
                fn_1_4AE0C(lbl_1_data_4568__fzgx_offset_C8, lbl_1_data_4568__fzgx_offset_C[arg->unk_0]);
                fn_1_A8F40(0xFF);
                break;
            }
        }

        alpha = lbl_1_bss_1160[1];
        value = fn_1_8652C(arg->unk_6);
        fn_1_49410();
        if (lbl_1_bss_960 == 12) {
            fn_1_494DC(0x2B);
        } else {
            fn_1_494DC(0xF);
        }
        fn_1_520A0();
        fn_1_52070(0x220);
        fn_1_496FC(ro->unk_84, ro->unk_88);
        fn_1_4966C(ro->unk_1C, ro->unk_14);
        fn_1_495A0(alpha);
        fn_1_4AE0C(lbl_1_data_4568__fzgx_offset_CC, value);

        packet1 = lbl_1_rodata_26F8;
        packet1.image = (lbl_1_bss_960 == 12) ? 0x9601 : 0x9401;
        packet1.x = ro->unk_8C;
        packet1.y = ro->unk_90;
        packet1.alpha = alpha;
        fn_1_4F734(&packet1);
        fn_1_520CC();

        alpha = lbl_1_bss_1160[2];
        packet2 = lbl_1_rodata_26F8;
        packet2.image = (lbl_1_bss_960 == 12) ? 0x9602 : 0x941F;
        fn_1_520A0();
        fn_1_52070(0x220);
        packet2.x = ro->unk_94;
        packet2.y = ro->unk_98;
        packet2.alpha = alpha;
        fn_1_4F734(&packet2);
        fn_1_520CC();
    }
}
/* fzgx:end fn_1_F3D0 */

/* fzgx:begin fn_1_F6A8 noprologue */
#include "types.h"
#include "types.h"
#include "types.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "types.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "types.h"
#include "types.h"

/* begin rel/main_rel/globals.h (deltawave784/fzgx@13b0aeca (CC0)) */
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H


// Generated by `fzgx headers --module main_rel`: layouts recovered from every access in the
// module's disassembly (matched or not). Field names are offsets until the librarian names them;
// offsets and widths are facts, names are not. Regenerate rather than hand-edit padding.

// lbl_1_bss_960: .bss size 0x2, referenced by 110 functions, shape {'object': 231}
extern s16 lbl_1_bss_960;

#endif  // REL_MAIN_REL_GLOBALS_H

/* end rel/main_rel/globals.h */
/* begin rel/main_rel/live_camera.h (deltawave784/fzgx@13b0aeca (CC0)) */
#ifndef REL_MAIN_REL_LIVE_CAMERA_H
#define REL_MAIN_REL_LIVE_CAMERA_H

/* rel/main_rel/globals.h: inlined above */

// Generated by `fzgx headers --module main_rel --tu live_camera.c`: globals of live_camera.c (referenced by its
// functions or living in its .data block), layouts recovered from every access in the module.

// lbl_1_data_43B8: .data size 0xC, 11 refs from live_camera.c
// one view of the TU's .data run from 0x43B8 (strings follow at +0x68 and +0x280..)
typedef struct {
    u8 pad_0[0x13C];
    u32 unk_13C;
    u32 unk_140;
    u32 unk_144;
    s16 unk_148;
    s16 unk_14A;
    s16 unk_14C;
} Obj_1_data_43B8;
extern Obj_1_data_43B8 lbl_1_data_43B8;  // typedefs.json decl override

// lbl_1_bss_1148: .bss size 0x14, 9 refs from live_camera.c
// one view of the TU's .bss run from 0x1148: fn_1_E174 and fn_1_FA84 address it off one base
typedef struct {
    u8 unk_0;
    u8 pad_1[0x7];
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    u8 unk_14;
    u8 pad_15[0xF];
    f32 unk_24;
    u8 pad_28[0x4];
    s16 unk_2C;
    s16 unk_2E;
    u8 pad_30[0x5D8];
    s16 unk_608;
    u8 pad_60A[0x5A];
    u8 unk_664;
    u8 pad_665[0x17];
    u32 unk_67C;
    u32 unk_680;
    u32 unk_684;
} Obj_1_bss_1148;
extern Obj_1_bss_1148 lbl_1_bss_1148;

// lbl_1_bss_525C: .bss size 0x198, 2 refs from live_camera.c
#ifndef FZGX_TYPES_LBL_1_BSS_525C
#define FZGX_TYPES_LBL_1_BSS_525C
// one layout for every TU header that declares this symbol (librarian, typedefs.json)
typedef struct {
    u32 unk_0;  // 1 loads, 0 stores
    u8 pad_4[0x1];
    u8 unk_5;  // 1 loads, 0 stores
    u8 pad_6[0x1];
    u8 unk_7;  // 1 loads, 0 stores
    u8 pad_8[0xF0];
    u8 unk_F8;  // 2 loads, 0 stores
    u8 pad_F9[0x98];
    u8 unk_191;  // 2 loads, 0 stores
    u8 unk_192;  // 2 loads, 0 stores
    u8 pad_193[0x5];
} Obj_1_bss_525C;
#endif
extern Obj_1_bss_525C lbl_1_bss_525C;

#endif  // REL_MAIN_REL_LIVE_CAMERA_H
#ifndef GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
#define GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

#ifndef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#define GAME_MAIN_REL_ADXT_STOP_TYPES_H

#endif  // GAME_MAIN_REL_ADXT_STOP_TYPES_H
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

#endif  // GAME_VEC3_H

/* end game/vec3.h */

typedef struct {
    u32 flags;
    s32 unk_4;
    u32 unk_8;
    u32 unk_C;
} Sig_fn_1_45730_LoadEntry;

typedef struct {
    u32 unk_0;
    u8 pad_4[0x48];
    Sig_fn_1_45730_LoadEntry entry;
} Sig_fn_1_45730_LoadResult;

extern int fn_1_45730(char *, Sig_fn_1_45730_LoadResult *);
extern u32 fn_1_45B2C(Sig_fn_1_45730_LoadResult *);
extern void fn_1_458A0(Sig_fn_1_45730_LoadResult *, void *, u32, u32);
extern void fn_1_45850(Sig_fn_1_45730_LoadResult *);

#endif  // GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

/* end game/main_rel/live_camera_types.h */

extern s16 fn_1_7B054(void);

extern u8 fn_1_3F1F8(void);
extern u32 fn_1_4630();
extern void fn_80006E10(u32 arg0);
extern int sprintf(char *s, const char *format, ...);
extern u32 lbl_801A6410;

#define ALIGN32(n) (((n) + 0x1F) & ~0x1F)

/* Retail rematerialises the __FILE__ string address (dat + 0x68) at each
 * allocation; keep MWCC from hoisting it into a saved register. */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 322 disassembly lines (live_camera/fn_1_F6A8.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 14 disassembly lines (live_camera/fn_1_F6A8.c) */
#pragma opt_propagation off
/* Load the three live-camera data files into freshly allocated buffers. */
void fn_1_F6A8(void) {
    Obj_1_data_43B8 *dat = (Obj_1_data_43B8 *)&lbl_1_data_43B8;
    Obj_1_bss_1148 *st = (Obj_1_bss_1148 *)&lbl_1_bss_1148;
    u32 size;
    s32 mode;
    u32 n;
    char path[128];
    Sig_fn_1_45730_LoadResult file;

    if ((s32)dat->unk_13C >= 0 && (s32)dat->unk_140 >= 0 && (s32)dat->unk_144 >= 0) {
        return;
    }

    fn_80006E10( (u32)((const char *)dat + 0x280));
    dat->unk_13C = 0;
    st->unk_67C = 0;
    dat->unk_140 = 0;
    st->unk_680 = 0;
    dat->unk_144 = 0;
    st->unk_684 = 0;

    mode = *(s16 *)&lbl_1_bss_960;
    if (mode == 10) {
        sprintf(path, (const char *)dat + 0x284, fn_1_3F1F8());
        if (fn_1_45730(path, &file) == 0) {
            sprintf(path, (const char *)dat + 0x2A0);
            fn_1_45730(path, &file);
        }
    } else if (mode == 14) {
        if (lbl_1_bss_525C.unk_191 & 2) {
            switch (lbl_1_bss_525C.unk_192) {
            case 4:
                sprintf(path, (const char *)dat + 0x2BC);
                break;
            case 3:
                sprintf(path, (const char *)dat + 0x2D4);
                break;
            case 2:
                sprintf(path, (const char *)dat + 0x2EC);
                break;
            default:
                sprintf(path, (const char *)dat + 0x2EC);
                break;
            }
        } else {
            sprintf(path, (const char *)dat + 0x304);
        }
        fn_1_45730(path, &file);
    } else {
        sprintf(path, (const char *)dat + 0x324, fn_1_3F1F8());
        if (fn_1_45730(path, &file) == 0) {
            sprintf(path, (const char *)dat + 0x33C);
            fn_1_45730(path, &file);
        }
    }

    dat->unk_13C = fn_1_45B2C(&file) / 84;
    n = ALIGN32(fn_1_45B2C(&file));
    size = n;
    st->unk_67C = fn_1_4630(lbl_801A6410, n, (const char *)dat + 0x68, 0x58D);
    fn_1_458A0(&file, (void *)st->unk_67C, size, 0);
    fn_1_45850(&file);

    if (fn_1_7B054() == 50) {
        fn_80006E10( (u32)((const char *)dat + 0x350));
        return;
    }

    sprintf(path, (const char *)dat + 0x354, fn_1_3F1F8());
    if (fn_1_45730(path, &file) == 0) {
        sprintf(path, (const char *)dat + 0x364);
        fn_1_45730(path, &file);
    }
    dat->unk_140 = fn_1_45B2C(&file) / 40;
    mode = ALIGN32(fn_1_45B2C(&file));
    size = mode;
    st->unk_680 = fn_1_4630(lbl_801A6410, size, (const char *)dat + 0x68, 0x5A5);
    fn_1_458A0(&file, (void *)st->unk_680, size, 0);
    fn_1_45850(&file);

    sprintf(path, (const char *)dat + 0x374, fn_1_3F1F8());
    if (fn_1_45730(path, &file) == 0) {
        sprintf(path, (const char *)dat + 0x388);
        fn_1_45730(path, &file);
    }
    dat->unk_144 = fn_1_45B2C(&file) / 12;
    n = ALIGN32(fn_1_45B2C(&file));
    size = n;
    st->unk_684 = fn_1_4630(lbl_801A6410, size, (const char *)dat + 0x68, 0x5B6);
    fn_1_458A0(&file, (void *)st->unk_684, size, 0);
    fn_1_45850(&file);

    fn_80006E10( (u32)((const char *)dat + 0x350));
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_F6A8 */

/* fzgx:begin fn_1_FA84 noprologue */
#include "types.h"

struct fn_1_FA84_lbl_1_bss_1148 {
    u8 pad_0[0x67C];
    u32 unk_67C;
    u32 unk_680;
    u32 unk_684;
};
struct fn_1_FA84_lbl_1_data_43B8 {
    u8 pad_0[0x13C];
    u32 unk_13C;
    u32 unk_140;
    u32 unk_144;
};

extern struct fn_1_FA84_lbl_1_bss_1148 lbl_1_bss_1148;
extern struct fn_1_FA84_lbl_1_data_43B8 lbl_1_data_43B8;
extern u32 fn_1_46B4(u32, u32, u32, u32);
extern u32 lbl_801A6410;

void fn_1_FA84(void) {
    struct fn_1_FA84_lbl_1_data_43B8 *p_lbl_1_data_43B8;
    struct fn_1_FA84_lbl_1_bss_1148 *p_lbl_1_bss_1148;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    s32 v7;
    u32 v8;
    u32 t0, t1, t2;
    p_lbl_1_data_43B8 = (struct fn_1_FA84_lbl_1_data_43B8 *)&lbl_1_data_43B8;
    p_lbl_1_bss_1148 = (struct fn_1_FA84_lbl_1_bss_1148 *)&lbl_1_bss_1148;
    v1 = 0;
    v3 = 0;
    if ((s32)p_lbl_1_data_43B8->unk_13C > 0) {
    p_lbl_1_data_43B8->unk_13C = -1;
    v0 = *(u32 *)&lbl_801A6410;
    v1 = (u32)((u8 *)p_lbl_1_data_43B8 + 104);
    v2 = p_lbl_1_bss_1148->unk_67C;
    v3 = 1472;
    t0 = fn_1_46B4(v0, v2, v1, v3);
    v0 = t0;
    }
    v4 = v0;
    v5 = v1;
    v6 = v2;
    v7 = v3;
    if ((s32)p_lbl_1_data_43B8->unk_140 > 0) {
    p_lbl_1_data_43B8->unk_140 = -1;
    v4 = *(u32 *)&lbl_801A6410;
    v5 = (u32)((u8 *)p_lbl_1_data_43B8 + 104);
    v6 = p_lbl_1_bss_1148->unk_680;
    v7 = 1473;
    t1 = fn_1_46B4(v4, v6, v5, v7);
    v4 = t1;
    }
    v8 = v4;
    if ((s32)p_lbl_1_data_43B8->unk_144 > 0) {
    p_lbl_1_data_43B8->unk_144 = -1;
    v8 = *(u32 *)&lbl_801A6410;
    t2 = fn_1_46B4(v8, p_lbl_1_bss_1148->unk_684, (u32)((u8 *)p_lbl_1_data_43B8 + 104), 1474);
    v8 = t2;
    }
}
/* fzgx:end fn_1_FA84 */

/* fzgx:begin fn_1_FB50 */



void fn_1_FB50(fn_1_FB50_LiveCamera *camera) {
    f64 product;
    f64 damping;
    u32 i;

    if (camera->mode == 0) {
        camera->saved = camera->position;
    } else {
        if ((lbl_1_bss_F5C & 0x50000000) == 0) {
            damping = lbl_1_rodata_580;
            for (i = 0; i < 3; i++) {
                product = damping * camera->offset.values[i];
                camera->velocity.values[i] =
                    (camera->velocity.values[i] - product);
            }
            for (i = 0; i < 3; i++) {
                camera->velocity.values[i] =
                    (camera->velocity.values[i] * lbl_1_rodata_588);
            }
            for (i = 0; i < 3; i++) {
                camera->offset.values[i] =
                    camera->offset.values[i] + camera->velocity.values[i];
            }
        }
        psvec_add(&camera->saved.values[0], &camera->offset.values[0], &camera->position.values[0]);
        if ((lbl_1_bss_F5C & 0x50000000) == 0 && camera->timer > 0) {
            camera->timer--;
            if (camera->timer == 0) {
                fn_1_8840();
            }
        }
    }
}
/* fzgx:end fn_1_FB50 */

/* fzgx:begin fn_1_FCB0 */


void fn_1_FCB0(arg0, arg1)
fn_1_FCB0_Sig_fn_1_101D0_Fn_1_101D0_State * arg0;
f32 arg1;
{
    /* WARNING: compiler-diff device, not original code: s16 increment carrier; arg0->unk_6 = v30 + 1 changes 346 disassembly lines */
    s16 fzgx_value;
    u8 v0;
    f64 v1;
    u32 v3;
    s16 v9;
    s16 v29;
    s16 v30;
    u32 v28;
    s32 v_div;
    v0 = (arg0->pad_0)[0];
    if (v0 == 1 && (*(u32 *)((u8 *)arg0 + 12) & 0x80000) != 0) {
        v0 = 4;
        arg0->unk_12 = v0;
        v1 = arg0->unk_64;
        if (v1 > (210.0)) {
            arg0->unk_64 = 0;
        } else {
            arg0->unk_64 = 210;
        }
        return;
    } else {
        if (v0 == 0) {
            if ((*(u32 *)((u8 *)arg0 + 12) & 0x80000) == 0) {
                v3 = (lbl_801A63C0) * 0x676A4B6B + 13259;
                lbl_801A63C0 = v3;
                arg0->unk_12 = ((s32)((v3 >> 16) & 0x7FFF) % 4);
                v9 = *(s16 *)((u8 *)arg0 + 2);
                if ((s32)arg0->unk_12 == v9) {
                    arg0->unk_12 = (s16)((v9 + 1) % 4);
                }
            } else {
                v3 = ((0x676A4B6B) * lbl_801A63C0) + 13259;
                lbl_801A63C0 = v3;
                arg0->unk_12 = ((s32)((v3 >> 16) & 0x7FFF) % 6);
                if (arg0->unk_12 >= 5) {
                    arg0->unk_12 = 4;
                }
                if (arg0->unk_12 == *(s16 *)((u8 *)arg0 + 2)) {
                    if (arg0->unk_12 == 4) {
                        s32 v10 = (s16)(*(s16 *)((u8 *)arg0 + 4));
                        fn_1_107B8( (fn_1_107B8_Sig_fn_1_101D0_Fn_1_101D0_State *)(fn_1_FCB0_Sig_fn_1_101D0_Fn_1_101D0_State *)(arg0));
                        if (v10 == arg0->unk_14) {
                            arg0->unk_12 = ((*(s16 *)((u8 *)arg0 + 2) + 1) % 5);
                        }
                    } else {
                        arg0->unk_12 = ((*(s16 *)((u8 *)arg0 + 2) + 1) % 5);
                    }
                }
            }
        } else {
            v3 = (lbl_801A63C0) * 0x676A4B6B + 13259;
            lbl_801A63C0 = v3;
            arg0->unk_12 = ((s32)(((0x7FFF) & ((v3 >> 16)))) % 6);
            if (arg0->unk_12 == *(s16 *)((u8 *)arg0 + 2)) {
                arg0->unk_12 = ((*(s16 *)((u8 *)arg0 + 2) + 1) % 6);
            }
            if (arg0->unk_12 == 5) {
                arg0->unk_12 = 4;
            }
            if (arg0->unk_12 == 4) {
                if ((*(u32 *)((u8 *)arg0 + 12) & 0x80000) == 0) {
                    arg0->unk_12 = 3;
                }
                if ((arg0->pad_0)[0] == 2) {
                    arg0->unk_12 = ((*(s16 *)((u8 *)arg0 + 2) + 1) % 3);
                }
            }
            if ((s8)camera_get_state() == 6) {
                if (arg0->unk_12 == 2) {
                    arg0->unk_12 = ((arg0->unk_12 + 1) % 3);
                }
            }
        }
    }
    v1 = arg0->unk_64;
    if (v1 > (210.0)) {
        arg0->unk_64 = 0;
    } else {
        arg0->unk_64 = 210;
    }
    if ((s8)camera_get_state() == 6) {
        lbl_801A63C0 = (lbl_801A63C0) * 0x676A4B6B + 13259;
        v3 = ((lbl_801A63C0 >> 16) & 0x7FFF);
        v_div = v3;
        arg0->unk_6 = (v_div % (s8)fn_1_86624());
        if ((fn_1_864E8(arg0->unk_6) & 0x1) == 0) {
            v28 = 0x8000880;
            if ((fn_1_864E8(arg0->unk_6) & v28) != 0) {
                v29 = arg0->unk_6;
                do {
                    v30 = arg0->unk_6;
                    fzgx_value = v30;
                    fzgx_value += 1;
                    arg0->unk_6 = fzgx_value;
                    if (arg0->unk_6 >= (s8)fn_1_86624()) {
                        arg0->unk_6 = 0;
                    }
                    if (arg0->unk_6 < 0) {
                        arg0->unk_6 = (s8)fn_1_86624() - 1;
                    }
                } while ((fn_1_864E8(arg0->unk_6) & v28) != 0 && (s32)v29 != arg0->unk_6);
                if ((s32)v29 == arg0->unk_6) {
                    camera_set_selected_value(1);
                    camera_set_result(arg0->unk_6);
                    fn_1_5370(0, 0);
                    camera_set_result(arg0->unk_6);
                    camera_set_selected_value(0);
                    return;
                }
            }
        }
        *(u16 *)((u8 *)arg0 + 8) = arg0->unk_6;
    }
}
/* fzgx:end fn_1_FCB0 */

/* fzgx:begin fn_1_10138 */
void fn_1_10138(void) {
    Obj_1_bss_17C4_At0 *obj;
    u32 i;
    u32 count;

    lbl_1_bss_17B0 = 0;
    count = lbl_1_data_44F4.unk_0;
    obj = lbl_1_bss_17C4.unk_0;
    i = 0;
    while (i < count) {
        lbl_1_bss_17B0 += fn_80008E30(obj->unk_0);
        i++;
        obj++;
    }
}
/* fzgx:end fn_1_10138 */

/* fzgx:begin fn_1_101C0 */
u32 fn_1_101C0(void) {
    return lbl_1_bss_17B0;
}
/* fzgx:end fn_1_101C0 */

/* fzgx:begin fn_1_101D0 */


void fn_1_101D0(Fn_1_101D0_State *self) {
    Obj_1_bss_17C4_At0 *base;
    u32 count;
    u32 off;

    count = lbl_1_data_44F4.unk_0;
    base = lbl_1_bss_17C4.unk_0;

    if (self->unk_64 == 0) {
        self->unk_10++;
        off = self->unk_10 * 0x54;
        if (self->unk_10 < count) {
            self->unk_64 = fn_80008E30(*(u32 *)((u8 *)base + off));
            self->unk_12 = 5;
            self->unk_14 = self->unk_10;
            self->unk_6 = 0;
            self->unk_18 = 1;
        }
        return;
    }
    self->unk_18 = 0;
}
/* fzgx:end fn_1_101D0 */

/* fzgx:begin fn_1_10268 */

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} Bss_1_17D0;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    f32 unk_1C;
    s16 unk_20;
} Copy_1_10268;


void fn_1_10268(Camera_1_10268 *arg) {
    Obj_1_bss_17C4_At0 *e;
    Copy_1_10268 t;
    u32 n;
    f32 a;

    e = &lbl_1_bss_17C4.unk_0[arg->unk_4];
    t = *(Copy_1_10268 *)((u8 *)e + 8);

    n = fn_80008E30(e->unk_0);

    ((Bss_1_17D0 *)&lbl_1_bss_17D0)->unk_0 = lbl_1_rodata_4F4[0];
    ((Bss_1_17D0 *)&lbl_1_bss_17D0)->unk_4 = (((f32 *)&lbl_1_rodata_4E0))[0];
    ((Bss_1_17D0 *)&lbl_1_bss_17D0)->unk_10 = lbl_1_rodata_4F4[0];
    ((Bss_1_17D0 *)&lbl_1_bss_17D0)->unk_14 = (((f32 *)&lbl_1_rodata_4E0))[0] / ((n * n) >> 2);
    a = n;
    ((Bss_1_17D0 *)&lbl_1_bss_17D0)->unk_C = a;
    ((Bss_1_17D0 *)&lbl_1_bss_17D0)->unk_8 = a;

    arg->unk_64 = fn_80008E30(e->unk_0);

    arg->unk_1C = t.unk_4;
    arg->unk_20 = t.unk_8;
    arg->unk_24 = t.unk_C;
    arg->unk_4C = t.unk_10;
    arg->unk_50 = t.unk_14;
    arg->unk_54 = t.unk_18;
    arg->unk_5C = t.unk_20;
    arg->unk_58 = t.unk_1C;
}
/* fzgx:end fn_1_10268 */

/* fzgx:begin fn_1_103B0 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
#include "types.h"
#include "types.h"

/* begin game/main_rel/live_camera_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
#define GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

// Types (and the externs that name them) of live_camera.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


struct fn_1_E174_lbl_1_rodata_4E0 {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x4];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
};

/* begin game/main_rel/adxt_stop_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#define GAME_MAIN_REL_ADXT_STOP_TYPES_H

// The ADXT handle layout recovered from ADXT_Stop's accesses (signature types), shared by game.c and
// live_camera.c, which carried identical copies. Hand-owned (librarian).


typedef struct Sig_ADXT_Stop_AdxSjdHandle Sig_ADXT_Stop_AdxSjdHandle;
typedef struct Sig_ADXT_Stop_ADXStream Sig_ADXT_Stop_ADXStream;
typedef struct Sig_ADXT_Stop_AXRNAHandle Sig_ADXT_Stop_AXRNAHandle;

typedef struct Sig_ADXT_Stop_SJCK {
    unsigned char *data;
    int len;
} Sig_ADXT_Stop_SJCK;

typedef void (*Sig_ADXT_Stop_SJErrorCallback)(void *object, int error);
typedef struct Sig_ADXT_Stop_SJInterface Sig_ADXT_Stop_SJInterface;
typedef struct Sig_ADXT_Stop_SJ Sig_ADXT_Stop_SJ;

struct Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(Sig_ADXT_Stop_SJ *sj);
    void (*reset)(Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int max_size, Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};

struct Sig_ADXT_Stop_SJ {
    const Sig_ADXT_Stop_SJInterface *interface;
};

typedef struct Sig_ADXT_Stop_ADX_AMP Sig_ADXT_Stop_ADX_AMP;
typedef struct Sig_ADXT_Stop_LSCObject Sig_ADXT_Stop_LSCObject;

typedef struct Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    Sig_ADXT_Stop_SJ *stream_sj;
    Sig_ADXT_Stop_SJ *input_sj;
    Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    Sig_ADXT_Stop_SJ *amplifier_input[2];
    Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} Sig_ADXT_Stop_ADXTHandle;

#endif  // GAME_MAIN_REL_ADXT_STOP_TYPES_H

/* end game/main_rel/adxt_stop_types.h */

#include "game/vec3.h"

typedef struct {
    u32 flags;
    s32 unk_4;
    u32 unk_8;
    u32 unk_C;
} Sig_fn_1_45730_LoadEntry;

typedef struct {
    u32 unk_0;
    u8 pad_4[0x48];
    Sig_fn_1_45730_LoadEntry entry;
} Sig_fn_1_45730_LoadResult;

typedef struct {
    u8 unk_0;
    u8 pad_1;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u16 unk_8;
    u8 pad_A[0x2];
    u32 unk_C;
    u16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} Sig_fn_1_101D0_Fn_1_101D0_State;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_11544_LiveCamVec;

typedef struct {
    f32 m[3][4];
} LiveCamMtx;

extern u32 fn_1_A1588(Sig_ADXT_Stop_ADXTHandle *, u32);
extern int fn_1_45730(char *, Sig_fn_1_45730_LoadResult *);
extern u32 fn_1_45B2C(Sig_fn_1_45730_LoadResult *);
extern void fn_1_458A0(Sig_fn_1_45730_LoadResult *, void *, u32, u32);
extern void fn_1_45850(Sig_fn_1_45730_LoadResult *);
extern u32 fn_1_107B8(Sig_fn_1_101D0_Fn_1_101D0_State *);
extern void fn_1_862D4(s16, Vec3 *);
extern void fn_1_15578(void *, fn_1_11544_LiveCamVec *, void *, void *, u32, void *, u32, u32, u32, u32);
extern void fn_8006E2B0(void *, Vec3 *);

#endif  // GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

/* end game/main_rel/live_camera_types.h */

extern s16 fn_1_7B054(void);
extern void fn_1_10138();
extern void fn_1_8840(void);
extern u32 fn_1_A1CE8(u32);
extern s32 fn_1_F2F34(void);
extern u8 fn_1_3F1F8(void);
extern u32 fn_1_4630();
extern void fn_80006E10(u32 arg0);
extern int sprintf(char *s, const char *format, ...);
extern u32 lbl_801A6410;
extern const f64 lbl_1_rodata_580;
extern const f64 lbl_1_rodata_588;
extern u32 lbl_1_bss_F5C;
extern s32 camera_get_state(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_864E8(int index);
extern u8 fn_1_86624(void);
extern void camera_set_result(s16 value);
extern void camera_set_selected_value(u8 value);
extern void fn_1_5370(s32, s16);
extern s32 fn_80008E30(u32);
extern s32 fn_1_40BB4(void);
extern void *lbl_8006D5A4(void *, void *, void *, f32);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_862A8(s16, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern u32 fn_1_20A5C(void *, void *);
extern int fn_1_4C10(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern void *fn_1_86254(int index);
extern void fn_1_6DD0(void *);
extern void fn_1_8A0C(s16 index);
extern u32 fn_1_56B8(void);
extern f32 lbl_1_rodata_4E0[];
extern f32 lbl_1_bss_1160[403];
extern u32 fn_1_A1964(u32);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u8 lbl_1_bss_17B4[12];
extern char *strcpy(char *dst, const char *src);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);
extern u32 *fn_1_1289C(u32 *);
extern f32 lbl_1_rodata_4F4[19];
extern const f64 lbl_1_rodata_548[2];
extern s32 lbl_8006D24C(f32, f32);

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 300.0f;
    s = 320.0f;
    s = 234.0f;
    s = 230.0f;
    s = 0.0f;
    s = 0.5f;
    s = 2.0f;
    s = 0.009999999776482582f;
    s = 0.019999999552965164f;
}
static const u32 fzgx_pool_table2[4] = {0x0032FFFF, 0x000000FF, 0x000000FF, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.2;
    s = 0.6000000238418579f;
    s = 62.0f;
    s = 16.0f;
    s = 0.20000000298023224f;
    s = 3.0f;
    s = 940.0f;
    s = 650.0f;
    s = 36.0f;
    d = 4503601774854144.0;
    d = 4503599627370496.0;
    s = 9350.0f;
    s = 1800.0f;
    d = 210.0;
    s = 32.0f;
    s = 484.0f;
    s = 424.0f;
    s = 588.0f;
    s = 443.0f;
    s = 480.0f;
    s = 430.0f;
}
static const u32 fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.75;
    s = 1.8249999284744263f;
}
static const u32 fzgx_pool_table6[1] = {0x9999999A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.0;
}
#pragma section code_type ".text"

typedef struct {
    f32 x, y, z;
} fn_1_103B0_LiveCamVec;

/* one keyframe endpoint: position/target pair plus fov and roll */
typedef struct {
    u32 unk_0;
    fn_1_103B0_LiveCamVec pos;
    fn_1_103B0_LiveCamVec target;
    f32 fov;
    s16 roll;
    s16 pad_22;
} LiveCamFrame;

/* lbl_1_bss_17C4.unk_0 element, 0x54 bytes */
typedef struct {
    u32 duration;
    f32 rate;
    LiveCamFrame from;
    LiveCamFrame to;
    s16 mode;
    s16 pad_52;
} LiveCamKey;

typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    s16 unk_4;
    u8 pad_6[0xE];
    s16 unk_14;
    u8 pad_16[0x6];
    fn_1_103B0_LiveCamVec pos;
    u8 pad_28[0x24];
    fn_1_103B0_LiveCamVec target;
    f32 fov;
    s16 roll;
    u8 pad_5E[0x6];
    u16 unk_64;
} LiveCamState;


void fn_1_103B0(LiveCamState *cam) {
    LiveCamKey *key;
    s32 count;
    s32 last;
    u32 raw;
    LiveCamFrame from;
    LiveCamFrame to;
    f32 t;

    raw = lbl_1_data_44F4.unk_0;
    key = &((LiveCamKey *)lbl_1_bss_17C4.unk_0)[cam->unk_4];
    if (cam->unk_0 == 3) {
        count = (s16)raw;
        if (fn_1_40BB4() == 0) {
            if ((lbl_1_bss_9F8.unk_A >> 1) & 1) {
                cam->unk_14++;
            }
            if (lbl_1_bss_9F8.unk_A & 1) {
                cam->unk_14--;
            }
            last = count - 1;
            if (cam->unk_14 > last) {
                cam->unk_14 = 0;
            }
            if (cam->unk_14 < 0) {
                cam->unk_14 = last;
            }
        }
    }
    if (cam->unk_64 != 0) {
        from = key->from;
        to = key->to;
        switch (key->mode) {
        case 0:
            t = 1.0 - (f32)cam->unk_64 / fn_80008E30(key->duration);
            lbl_8006D5A4(&from.pos, &to.pos, &cam->pos, t);
            lbl_8006D5A4(&from.target, &to.target, &cam->target, t);
            cam->fov = from.fov + (f32)(t * (to.fov - from.fov));
            cam->roll = from.roll + (s16)(t * (to.roll - from.roll));
            break;
        case 3:
            lbl_1_bss_17D0.unk_8 -= 1.0f;
            if (lbl_1_bss_17D0.unk_8 < lbl_1_bss_17D0.unk_C / 2.0f) {
                lbl_1_bss_17D0.unk_10 -= lbl_1_bss_17D0.unk_14;
            } else {
                lbl_1_bss_17D0.unk_10 += lbl_1_bss_17D0.unk_14;
            }
            t = (lbl_1_bss_17D0.unk_0 += lbl_1_bss_17D0.unk_10);
            lbl_8006D5A4(&from.pos, &to.pos, &cam->pos, t);
            lbl_8006D5A4(&from.target, &to.target, &cam->target, t);
            cam->fov = from.fov + (f32)(t * (to.fov - from.fov));
            cam->roll = from.roll + (s16)(t * (to.roll - from.roll));
            break;
        case 2:
            lbl_8006D5A4(&cam->pos, &to.pos, &cam->pos, key->rate);
            lbl_8006D5A4(&cam->target, &to.target, &cam->target, key->rate);
            cam->fov = cam->fov + (f32)(key->rate * (to.fov - cam->fov));
            cam->roll = cam->roll + (s32)(key->rate * (to.roll - cam->roll));
            break;
        }
    }
}
/* fzgx:end fn_1_103B0 */

/* fzgx:begin fn_1_107B8 */
/* one livecam_N.bin record (0x28 bytes); fn_1_F6A8 loads them to lbl_1_bss_17C4+0x4 */
typedef struct {
    u32 unk_0;
    Vec3 unk_4;
    Vec3 unk_10;
    s16 unk_1C;
    u8 pad_1E[0x2];
    f32 unk_20;
    u8 unk_24;
    u8 pad_25[0x3];
} fn_1_107B8_Record;


/* the TU's .rodata pool: 1.0f at +0x0, 0.0f at +0x14, 0.0001f at +0xB8, 200.0f at +0xBC */

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} fn_1_107B8_Obj17D0;

/* file-scope .bss objects of the retail TU this function uses, at their retail offsets, so MWCC addresses them
 * off one section base; the fzgx_pool_gap_ objects span the retail objects in between */
u8 fzgx_obj_lbl_1_bss_1148[0x14];
u8 fzgx_pool_gap_115C[0x658];
u8 fzgx_obj_lbl_1_bss_17B4;
u8 fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b1;
u8 fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b2;
u8 fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b3;
s32 lbl_1_bss_17B4__fzgx_offset_4;
s32 lbl_1_bss_17B4__fzgx_offset_8;
u8 fzgx_pool_gap_17C0[4];
u32 fzgx_obj_lbl_1_bss_17C4;
fn_1_107B8_Record *lbl_1_bss_17C4__fzgx_offset_4;  /* livecam_N.bin records */
Vec3 *lbl_1_bss_17C4__fzgx_offset_8;               /* livecam_ball_N.bin points */
fn_1_107B8_Obj17D0 fzgx_obj_lbl_1_bss_17D0;
f32 lbl_1_bss_17D0__fzgx_offset_18;
f32 lbl_1_bss_17D0__fzgx_offset_1C;

/* the retail TU's .data objects this function uses, likewise off one section base */
char fzgx_obj_lbl_1_data_43B8[12] = "OVERTAKE";
u8 fzgx_pool_gap_43C4[0xC0] = {1};
u32 fzgx_obj_lbl_1_data_4484[27] = {0x00010000};
u32 lbl_1_data_4484__fzgx_offset_6C = 1;
s32 fzgx_obj_lbl_1_data_44F4 = -1;
s32 lbl_1_data_44F4__fzgx_offset_4 = -1;  /* livecam_N.bin record count */
s32 lbl_1_data_44F4__fzgx_offset_8 = -1;  /* livecam_ball_N.bin point count */

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_bss_prime(void) {
    volatile u8 s;  /* fzgx-allow: S2 pool primer sink */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_1148;
    s = *(u8 *)&fzgx_pool_gap_115C;
    s = fzgx_obj_lbl_1_bss_17B4;
    s = *(u8 *)&fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b1;
    s = *(u8 *)&fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b2;
    s = *(u8 *)&fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b3;
    s = *(u8 *)&lbl_1_bss_17B4__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_17B4__fzgx_offset_8;
    s = *(u8 *)&fzgx_pool_gap_17C0;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_17C4;
    s = *(u8 *)&lbl_1_bss_17C4__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_17C4__fzgx_offset_8;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_17D0;
    s = *(u8 *)&lbl_1_bss_17D0__fzgx_offset_18;
    s = *(u8 *)&lbl_1_bss_17D0__fzgx_offset_1C;
    s = *(u8 *)&fzgx_obj_lbl_1_data_43B8;
    s = *(u8 *)&fzgx_pool_gap_43C4;
    s = *(u8 *)&fzgx_obj_lbl_1_data_4484;
    s = *(u8 *)&lbl_1_data_4484__fzgx_offset_6C;
    s = *(u8 *)&fzgx_obj_lbl_1_data_44F4;
    s = *(u8 *)&lbl_1_data_44F4__fzgx_offset_4;
    s = *(u8 *)&lbl_1_data_44F4__fzgx_offset_8;
}
#pragma section code_type ".text"


/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 381 disassembly lines (live_camera/fn_1_107B8.c) */
#pragma opt_common_subs off
void fn_1_107B8(fn_1_107B8_Sig_fn_1_101D0_Fn_1_101D0_State *cam) {
    f32 dz;
    const struct fn_1_107B8_lbl_1_rodata_4E0 *ro;
    fn_1_107B8_Record *rec;
    u32 nrec;
    u32 nball;
    Vec3 *ball;
    /* WARNING: compiler-diff device, not original code: one-field loop counter; a plain u32 changes 16 disassembly lines */
    struct { u32 value; } i;
    /* WARNING: compiler-diff device, not original code: one-field counter; a plain u32 changes 8 disassembly lines */
    struct { u32 value; } n;
    s32 best;
    s32 *p;
    fn_1_107B8_Record *r;
    f32 dy;
    s32 changed;
    f32 dx;
    /* WARNING: compiler-diff device, not original code: one-field flag; a plain u8 changes 16 disassembly lines */
    struct { u8 value; } none;
    f32 d;
    f32 bestd;
    Vec3 target;
    Vec3 here;
    Vec3 pos;
    s32 list[20];
    u8 mode;

    ro = &lbl_1_rodata_4E0;
    lbl_1_data_4484__fzgx_offset_6C = 1;
    r = lbl_1_bss_17C4__fzgx_offset_4;
    rec = &r[cam->unk_4];
    mode = cam->unk_0;
    if (mode == 5 || mode <= 1 || mode == 2) {
        nrec = lbl_1_data_44F4__fzgx_offset_4;
        fn_1_862D4(cam->unk_6, &here);  /* retail fetches this position and never reads it */
        nball = lbl_1_data_44F4__fzgx_offset_8;
        ball = lbl_1_bss_17C4__fzgx_offset_8;
        fn_1_862D4(cam->unk_6, &pos);
        /* the ball point nearest the followed machine */
        best = 0;
        dz = ball[0].z;
        dy = ball[0].y;
        dx = ball[0].x;
        dx -= pos.x;
        dy -= pos.y;
        dz -= pos.z;
        bestd = dx * dx;
        bestd += dy * dy;
        bestd += dz * dz;
        for (i.value = 1; i.value < nball; i.value++) {
            dz = ball[i.value].z;
            dy = ball[i.value].y;
            dx = ball[i.value].x;
            dz -= pos.z;
            dy -= pos.y;
            dx -= pos.x;
            d = dx * dx;
            d += dy * dy;
            d += dz * dz;
            if (!(bestd < d)) {
                bestd = d;
                best = i.value;
            }
        }
        changed = 0;
        if (lbl_1_bss_17B4__fzgx_offset_4 != best) {
            lbl_1_bss_17B4__fzgx_offset_4 = best;
            changed = 1;
        }
        if (changed) {
            /* pick one of the records tied to that point at random */
            n.value = 0;
            p = list;
            none.value = 1;
            for (i.value = 0; i.value < nrec; r++, i.value++) {
                if (best == r->unk_0) {
                    *p = i.value;
                    none.value = 0;
                    p++;
                    n.value++;
                }
            }
            if (none.value) {
                lbl_1_bss_17B4__fzgx_offset_8 = 0;
            } else {
                lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
                lbl_1_bss_17B4__fzgx_offset_8 = list[((lbl_801A63C0 >> 16) & 0x7FFF) % n.value];
            }
            cam->unk_18 = 1;
        }
        cam->unk_14 = lbl_1_bss_17B4__fzgx_offset_8;
        cam->unk_C |= 0x200000;
    }
    fn_1_862D4(cam->unk_6, &target);
    fn_1_862A8(cam->unk_6, (V3 *)(Vec3 *)(&cam->unk_70));
    cam->unk_1C = rec->unk_4;
    if (rec->unk_24 == 3) {
        cam->unk_4C = rec->unk_10;
    } else {
        cam->unk_4C = target;
    }
    fzgx_obj_lbl_1_bss_17B4 = rec->unk_24;
    cam->unk_5C = rec->unk_1C;
    cam->unk_58 = rec->unk_20;
    dz = cam->unk_1C.z;
    dy = cam->unk_1C.y;
    dx = cam->unk_1C.x;
    dz -= target.z;
    dy -= target.y;
    dx -= target.x;
    d = dx * dx;
    d += dy * dy;
    d += dz * dz;
    lbl_1_bss_17D0__fzgx_offset_18 = d;
    lbl_1_bss_17D0__fzgx_offset_1C = d;
    switch (rec->unk_24) {
    case 1:
    case 2:
    case 5:
        cam->unk_66 = 180;
        break;
    case 4:
        cam->unk_66 = 200;
        fzgx_obj_lbl_1_bss_17D0.unk_0 = ro->unk_14;
        fzgx_obj_lbl_1_bss_17D0.unk_4 = ro->unk_0;
        fzgx_obj_lbl_1_bss_17D0.unk_10 = ro->unk_14;
        fzgx_obj_lbl_1_bss_17D0.unk_14 = ro->unk_B8;
        fzgx_obj_lbl_1_bss_17D0.unk_C = ro->unk_BC;
        fzgx_obj_lbl_1_bss_17D0.unk_8 = ro->unk_BC;
        break;
    default:
        cam->unk_66 = 120;
        break;
    }
}

#pragma opt_common_subs reset
/* fzgx:end fn_1_107B8 */

/* fzgx:begin fn_1_10AF0 */
/* one livecam_N.bin record (0x28 bytes) */
typedef struct {
    u32 unk_0;
    Vec3 unk_4;
    Vec3 unk_10;
    s16 unk_1C;
    u8 pad_1E[0x2];
    f32 unk_20;
    u8 unk_24;
    u8 pad_25[0x3];
} LiveCamRecord;


typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
} LiveCamSway;

typedef struct {
    s16 unk_0;
    u8 pad_2[0x6A];
} LiveCamTiming;

u8 fzgx_obj_lbl_1_bss_1148[0x14];
u8 fzgx_pool_gap_115C[0x658];
u8 fzgx_obj_lbl_1_bss_17B4;
u8 fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b1;
u8 fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b2;
u8 fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b3;
s32 lbl_1_bss_17B4__fzgx_offset_4;
s32 lbl_1_bss_17B4__fzgx_offset_8;
u8 fzgx_pool_gap_17C0[4];
u32 fzgx_obj_lbl_1_bss_17C4;
LiveCamRecord *lbl_1_bss_17C4__fzgx_offset_4;
Vec3 *lbl_1_bss_17C4__fzgx_offset_8;
LiveCamSway fzgx_obj_lbl_1_bss_17D0;
f32 lbl_1_bss_17D0__fzgx_offset_18;
f32 lbl_1_bss_17D0__fzgx_offset_1C;

char fzgx_obj_lbl_1_data_43B8[12] = "OVERTAKE";
u8 fzgx_pool_gap_43C4[0xC0] = {1};
LiveCamTiming fzgx_obj_lbl_1_data_4484 = {1};
u32 lbl_1_data_4484__fzgx_offset_6C = 1;
s32 fzgx_obj_lbl_1_data_44F4 = -1;
s32 lbl_1_data_44F4__fzgx_offset_4 = -1;
s32 lbl_1_data_44F4__fzgx_offset_8 = -1;
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_prime1(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 1.0f;
}
static const u32 fn_1_10AF0_fzgx_pool_table2[5] = {0x43960000, 0x43A00000, 0x436A0000, 0x43660000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_10AF0_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_prime3(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 0.5f;
}
static const u32 fn_1_10AF0_fzgx_pool_table4[1] = {0x40000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_10AF0_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_prime5(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 0.009999999776482582f;
}
static const u32 fn_1_10AF0_fzgx_pool_table6[15] = {0x3CA3D70A, 0x0032FFFF, 0x000000FF, 0x000000FF, 0x00000000, 0x3FC99999, 0x9999999A, 0x3F19999A, 0x42780000, 0x41800000, 0x3E4CCCCD, 0x40400000, 0x446B0000, 0x44228000, 0x42100000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_10AF0_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_prime7(void) {
    volatile f64 d;  /* fzgx-allow: S2 pool primer sink */
    d = 4503601774854144.0;
}
static const u32 fn_1_10AF0_fzgx_pool_table8[22] = {0x43300000, 0x00000000, 0x46121800, 0x44E10000, 0x406A4000, 0x00000000, 0x42000000, 0x43F20000, 0x43D40000, 0x44130000, 0x43DD8000, 0x43F00000, 0x43D70000, 0x00000000, 0x3FE80000, 0x00000000, 0x3FE99999, 0x9999999A, 0x3FF00000, 0x00000000, 0x38D1B717, 0x43480000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_10AF0_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_base(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
    s = 0.009999999776482582f;
    d = 4503601774854144.0;
    s = 1.0f;
    s = 0.5f;
}
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_bss_prime(void) {
    volatile u8 s;  /* fzgx-allow: S2 pool primer sink */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_1148;
    s = *(u8 *)&fzgx_pool_gap_115C;
    s = fzgx_obj_lbl_1_bss_17B4;
    s = *(u8 *)&fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b1;
    s = *(u8 *)&fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b2;
    s = *(u8 *)&fzgx_pool_fzgx_obj_lbl_1_bss_17B4__b3;
    s = *(u8 *)&lbl_1_bss_17B4__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_17B4__fzgx_offset_8;
    s = *(u8 *)&fzgx_pool_gap_17C0;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_17C4;
    s = *(u8 *)&lbl_1_bss_17C4__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_17C4__fzgx_offset_8;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_17D0;
    s = *(u8 *)&lbl_1_bss_17D0__fzgx_offset_18;
    s = *(u8 *)&lbl_1_bss_17D0__fzgx_offset_1C;
    s = *(u8 *)&fzgx_obj_lbl_1_data_43B8;
    s = *(u8 *)&fzgx_pool_gap_43C4;
    s = *(u8 *)&fzgx_obj_lbl_1_data_4484;
    s = *(u8 *)&lbl_1_data_4484__fzgx_offset_6C;
    s = *(u8 *)&fzgx_obj_lbl_1_data_44F4;
    s = *(u8 *)&lbl_1_data_44F4__fzgx_offset_4;
    s = *(u8 *)&lbl_1_data_44F4__fzgx_offset_8;
}
#pragma section code_type ".text"


#define RAND_FLOAT() ((s32)((lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB) >> 16 & 0x7FFF) / 32767.0f)
#define CLAMP(val, min, max) ((val) < (min) ? (min) : (val) > (max) ? (max) : (val))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static const Vec3 live_camera_zero = {0.0f, 0.0f, 0.0f};

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_10AF0_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 7.0f;
    s = 32767.0f;
    d = 0.0;
    d = 0.5;
    d = 0.875;
    s = -0.125f;
    s = 30.0f;
    d = 0.02;
    d = 65.0;
    d = 0.05;
    d = 10.0;
    d = 4.0;
    s = 4.0f;
}
#pragma section code_type ".text"

void fn_1_10AF0(fn_1_10AF0_LiveCamState *cam) {
    f32 dz;
    s32 j;
    LiveCamRecord *rec;
    u32 raw;
    s32 count;
    s32 last;
    u32 nrec;
    u32 nball;
    Vec3 *ball;
    /* WARNING: compiler-diff device, not original code: one-field loop counter; a plain u32 changes 16 disassembly lines */
    struct { u32 value; } i;
    /* WARNING: compiler-diff device, not original code: one-field counter; a plain u32 changes 8 disassembly lines */
    struct { u32 value; } n;
    s32 best;
    s32 *p;
    LiveCamRecord *r;
    f32 dy;
    s32 changed;
    f32 dx;
    /* WARNING: compiler-diff device, not original code: one-field flag; a plain u8 changes 16 disassembly lines */
    struct { u8 value; } none;
    f32 d;
    f32 bestd;
    /* WARNING: compiler-diff device, not original code: one-field f32 carrier; a plain f32 changes 20 disassembly lines */
    struct { f32 value; } frames;
    u16 point;
    s32 list[20];
    Vec3 target;
    Vec3 here;
    Vec3 tmp;
    Vec3 pos3;
    Vec3 shake;
    Vec3 pos;

    raw = lbl_1_data_44F4__fzgx_offset_4;
    rec = &lbl_1_bss_17C4__fzgx_offset_4[cam->unk_4];
    fzgx_obj_lbl_1_bss_17B4 = rec->unk_24;
    switch (cam->unk_0) {
    case 3:
        count = (s16)raw;
        if (fn_1_40BB4() == 0) {
            if ((lbl_1_bss_9F8.unk_A >> 1) & 1) {
                cam->unk_14++;
            }
            if (lbl_1_bss_9F8.unk_A & 1) {
                cam->unk_14--;
            }
            last = count - 1;
            if (cam->unk_14 > last) {
                cam->unk_14 = 0;
            }
            if (cam->unk_14 < 0) {
                cam->unk_14 = last;
            }
        }
        break;
    case 1:
    case 2:
    case 5:
        if (cam->unk_66 != 0) {
            cam->unk_66 -= fzgx_obj_lbl_1_data_4484.unk_0;
            if (cam->unk_66 == 0) {
                cam->unk_C &= ~0x200000;
            }
        }
        nrec = lbl_1_data_44F4__fzgx_offset_4;
        r = lbl_1_bss_17C4__fzgx_offset_4;
        fn_1_862D4(cam->unk_6, (Vec3 *)(void *)(&here));
        nball = lbl_1_data_44F4__fzgx_offset_8;
        ball = lbl_1_bss_17C4__fzgx_offset_8;
        fn_1_862D4(cam->unk_6, (Vec3 *)(void *)(&pos));
        best = 0;
        dz = ball[0].z;
        dy = ball[0].y;
        dx = ball[0].x;
        dx -= pos.x;
        dy -= pos.y;
        dz -= pos.z;
        bestd = dx * dx;
        bestd += dy * dy;
        bestd += dz * dz;
        for (i.value = 1; i.value < nball; i.value++) {
            dz = ball[i.value].z;
            dy = ball[i.value].y;
            dx = ball[i.value].x;
            dz -= pos.z;
            dy -= pos.y;
            dx -= pos.x;
            d = dx * dx;
            d += dy * dy;
            d += dz * dz;
            if (!(bestd < d)) {
                bestd = d;
                best = i.value;
            }
        }
        changed = 0;
        if (lbl_1_bss_17B4__fzgx_offset_4 != best) {
            lbl_1_bss_17B4__fzgx_offset_4 = best;
            changed = 1;
        }
        if (changed) {
            n.value = 0;
            p = list;
            none.value = 1;
            for (i.value = 0; i.value < nrec; r++, i.value++) {
                if (best == r->unk_0) {
                    *p = i.value;
                    none.value = 0;
                    p++;
                    n.value++;
                }
            }
            if (none.value) {
                lbl_1_bss_17B4__fzgx_offset_8 = 0;
            } else {
                lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
                lbl_1_bss_17B4__fzgx_offset_8 = list[((lbl_801A63C0 >> 16) & 0x7FFF) % n.value];
            }
            cam->unk_18 = 1;
        }
        point = lbl_1_bss_17B4__fzgx_offset_8;
        if (point != cam->unk_4 && !(cam->unk_C & 0x200000)) {
            cam->unk_14 = point;
        }
        break;
    }
    fn_1_862D4(cam->unk_6, (Vec3 *)(void *)(&target));
    switch (rec->unk_24) {
    case 0:
        fn_1_8840();
        cam->unk_4C = target;
        dz = cam->unk_1C.z;
        dy = cam->unk_1C.y;
        dx = cam->unk_1C.x;
        dx -= target.x;
        dy -= target.y;
        dz -= target.z;
        d = dx * dx;
        d += dy * dy;
        d += dz * dz;
        if (d > lbl_1_bss_17D0__fzgx_offset_18) {
            cam->unk_58 = cam->unk_58 + (f64)(0.02 * (65.0 - cam->unk_58) * PPC_ABS(fzgx_obj_lbl_1_data_4484.unk_0));
        } else if (d != lbl_1_bss_17D0__fzgx_offset_18) {
            cam->unk_58 = cam->unk_58 + (f64)(0.05 * (10.0 - cam->unk_58) * PPC_ABS(fzgx_obj_lbl_1_data_4484.unk_0));
        }
        lbl_1_bss_17D0__fzgx_offset_18 = d;
        break;
    case 3:
        for (j = 0; j < fn_1_86624(); j++) {
            fn_1_862D4(j, (Vec3 *)(void *)(&pos3));
            dz = cam->unk_1C.z;
            dy = cam->unk_1C.y;
            dx = cam->unk_1C.x;
            dx -= pos3.x;
            dy -= pos3.y;
            dz -= pos3.z;
            d = dx * dx;
            d += dy * dy;
            d += dz * dz;
            d = lbl_8006D0B4(d);
            if (d < 7.0f) {
                tmp = live_camera_zero;
                tmp.x = RAND_FLOAT();
                tmp.y = RAND_FLOAT();
                tmp.z = RAND_FLOAT();
                shake = tmp;
                lbl_8006D5F0(&shake, &shake, CLAMP(0.875 + -0.125f * d, 0.0, 0.5));
                live_camera_set_shake((30.0f * (1.0f + RAND_FLOAT())), (const f32 *)(Vec3 *)(&shake));
            }
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        fn_1_8840();
        if (rec->unk_24 == 4) {
            fzgx_obj_lbl_1_bss_17D0.unk_8 -= 1.0f;
            if (fzgx_obj_lbl_1_bss_17D0.unk_8 < fzgx_obj_lbl_1_bss_17D0.unk_C / 2.0f) {
                fzgx_obj_lbl_1_bss_17D0.unk_10 -= fzgx_obj_lbl_1_bss_17D0.unk_14;
            } else {
                fzgx_obj_lbl_1_bss_17D0.unk_10 += fzgx_obj_lbl_1_bss_17D0.unk_14;
            }
            fzgx_obj_lbl_1_bss_17D0.unk_0 += fzgx_obj_lbl_1_bss_17D0.unk_10;
            lbl_8006D5A4(&rec->unk_4, &rec->unk_10, &cam->unk_1C, fzgx_obj_lbl_1_bss_17D0.unk_0);
        } else {
            frames.value = fzgx_obj_lbl_1_data_4484.unk_0;
            cam->unk_1C.x = cam->unk_1C.x + (f32)(frames.value * (0.01f * (rec->unk_10.x - cam->unk_1C.x)));
            cam->unk_1C.y = cam->unk_1C.y + (f32)(frames.value * (0.01f * (rec->unk_10.y - cam->unk_1C.y)));
            cam->unk_1C.z = cam->unk_1C.z + (f32)(frames.value * (0.01f * (rec->unk_10.z - cam->unk_1C.z)));
        }
        cam->unk_4C = target;
        dz = cam->unk_1C.z;
        dy = cam->unk_1C.y;
        dx = cam->unk_1C.x;
        dx -= target.x;
        dy -= target.y;
        dz -= target.z;
        d = dx * dx;
        d += dy * dy;
        d += dz * dz;
        lbl_1_bss_17D0__fzgx_offset_1C = MIN(lbl_1_bss_17D0__fzgx_offset_1C, d);
        if (rec->unk_24 == 5) {
            break;
        }
        if (rec->unk_24 == 1) {
            cam->unk_58 = cam->unk_58 + (f64)(0.05 * (4.0 - cam->unk_58) * PPC_ABS(fzgx_obj_lbl_1_data_4484.unk_0));
            if (cam->unk_58 <= 4.0) {
                cam->unk_58 = 4.0f;
            }
        } else if (d > lbl_1_bss_17D0__fzgx_offset_1C) {
            cam->unk_58 = cam->unk_58 + (f64)(0.05 * (65.0 - cam->unk_58) * PPC_ABS(fzgx_obj_lbl_1_data_4484.unk_0));
        } else {
            cam->unk_58 = cam->unk_58 + (f64)(0.05 * (10.0 - cam->unk_58) * PPC_ABS(fzgx_obj_lbl_1_data_4484.unk_0));
        }
        break;
    }
}
/* fzgx:end fn_1_10AF0 */

/* fzgx:begin fn_1_1138C */


/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 22 disassembly lines (live_camera/fn_1_1138C.c) */
#pragma opt_propagation off
static inline void fn_1_1138C_read_pointer(fn_1_1138C_Cam *c, Obj_1_data_4754 *base, s32 index)
{
    Obj_1_data_4754 *entry = (Obj_1_data_4754 *)((u8 *)base + (index << 4));
    c->unk_5C = entry->unk_C;
    c->unk_58 = lbl_1_rodata_608[0];
}
void fn_1_1138C(fn_1_1138C_Cam *c)
{
    V3 b;
    V3 a;
    u32 r;
    u32 state;
    /* WARNING: compiler-diff device, not original code: one-field f32 carrier; a plain f32 changes 20 disassembly lines */
    struct { f32 value; } t;

    if (c->type == 5 || c->type <= 1 || c->type == 2) {
        state = (lbl_801A63C0) * 0x676a4b6b + 0x33cb;
        lbl_801A63C0 = state;
        r = (state >> 16) & 0x7fff;
        c->unk_14 = r % 6;
        c->unk_4 = r % 6;
    }
    fn_1_8636C(c->unk_6, c->unk_7C);
    fn_1_862D4(c->unk_6, (Vec3 *)(void *)(&a));
    lbl_8006DC6C(c->unk_7C);
    {
        f32 az;
        f32 ay;
        f32 ax;
        /* Read the translation column before updating locked cache. */
        ax = a.x;
        ay = a.y;
        az = a.z;
        mathutilData->mtxA[0][3] = ax;
        mathutilData->mtxA[1][3] = ay;
        mathutilData->mtxA[2][3] = az;
    }
    lbl_8006E1B0((u8 *)&lbl_1_data_4754 + c->unk_4 * 16, c->unk_1C);
    c->unk_4C = a;
    fn_1_862A8(c->unk_6, (V3 *)(void *)(&b));
    t.value = lbl_1_data_4484.unk_0;
    c->unk_70 = c->unk_70 + (f32)(t.value * (lbl_1_rodata_604 * (b.x - c->unk_70)));
    c->unk_74 = c->unk_74 + (f32)(t.value * (lbl_1_rodata_604 * (b.y - c->unk_74)));
    c->unk_78 = c->unk_78 + (f32)(t.value * (lbl_1_rodata_604 * (b.z - c->unk_78)));
    {
        Obj_1_data_4754 *base = &lbl_1_data_4754;
        fn_1_1138C_read_pointer(c, base, c->unk_4);
    }
}
/* fzgx:end fn_1_1138C */

/* fzgx:begin fn_1_11544 */
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 89 disassembly lines (live_camera/fn_1_11544.c) */
#pragma fp_contract off





/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 50 disassembly lines (live_camera/fn_1_11544.c) */
#pragma opt_propagation off
void fn_1_11544(LiveCam *cam) {
    /* WARNING: compiler-diff device, not original code: x copy carriers; reading cam->unk_70.x directly changes 30 disassembly lines */
    f32 fzgx_live_;
    /* WARNING: compiler-diff device, not original code: x copy carriers; reading cam->unk_70.x directly changes 30 disassembly lines */
    f32 fzgx_live;
    Vec3f sp_3c;
    f32 sp_48[3][4];
    Vec3f sp_30;
    Vec3f sp_24;
    Vec3f sp_18;
    void *sp_14;
    u32 sp_10;
    f32 rate;
    f32 factor;
    /* WARNING: compiler-diff device, not original code: y/z copy carriers; reading cam->unk_70.y/z directly changes 30 disassembly lines */
    f32 fzgx_y_;
    /* WARNING: compiler-diff device, not original code: y/z copy carriers; reading cam->unk_70.y/z directly changes 30 disassembly lines */
    f32 fzgx_y;
    /* WARNING: compiler-diff device, not original code: y/z copy carriers; reading cam->unk_70.y/z directly changes 30 disassembly lines */
    f32 fzgx_z_;
    /* WARNING: compiler-diff device, not original code: y/z copy carriers; reading cam->unk_70.y/z directly changes 30 disassembly lines */
    f32 fzgx_z;
    f32 z;
    f32 y;
    f32 x;
    f32 *const lc = &mathutilData->mtxA[0][0];

    if (cam->unk_0 == 3 && fn_1_40BB4() == 0) {
        if ((lbl_1_bss_9F8.unk_A >> 1) & 1) {
            cam->unk_14++;
        }
        if (lbl_1_bss_9F8.unk_A & 1) {
            cam->unk_14--;
        }
        if (cam->unk_14 > 5) {
            cam->unk_14 = 0;
        }
        if (cam->unk_14 < 0) {
            cam->unk_14 = 5;
        }
    }

    fn_1_862D4(cam->unk_6, (Vec3 *)(void *)(&sp_3c));
    fn_1_8636C(cam->unk_6, sp_48);
    fn_1_862A8(cam->unk_6, (V3 *)(void *)(&sp_30));
    lbl_8006DC6C(sp_48);

    x = sp_3c.x;
    y = sp_3c.y;
    z = sp_3c.z;
    lc[3] = x;
    lc[7] = y;
    lc[11] = z;
    lbl_8006E1B0((u8 *)&lbl_1_data_4754 + cam->unk_4 * 16, cam->unk_1c);

    cam->unk_4c = sp_3c;


    factor = lbl_1_data_4484.unk_0;
    rate = (0.0500000007f);

    fzgx_live_ = cam->unk_70.x;
    fzgx_live = fzgx_live_;
    cam->unk_70.x += ((((sp_30.x - fzgx_live)) * ((0.0500000007f))) * factor);

    fzgx_y_ = cam->unk_70.y;
    fzgx_y = fzgx_y_;
    cam->unk_70.y += ((sp_30.y - fzgx_y) * (0.0500000007f)) * factor;

    fzgx_z_ = cam->unk_70.z;
    fzgx_z = fzgx_z_;
    cam->unk_70.z += ((sp_30.z - fzgx_z) * (0.0500000007f)) * factor;

    lbl_8006DAEC();
    sp_14 = ((void *)fn_1_20A5C( (Vec3 *)(void *)(cam->unk_1c), (f32 *)(void *)(&sp_10)));
    sp_24 = cam->unk_4c;
    fn_1_15578(cam->unk_1c, (fn_1_11544_LiveCamVec *)(void *)(&sp_24), &sp_10, &sp_18, 0x40005, &sp_14, 1, 0, 0, 0);
    lbl_8006DB30();
}


#pragma opt_propagation reset
/* fzgx:end fn_1_11544 */

/* fzgx:begin fn_1_11748 noprologue */
#include "types.h"

typedef struct {
    f32 x, y, z;
} V3;

#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table1[5] = {0x3F800000, 0x43960000, 0x43A00000, 0x436A0000, 0x43660000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 0.0f;
}
static const u32 fzgx_pool_table3[68] = {0x3F000000, 0x40000000, 0x3C23D70A, 0x3CA3D70A, 0x0032FFFF, 0x000000FF, 0x000000FF, 0x00000000, 0x3FC99999, 0x9999999A, 0x3F19999A, 0x42780000, 0x41800000, 0x3E4CCCCD, 0x40400000, 0x446B0000, 0x44228000, 0x42100000, 0x43300000, 0x80000000, 0x43300000, 0x00000000, 0x46121800, 0x44E10000, 0x406A4000, 0x00000000, 0x42000000, 0x43F20000, 0x43D40000, 0x44130000, 0x43DD8000, 0x43F00000, 0x43D70000, 0x00000000, 0x3FE80000, 0x00000000, 0x3FE99999, 0x9999999A, 0x3FF00000, 0x00000000, 0x38D1B717, 0x43480000, 0x00000000, 0x00000000, 0x00000000, 0x40E00000, 0x46FFFE00, 0x00000000, 0x00000000, 0x00000000, 0x3FE00000, 0x00000000, 0x3FEC0000, 0x00000000, 0xBE000000, 0x41F00000, 0x3F947AE1, 0x47AE147B, 0x40504000, 0x00000000, 0x3FA99999, 0x9999999A, 0x40240000, 0x00000000, 0x40100000, 0x00000000, 0x40800000, 0x3D4CCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s;  /* fzgx-allow: S2 pool primer sink */
    s = 55.0f;
}
static const u32 fzgx_pool_table5[9] = {0x00000000, 0x40310000, 0x00000000, 0xBFF00000, 0x00000000, 0x3ECCCCCD, 0x00000000, 0x3FD99999, 0x9999999A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct {
    u8 pad_0[0x1C];
    s32 unk_1C;
} Entry;

typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1C[0x18];
    V3 unk_34;
    u8 pad_40[0x18];
    f32 unk_58;
    u8 pad_5C[0xC];
    s16 unk_68;
    u8 pad_6A[4];
    s16 unk_6E;
    V3 unk_70;
    u8 unk_7C[0x40];
} Cam;

extern f32 lbl_1_bss_17F0;
extern f32 lbl_1_bss_17F4;
extern u32 lbl_801A63C0;
extern Entry lbl_1_data_47B4[];
extern void fn_1_862A8(int, V3 *);
extern void fn_1_8636C(int, void *);
extern void fn_1_862D4(int, void *);
extern void fn_1_8645C(int, void *);
extern void lbl_8006DBAC(void *);
extern void lbl_8006E1B0(void *, void *);

void fn_1_11748(Cam *c)
{
    V3 pos;
    u32 state;
    u32 r;

    if (c->unk_0 == 5 || c->unk_0 <= 1 || c->unk_0 == 2) {
        state = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        lbl_801A63C0 = state;
        r = (state >> 16) & 0x7fff;
        c->unk_14 = r % 20;
        c->unk_4 = r % 20;
    }
    c->unk_68 = 2;
    {
        V3 v = {0.0f, 0.0f, 0.0f};

        c->unk_34 = v;
    }
    c->unk_6E = 0;
    lbl_1_bss_17F0 = 0.0f;
    lbl_1_bss_17F4 = 0.0f;
    fn_1_862A8(c->unk_6, &c->unk_70);
    fn_1_8636C(c->unk_6, c->unk_7C);
    c->unk_58 = 55.0f;
    fn_1_862D4(c->unk_6, &pos);
    if (lbl_1_data_47B4[c->unk_4].unk_1C != 0) {
        fn_1_8645C(c->unk_6, c->unk_7C);
        lbl_8006DBAC(c->unk_7C);
        lbl_8006E1B0(&lbl_1_data_47B4[c->unk_4], c->unk_1C);
    }
}
/* fzgx:end fn_1_11748 */

/* fzgx:begin fn_1_1189C noprologue */
#include "types.h"

typedef struct {
    f32 x, y, z;
} LcVec;

typedef struct {
    f32 m[3][4];
} LcMtx;

typedef struct {
    u8 mode;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    LcVec unk_1C;
    u8 pad_28[0x24];
    LcVec unk_4C;
    u8 pad_58[4];
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    f32 unk_74;
    u8 pad_78[4];
    LcMtx unk_7C;
} LcState;

typedef struct {
    LcVec a;
    LcVec b;
    s16 unk_18;
    u8 pad_1A[2];
    s32 unk_1C;
} LcEntry;

typedef struct {
    u8 pad_0[0xA];
    u16 unk_A;
} LcInput;

typedef struct {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x34];
    f32 unk_4C;
} LcPool;

extern LcPool lbl_1_rodata_4E0;
extern LcInput lbl_1_bss_9F8;
extern LcEntry lbl_1_data_47B4[];

extern s32 fn_1_40BB4(void);
extern void fn_1_862D4(int, void *);
extern void fn_1_8645C(int, void *);
extern void fn_1_8636C(int, void *);
extern u32 fn_1_20A5C(void *, void *);
extern void fn_1_15578(void *, LcVec *, void *, void *, u32, void *, u32, u32, u32, u32);
extern void lbl_8006DBAC(void *);
extern void lbl_8006DB74(LcMtx *);
extern void fn_8006FA24(LcMtx *, void *, LcMtx *, f32);
extern void lbl_8006DC6C(LcMtx *);
extern void lbl_8006E1B0(LcVec *, LcVec *);
extern void lbl_8006E1F0(f32 *, f32, f32, f32);
extern s32 lbl_8006D24C(f32, f32);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);

#include "mathutil_mtxA_set_translate.h"
void fn_1_1189C(LcState *state) {
    LcPool *pool;
    LcMtx mtx;
    LcVec pos;
    LcVec target;
    u32 buf18[3];
    u32 id;
    u32 buf10;
    f32 v;

    pool = &lbl_1_rodata_4E0;
    if (state->mode == 3 && fn_1_40BB4() == 0) {
        if ((lbl_1_bss_9F8.unk_A >> 1) & 1) {
            state->unk_14++;
        }
        if (lbl_1_bss_9F8.unk_A & 1) {
            state->unk_14--;
        }
        if (state->unk_14 > 19) {
            state->unk_14 = 0;
        }
        if (state->unk_14 < 0) {
            state->unk_14 = 19;
        }
    }
    fn_1_862D4(state->unk_6, &pos);
    if (lbl_1_data_47B4[state->unk_4].unk_1C != 0) {
        fn_1_8645C(state->unk_6, &mtx);
        lbl_8006DBAC(&mtx);
        lbl_8006DB74(&state->unk_7C);
    } else {
        fn_1_8636C(state->unk_6, &mtx);
        fn_8006FA24(&state->unk_7C, &mtx, &state->unk_7C, pool->unk_4C);
        lbl_8006DC6C(&state->unk_7C);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
    }
    lbl_8006E1B0(&lbl_1_data_47B4[state->unk_4].a, &state->unk_1C);
    lbl_8006E1B0(&lbl_1_data_47B4[state->unk_4].b, &state->unk_4C);
    v = pool->unk_14;
    lbl_8006E1F0(&state->unk_70, v, pool->unk_0, v);
    state->unk_5C = lbl_1_data_47B4[state->unk_4].unk_18 - lbl_8006D24C(state->unk_70, state->unk_74);
    lbl_8006DAEC();
    id = fn_1_20A5C(&state->unk_1C, &buf10);
    target = state->unk_4C;
    fn_1_15578(&state->unk_1C, &target, &buf10, buf18, 0x40005, &id, 1, 0, 0, 0);
    lbl_8006DB30();
}
/* fzgx:end fn_1_1189C */

/* fzgx:begin fn_1_11ABC */
typedef struct {
    Vec3 v;              /* 0x00 */
    u8 pad_C[0x14];
} CameraData;            /* 32 bytes */



void fn_1_11ABC(fn_1_11ABC_LiveCamera *camera) {
    Vec3 first;
    Vec3 second;
    u8 mode = camera->unk_0;

    if (mode == 5 || mode <= 1 || mode == 2) {
        u32 value;
        u32 next = lbl_801A63C0 * 0x676A4B6Bu + 0x33CB;
        s16 result;

        value = (next << 1) >> 17;
        result = (value % 9);
        lbl_801A63C0 = next;
        camera->unk_14 = result;
        camera->unk_4 = result;
    }

    fn_1_862D4(camera->unk_6, (Vec3 *)(void *)(&first));
    fn_1_8636C(camera->unk_6, &camera->unk_7C);
    fn_1_862A8(camera->unk_6, (V3 *)(void *)(&camera->unk_70));

    camera->unk_34 = lbl_1_data_4AA0[camera->unk_4].unk_0;

    mathutil_mtxA_set_translate(&first);

    lbl_8006DC6C(&camera->unk_7C);
    lbl_8006E1B0(&camera->unk_34, &camera->unk_1C);
    fn_8006E2B0(&camera->unk_70, &second);

    camera->unk_4C = first;
    camera->unk_5C = (s16)-lbl_8006D24C(second.x, second.y);
    camera->unk_58 = 55.0f;
}
/* fzgx:end fn_1_11ABC */

/* fzgx:begin fn_1_11C08 */

/* local view of the live camera record, fields as this function uses them */


/* fp_contract off: retail keeps each product separate (fmuls; fadds). opt_propagation off, with the x/y/z
 * temporaries for the locked-cache stores, gives retail's register colouring (as in fn_1_11544) */
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 200 disassembly lines (live_camera/fn_1_11C08.c) */
#pragma fp_contract off

/* moves dst toward src by rate * f of the difference, per component */
static inline void fn_1_11C08_follow(fn_1_11C08_Vec *dst, f32 *src, f32 rate, f32 f) {
    dst->x = dst->x + f * (rate * (src[0] - dst->x));
    dst->y = dst->y + f * (rate * (src[1] - dst->y));
    dst->z = dst->z + f * (rate * (src[2] - dst->z));
}

void fn_1_11C08(fn_1_11C08_Camera *cam) {
    f32 mtx[3][4];
    fn_1_11C08_Vec pos;
    fn_1_11C08_Vec up;
    fn_1_11C08_Vec target;
    fn_1_11C08_Vec hit;
    u32 id;
    u32 buf;

    if (cam->unk_0 == 3 && fn_1_40BB4() == 0) {
        if ((lbl_1_bss_9F8.unk_A >> 1) & 1) {
            cam->unk_14++;
        }
        if (lbl_1_bss_9F8.unk_A & 1) {
            cam->unk_14--;
        }
        if (cam->unk_14 > 8) {
            cam->unk_14 = 0;
        }
        if (cam->unk_14 < 0) {
            cam->unk_14 = 8;
        }
    }

    fn_1_8636C(cam->unk_6, mtx);
    fn_1_11C08_follow(&cam->unk_34, &lbl_1_data_4AA0[cam->unk_4].unk_C, lbl_1_data_4AA0[cam->unk_4].unk_18,
                      lbl_1_data_4484.unk_0);
    fn_1_862D4(cam->unk_6, (Vec3 *)(void *)(&pos));
    lbl_8006DC6C(mtx);
    mathutil_mtxA_set_translate((Vec3 *)&pos);
    lbl_8006E1B0(&cam->unk_34, &cam->unk_1C);
    cam->unk_4C = pos;
    fn_1_862A8(cam->unk_6, (V3 *)(void *)(&up));
    fn_1_11C08_follow(&cam->unk_70, &up.x, 0.05f, lbl_1_data_4484.unk_0);
    lbl_8006DAEC();
    id = ((u32)fn_1_20A5C( (Vec3 *)(fn_1_11C08_Vec *)(&cam->unk_1C), (f32 *)(u32 *)(&buf)));
    target = cam->unk_4C;
    fn_1_15578( (void *)(fn_1_11C08_Vec *)(&cam->unk_1C), (fn_1_11544_LiveCamVec *)(fn_1_11C08_Vec *)(&target), (void *)(u32 *)(&buf), (void *)(fn_1_11C08_Vec *)(&hit), 0x40005, (void *)(u32 *)(&id), 1, 0, 0, 0);
    lbl_8006DB30();
}
#pragma fp_contract reset
/* fzgx:end fn_1_11C08 */

/* fzgx:begin fn_1_11E98 */
#ifndef REL_MAIN_REL_LIVE_CAMERA_H
#define REL_MAIN_REL_LIVE_CAMERA_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H

#endif  // REL_MAIN_REL_GLOBALS_H

// lbl_1_bss_17F8: .bss size 0x8, 2 refs from live_camera.c

// (((u8 *)&lbl_1_data_4440)): .data size 0x44, 2 refs from live_camera.c (own data block)

#endif  // REL_MAIN_REL_LIVE_CAMERA_H

/* end rel/main_rel/live_camera.h */



typedef void (*Cam11E98Handler)(Cam11E98 *, void *);


static inline f32 fn_1_11E98_dist2(Cam11E98Vec *a, Cam11E98Vec *b) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    x -= b->x;
    y -= b->y;
    z -= b->z;
    x *= x;
    x += y * y;
    x += z * z;
    return x;
}

// Write a translation into the current (locked-cache) matrix.

// Pick the camera point nearest to the current target point and aim the camera from it.
void fn_1_11E98(Cam11E98 *cam) {
    u8 mtx[0x30];
    Cam11E98Vec target;
    Cam11E98Vec point;
    Cam11E98Vec up;
    f32 best;
    f32 dist;
    f32 dx, dy, dz;
    u32 i;

    if ((s8)fn_1_86624() == 1) {
        fn_1_FCB0(cam);
    }
    if (cam->state == 5 || cam->state <= 1 || cam->state == 2) {
        lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
        cam->unk_4 = cam->unk_14 = (s32)((lbl_801A63C0 >> 16) & 0x7FFF) % 2;
    }
    fn_1_862D4(cam->unk_6, (Vec3 *)(void *)(&target));
    if (cam->unk_6 == (s32)lbl_1_bss_17F8) {
        lbl_1_bss_17F8 = (s32)(lbl_1_bss_17F8 + 1) % (s8)fn_1_86624();
    }
    fn_1_862D4(lbl_1_bss_17F8, (Vec3 *)(void *)(&point));
    best = fn_1_11E98_dist2(&point, &target);
    for (i = 0; i < (s8)fn_1_86624(); i++) {
        if (i != cam->unk_6) {
            fn_1_862D4(i, (Vec3 *)(void *)(&point));
            dist = fn_1_11E98_dist2(&point, &target);
            if (!(best < dist)) {
                best = dist;
                lbl_1_bss_17F8 = i;
            }
        }
    }
    if (best > 5000.0f) {
        cam->unk_12 = 0;
        cam->unk_18 = 1;
        ((Cam11E98Handler *)(((u8 *)&lbl_1_data_4440)))[cam->unk_12](cam, (((u8 *)&lbl_1_data_4440)));
        return;
    }
    fn_1_8636C(lbl_1_bss_17F8, mtx);
    lbl_8006DD14(mtx, cam->unk_7C);
    fn_1_862D4(lbl_1_bss_17F8, (Vec3 *)(void *)(&point));
    lbl_8006DC6C(mtx);
    mathutil_mtxA_set_translate((Vec3 *)&point);
    up = lbl_1_rodata_63C;
    lbl_8006E1B0( (void *)(Cam11E98Vec *)(&up), (void *)(Cam11E98Vec *)(&cam->pos));
    cam->unk_4C = target;
}
/* fzgx:end fn_1_11E98 */

/* fzgx:begin fn_1_1212C */
/* Primes the TU's shared literal pool ((((f32 *)&lbl_1_rodata_4E0))) up to this function's own literals. */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 300.0f;
    s = 320.0f;
    s = 234.0f;
    s = 230.0f;
    s = 0.0f;
    s = 0.5f;
    s = 2.0f;
    s = 0.009999999776482582f;
    s = 0.019999999552965164f;
}
static const u32 fn_1_1212C_fzgx_pool_table2[4] = {0x0032FFFF, 0x000000FF, 0x000000FF, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_1212C_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.2;
    s = 0.6000000238418579f;
    s = 62.0f;
    s = 16.0f;
    s = 0.20000000298023224f;
    s = 3.0f;
    s = 940.0f;
    s = 650.0f;
    s = 36.0f;
    d = 4503601774854144.0;
    d = 4503599627370496.0;
    s = 9350.0f;
    s = 1800.0f;
    d = 210.0;
    s = 32.0f;
    s = 484.0f;
    s = 424.0f;
    s = 588.0f;
    s = 443.0f;
    s = 480.0f;
    s = 430.0f;
}
static const u32 fn_1_1212C_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_1212C_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.75;
    d = 0.8;
    d = 1.0;
}
static const u32 fn_1_1212C_fzgx_pool_table6[7] = {0x38D1B717, 0x43480000, 0x00000000, 0x00000000, 0x00000000, 0x40E00000, 0x46FFFE00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_1212C_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.0;
    d = 0.5;
}
static const u32 fn_1_1212C_fzgx_pool_table8[16] = {0x3FEC0000, 0x00000000, 0xBE000000, 0x41F00000, 0x3F947AE1, 0x47AE147B, 0x40504000, 0x00000000, 0x3FA99999, 0x9999999A, 0x40240000, 0x00000000, 0x40100000, 0x00000000, 0x40800000, 0x3D4CCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_1212C_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_1212C_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 55.0f;
}
static const u32 fzgx_pool_table10[15] = {0x00000000, 0x40310000, 0x00000000, 0xBFF00000, 0x00000000, 0x3ECCCCCD, 0x00000000, 0x3FD99999, 0x9999999A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3FC00000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5000.0f;
}
#pragma section code_type ".text"





/* Squared distance between two points. */
static inline f32 Lc1212C_Dist2(Lc1212CVec *a, Lc1212CVec *b) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    x -= b->x;
    y -= b->y;
    z -= b->z;
    {
        f32 d = x * x;
        d += y * y;
        d += z * z;
        return d;
    }
}

/* Move dst a frame-scaled step toward src. */
static inline void Lc1212C_Follow(Lc1212CVec *dst, Lc1212CVec *src, f32 rate) {
    dst->x = dst->x + (f32)(rate * (0.01f * (src->x - dst->x)));
    dst->y = dst->y + (f32)(rate * (0.01f * (src->y - dst->y)));
    dst->z = dst->z + (f32)(rate * (0.01f * (src->z - dst->z)));
}

/* The point to track, falling back to the camera's own look-at point. */
static inline Lc1212CVec Lc1212C_Pick(Lc1212C *cam, Lc1212CVec *p) {
    Lc1212CVec v;

    if (p == NULL) {
        v = cam->unk_4C;
    } else {
        v = *p;
    }
    return v;
}

void fn_1_1212C(Lc1212C *cam) {
    u8 mtx[0x30];
    Lc1212CVec eye;
    Lc1212CVec pt;
    Lc1212CVec at;
    Lc1212CVec up;
    Lc1212CVec a;
    Lc1212CVec b;
    Lc1212CVec pos;
    Lc1212CVec out;
    s16 rot[4];
    u32 handle;
    u32 info;
    Lc1212CVec *src;
    f32 dx, dy, dz;
    f32 dist;
    f32 t;
    f64 d;
    f64 h;
    f32 rate;

    fn_1_862D4(cam->unk_6, (Vec3 *)(void *)(&eye));
    fn_1_862D4(lbl_1_bss_17F8, (Vec3 *)(void *)(&pt));
    fn_1_8636C(lbl_1_bss_17F8, mtx);
    dist = Lc1212C_Dist2(&eye, &pt);
    fn_8006FA24(cam->mtx, mtx, cam->mtx, 0.2f);

    switch (cam->state) {
    case 3:
        if (cam->state == 3 && fn_1_40BB4() == 0) {
            if ((lbl_1_bss_9F8.unk_A >> 1) & 1) {
                cam->unk_14++;
            }
            if (lbl_1_bss_9F8.unk_A & 1) {
                cam->unk_14--;
            }
            if (cam->unk_14 > 1) {
                cam->unk_14 = 0;
            }
            if (cam->unk_14 < 0) {
                cam->unk_14 = 1;
            }
        }
        if (dist > 5000.0f) {
            cam->unk_12 = 0;
            cam->unk_18 = 1;
        }
        break;
    case 0:
    case 1:
    case 2:
    case 5:
        if (dist > 20000.0f) {
            cam->unk_12 = 2;
            cam->unk_18 = 1;
        }
        break;
    case 4:
    case 6:
        break;
    }

    switch (cam->unk_4) {
    case 0:
        mathutil_mtxA_set_translate((Vec3 *)&pt);
        lbl_8006DC6C(mtx);
        {
            Lc1212CVec v = {0.0f, 2.5f, 5.0f};
            up = v;
        }
        lbl_8006E1B0( (void *)(Lc1212CVec *)(&up), (void *)(Lc1212CVec *)(&cam->pos));
        cam->fov = 45.0f;
        break;
    case 1:
    case 3:
    case 4:
        mathutil_mtxA_set_translate((Vec3 *)&pt);
        lbl_8006DC6C(mtx);
        fn_8006ED0C( (Vec3 *)(Lc1212CVec *)(&pt), (Vec3 *)(Lc1212CVec *)(&eye), rot);
        mathutil_mtxA_rotate_y(rot[1]);
        mathutil_mtxA_rotate_x(rot[0]);
        t = (dist / 1000.0 < 0.0) ? 0.0 : ((dist / 1000.0 > 1.0) ? 1.0 : dist / 1000.0);
        {
            Lc1212CVec v = {0.0f, 0.0f, -3.0f};
            a = v;
        }
        a.y = 2.5 + t;
        up = a;
        if (cam->unk_4 == 3) {
            Lc1212CVec v = {0.0f, 0.0f, 0.0f};
            b = v;
            h = t / 2.0;
            b.y = h - 0.3;
            b.z = 2.0 + t;
            up = b;
        }
        if (cam->unk_4 == 4) {
            Lc1212CVec v = {0.0f, -0.3f, 1.0f};
            up = v;
        }
        lbl_8006E1B0( (void *)(Lc1212CVec *)(&up), (void *)(Lc1212CVec *)(&cam->pos));
        cam->fov = 55.0f;
        break;
    default:
        lbl_8006D7DC(&pt);
        cam->pos = pt;
        cam->fov = 55.0f;
        break;
    }

    cam->unk_4C = eye;
    fn_1_862A8(lbl_1_bss_17F8, (V3 *)(void *)(&at));
    Lc1212C_Follow(&cam->target, &at, lbl_1_data_4484.unk_0);
    cam->unk_5C = -lbl_8006D24C(cam->target.x, cam->target.y);
    lbl_8006DAEC();
    handle = ((u32)fn_1_20A5C( (Vec3 *)(void *)(&cam->pos), (f32 *)(void *)(&info)));
    pos = Lc1212C_Pick(cam, &pt);
    fn_1_15578(&cam->pos, (fn_1_11544_LiveCamVec *)(Lc1212CVec *)(&pos), &info, &out, 0x40005, &handle, 1, 0, 0, 0);
    lbl_8006DB30();
}
/* fzgx:end fn_1_1212C */

/* fzgx:begin fn_1_12620 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern u32 fn_80008E30(u32);
extern u8 lbl_1_bss_17B4[12];
extern void strcpy(Obj_1_bss_3B30 *, void *);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);

extern void fn_1_6DD0(void *);
extern u32 *fn_1_1289C(u32 *);
extern s32 fn_1_4C10(void);
extern s32 fn_1_40BB4(void);
extern s32 fn_1_F2F34(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern f32 lbl_1_rodata_4E0[5];
extern f32 lbl_1_bss_1160[403];
extern void fn_1_5370(s32, s16);
extern f32 lbl_1_rodata_4F4[19];
extern const f64 lbl_1_rodata_548[2];
extern u32 lbl_801A63C0;
extern void fn_1_8636C(s16, void *);
extern void fn_1_862A8(s16, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern s32 lbl_8006D24C(f32, f32);
extern int sprintf(char *, const char *, ...);

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern u32 fn_80008E30(u32);
extern u8 lbl_1_bss_17B4[12];
extern void strcpy(Obj_1_bss_3B30 *, void *);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);

extern void fn_1_6DD0(void *);
extern u32 *fn_1_1289C(u32 *);

// Prints the live-camera status text for the current camera event.
void fn_1_12620(s32 arg0) {
    u8 *base = lbl_1_data_43B8;
    char buf[0x74];

    fn_80006E10((base + 0x280));
    if (lbl_1_bss_960 == 0xA) {
        sprintf(buf, (const char *)(base + 0x284), arg0);
        if (fn_1_465D0(buf, 1) == -1) {
            sprintf(buf, (const char *)(base + 0x2A0));
            fn_1_465D0(buf, 1);
        }
    } else if (lbl_1_bss_960 == 0xE) {
        if (lbl_1_bss_525C.unk_191 & 2) {
            switch (lbl_1_bss_525C.unk_192) {
            case 4:
                sprintf(buf, (const char *)(base + 0x2BC));
                break;
            case 3:
                sprintf(buf, (const char *)(base + 0x2D4));
                break;
            case 2:
                sprintf(buf, (const char *)(base + 0x2EC));
                break;
            default:
                sprintf(buf, (const char *)(base + 0x2EC));
                break;
            }
        } else {
            sprintf(buf, (const char *)(base + 0x304));
        }
        fn_1_465D0(buf, 1);
    } else {
        sprintf(buf, (const char *)(base + 0x324), arg0);
        if (fn_1_465D0(buf, 1) == -1) {
            sprintf(buf, (const char *)(base + 0x33C));
            fn_1_465D0(buf, 1);
        }
    }
    if (arg0 == 0x32) {
        fn_80006E10((base + 0x350));
        return;
    }
    sprintf(buf, (const char *)(base + 0x354), arg0);
    if (fn_1_465D0(buf, 1) == -1) {
        sprintf(buf, (const char *)(base + 0x364));
        fn_1_465D0(buf, 1);
    }
    sprintf(buf, (const char *)(base + 0x374), arg0);
    if (fn_1_465D0(buf, 1) == -1) {
        sprintf(buf, (const char *)(base + 0x388));
        fn_1_465D0(buf, 1);
    }
    fn_80006E10((base + 0x350));
}
/* fzgx:end fn_1_12620 */

/* fzgx:begin fn_1_12850 noprologue */
u8 fn_1_12850(void) {
    return lbl_1_bss_17B4[0];
}
/* fzgx:end fn_1_12850 */

/* fzgx:begin fn_1_12860 noprologue */
// Initializes the live-camera state before returning the active camera result.
u32 fn_1_12860(u32 arg0, u32 arg1) {
    u32 *state = (u32 *)lbl_1_bss_1800;

    state[0] = arg0;
    state[1] = arg1;
    state[2] = 0;
    return fn_1_1289C(state)[0];
}
/* fzgx:end fn_1_12860 */

/* fzgx:begin fn_1_1289C noprologue */
#include "ppc_intrinsics.h"
typedef struct LiveCameraLzssArgs {
    u8 *src;
    u8 *dst;
    void (*callback)(u32 size);
} LiveCameraLzssArgs;

u32 *fn_1_1289C(u32 *raw_args) {
    u8 c;
    s32 k;
    u32 size;
    s32 r;
    void (*callback)(u32 size);
    u8 *p;
    u8 *dst;
    u8 *out;
    s32 j;
    u8 text_buf[4096 + 18 - 1];
    s32 i;
    u32 flags;
    u32 end;
    u8 *src;
    LiveCameraLzssArgs *args = (LiveCameraLzssArgs *)raw_args;

    src = args->src;
    callback = args->callback;
    out = args->dst;
    end = PPC_LWBRX(src, 0) + 8;
    size = PPC_LWBRX(src, 4);
    if (end == 0 || size == 0) {
        return NULL;
    }
    p = src + 8;
    dst = out;
    for (i = 0; i < 4096 - 18; i++) {
        text_buf[i] = 0;
    }
    r = 4096 - 18;
    flags = 0;
    for (;;) {
        if (((flags >>= 1) & 0x100) == 0) {
            if (p - src >= end) {
                break;
            }
            flags = *p++ | 0xFF00;
        }
        if (flags & 1) {
            if (p - src >= end) {
                break;
            }
            c = *p++;
            *dst++ = c;
            text_buf[r++] = c;
            r &= 4096 - 1;
        } else {
            if (p - src >= end) {
                break;
            }
            i = p[0];
            if (p + 1 - src >= end) {
                break;
            }
            j = p[1];
            p += 2;
            i |= (j & 0xF0) << 4;
            j = (j & 0x0F) + 2;
            for (k = 0; k <= j; k++) {
                c = text_buf[(i + k) & (4096 - 1)];
                *dst++ = c;
                text_buf[r++] = c;
                r &= 4096 - 1;
            }
        }
    }
    if (callback != NULL) {
        callback(size);
    }
    /* Retail returns this stack-slot address; fn_1_12860 immediately reads it.
     * Preserve the original lifetime bug rather than inventing static storage. */
    return &size;
}
/* fzgx:end fn_1_1289C */

/* fzgx:begin fn_1_12B88 noprologue */
#include "ppc_intrinsics.h"
#include "rel/main_rel/live_camera.h"
#include "rel/main_rel/live_camera.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"
/* begin game/main_rel/live_camera_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
#define GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

// Types (and the externs that name them) of live_camera.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


struct fn_1_E174_lbl_1_rodata_4E0 {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x4];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
};

/* begin game/main_rel/adxt_stop_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#define GAME_MAIN_REL_ADXT_STOP_TYPES_H

// The ADXT handle layout recovered from ADXT_Stop's accesses (signature types), shared by game.c and
// live_camera.c, which carried identical copies. Hand-owned (librarian).


typedef struct Sig_ADXT_Stop_AdxSjdHandle Sig_ADXT_Stop_AdxSjdHandle;
typedef struct Sig_ADXT_Stop_ADXStream Sig_ADXT_Stop_ADXStream;
typedef struct Sig_ADXT_Stop_AXRNAHandle Sig_ADXT_Stop_AXRNAHandle;

typedef struct Sig_ADXT_Stop_SJCK {
    unsigned char *data;
    int len;
} Sig_ADXT_Stop_SJCK;

typedef void (*Sig_ADXT_Stop_SJErrorCallback)(void *object, int error);
typedef struct Sig_ADXT_Stop_SJInterface Sig_ADXT_Stop_SJInterface;
typedef struct Sig_ADXT_Stop_SJ Sig_ADXT_Stop_SJ;

struct Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(Sig_ADXT_Stop_SJ *sj);
    void (*reset)(Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int max_size, Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};

struct Sig_ADXT_Stop_SJ {
    const Sig_ADXT_Stop_SJInterface *interface;
};

typedef struct Sig_ADXT_Stop_ADX_AMP Sig_ADXT_Stop_ADX_AMP;
typedef struct Sig_ADXT_Stop_LSCObject Sig_ADXT_Stop_LSCObject;

typedef struct Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    Sig_ADXT_Stop_SJ *stream_sj;
    Sig_ADXT_Stop_SJ *input_sj;
    Sig_ADXT_Stop_SJ *output_sj[2];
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
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    Sig_ADXT_Stop_SJ *amplifier_input[2];
    Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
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
} Sig_ADXT_Stop_ADXTHandle;

#endif  // GAME_MAIN_REL_ADXT_STOP_TYPES_H

/* end game/main_rel/adxt_stop_types.h */

#include "game/vec3.h"

typedef struct {
    u32 flags;
    s32 unk_4;
    u32 unk_8;
    u32 unk_C;
} Sig_fn_1_45730_LoadEntry;

typedef struct {
    u32 unk_0;
    u8 pad_4[0x48];
    Sig_fn_1_45730_LoadEntry entry;
} Sig_fn_1_45730_LoadResult;

typedef struct {
    u8 unk_0;
    u8 pad_1;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u16 unk_8;
    u8 pad_A[0x2];
    u32 unk_C;
    u16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} Sig_fn_1_101D0_Fn_1_101D0_State;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_11544_LiveCamVec;

typedef struct {
    f32 m[3][4];
} LiveCamMtx;

extern u32 fn_1_A1588(Sig_ADXT_Stop_ADXTHandle *, u32);
extern int fn_1_45730(char *, Sig_fn_1_45730_LoadResult *);
extern u32 fn_1_45B2C(Sig_fn_1_45730_LoadResult *);
extern void fn_1_458A0(Sig_fn_1_45730_LoadResult *, void *, u32, u32);
extern void fn_1_45850(Sig_fn_1_45730_LoadResult *);
extern u32 fn_1_107B8(Sig_fn_1_101D0_Fn_1_101D0_State *);
extern void fn_1_862D4(s16, Vec3 *);
extern void fn_1_15578(void *, fn_1_11544_LiveCamVec *, void *, void *, u32, void *, u32, u32, u32, u32);
extern void fn_8006E2B0(void *, Vec3 *);

#endif  // GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

/* end game/main_rel/live_camera_types.h */

extern u8 fn_1_1350C(Sig_fn_1_45730_LoadResult *, u8 *);


// Loads an LZSS-compressed file (Okumura layout: N = 4096 ring window, F = 18,
// start position N - F): an 8-byte header (compressed size, decompressed size)
// followed by flag-byte coded literals and 12/4-bit back references.
// Returns the decompressed size, or 0 on failure.
u32 fn_1_12B88(char *path, u8 *out, u8 *ctx) {
    Sig_fn_1_45730_LoadResult file;
    u32 hdr[2];
    u8 window[0x1000 + 18 - 1];
    u32 offset;
    u32 r;
    u32 pos;
    u8 *dst;
    u32 flags;
    u32 end;
    u32 size;
    int len;
    int k;
    s32 i;
    int n = 0x1000 - 18;
    u8 c;

    lbl_1_bss_3B28 = 0;
    lbl_1_bss_3B2C = 0;
    if (fn_1_45730(path, &file) == 0) {
        return 0;
    }
    // Header words are stored big-endian in the stream and read back little-endian.
    hdr[0] = fn_1_1350C(&file, ctx) << 24;
    hdr[0] |= fn_1_1350C(&file, ctx) << 16;
    hdr[0] |= fn_1_1350C(&file, ctx) << 8;
    hdr[0] |= fn_1_1350C(&file, ctx);
    hdr[1] = fn_1_1350C(&file, ctx) << 24;
    hdr[1] |= fn_1_1350C(&file, ctx) << 16;
    hdr[1] |= fn_1_1350C(&file, ctx) << 8;
    hdr[1] |= fn_1_1350C(&file, ctx);
    end = PPC_LWBRX(hdr, 0) + 8;
    size = PPC_LWBRX(hdr, 4);
    if (end == 0 || size == 0) {
        return 0;
    }
    dst = out;
    pos = 8;
    for (i = 0; i < n; i++) {
        window[i] = 0;
    }
    r = n;
    flags = 0;
    for (;;) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            if (pos >= end) {
                break;
            }
            flags = fn_1_1350C(&file, ctx) | 0xFF00;
            pos++;
        }
        if (flags & 1) {
            if (pos >= end) {
                break;
            }
            c = fn_1_1350C(&file, ctx);
            *dst++ = c;
            pos++;
            window[r++] = c;
            r &= 0xFFF;
        } else {
            if (pos >= end) {
                break;
            }
            offset = fn_1_1350C(&file, ctx);
            if (pos + 1 >= end) {
                break;
            }
            c = fn_1_1350C(&file, ctx);
            offset |= (c & 0xF0) << 4;
            len = (c & 0x0F) + 2;
            pos += 2;
            for (k = 0; k <= len; k++) {
                c = window[(offset + k) & 0xFFF];
                *dst++ = c;
                window[r++] = c;
                r &= 0xFFF;
            }
        }
    }
    fn_1_45850(&file);
    return size;
}
/* fzgx:end fn_1_12B88 */

/* fzgx:begin fn_1_12F78 noprologue */
u32 fn_1_12F78(void *arg0, u32 arg1) {
    strcpy(&lbl_1_bss_3B30, arg0);
    lbl_1_bss_3B30.unk_80 = arg1;
    lbl_1_bss_3B30.unk_84 = 0;
    return *fn_1_1304C(&lbl_1_bss_3B30, 0);
}
/* fzgx:end fn_1_12F78 */

/* fzgx:begin fn_1_12FD4 noprologue */
/* lbl_1_bss_3B30 as this function writes it: a byte flag ahead of the request fields. */
typedef struct {
    u8 unk_0;
    u8 pad_1[0x7F];
    u32 unk_80;
    u32 unk_84;
    u8 pad_88[0x4];
} LiveCameraRequest;

extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);

u32 fn_1_12FD4(u32 arg0, u32 arg1, u32 arg2) {
    u32 *t0;
    /* Publish the cleared header before updating the request fields. */
    /* WARNING: compiler-diff device, not original code: volatile request pointer; a plain pointer changes 45 disassembly lines */
    volatile LiveCameraRequest *obj = (LiveCameraRequest *)&lbl_1_bss_3B30;
    obj->unk_0 = 0;
    obj->unk_80 = arg1;
    obj->unk_84 = 0;
    t0 = fn_1_1304C(&lbl_1_bss_3B30, arg0);
    return *t0;
}
/* fzgx:end fn_1_12FD4 */

/* fzgx:begin fn_1_13018 noprologue */
u32 fn_1_13018(void) {
    fn_8000659C();
    return OSIsThreadTerminated(lbl_1_bss_1810) == 0;
}
/* fzgx:end fn_1_13018 */
