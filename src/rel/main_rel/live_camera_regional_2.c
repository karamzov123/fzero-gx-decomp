/* Previously matched Japan/PAL units of live_camera.c, retained until that TU matches those releases as one unit. */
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
extern u32 fn_1_56B8(void);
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
extern u32 fn_1_A1588(void *h, u32 track);
extern u32 fn_1_A1964(u32 arg);
extern u32 fn_1_A1CE8(u32 arg0);
extern s32 fn_1_F2F34(void);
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
extern s32 fn_1_458A0(Sig_fn_1_45730_LoadResult *, void *, s32, u32);
extern void fn_1_45850(Sig_fn_1_45730_LoadResult *);
extern void fn_1_107B8(fn_1_107B8_Sig_fn_1_101D0_Fn_1_101D0_State *cam);
extern void fn_1_862D4(int index, void *out);
extern void fn_1_15578(void *, void *, void *, void *, u32, void *, u32, u32, u32, u32);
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
extern u32 fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern u32 lbl_1_bss_F5C;
extern const f64 lbl_1_rodata_580;
extern const f64 lbl_1_rodata_588;
extern const f64 lbl_1_rodata_558[5];
extern s32 fn_80008E30(u32);
extern u32 lbl_801A63C0;
extern void fn_1_5370(s32 arg0, s16 arg1);
extern void *lbl_8006D5A4(void *a, void *b, void *out, f32 t);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_862A8(int index, void *out);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern s32 fn_1_20A5C(void *pos, void *out_t);
extern s32 fn_1_4C10(void);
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
extern Cam11E98Vec live_camera_up;
extern void fn_8006ED0C(Vec3 *arg0, Vec3 *arg1, s16 *arg2);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void lbl_8006D7DC(Lc1212CVec *);
extern u8 fn_1_1350C(void *arg0, u8 *arg1);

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
    u8 v0;
    f64 v1;
    u32 v3;
    s16 v9;
    s16 v29;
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
                    arg0->unk_6++;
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
void fn_1_10138() {
    Obj_1_bss_17C4_At0 *obj;
    u32 i;
    u32 count;

    lbl_1_bss_17B0 = 0;
    count = lbl_1_data_44F4;
    obj = lbl_1_bss_17C4;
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

    count = lbl_1_data_44F4;
    base = lbl_1_bss_17C4;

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

    e = &lbl_1_bss_17C4[arg->unk_4];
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
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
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

extern u32 fn_1_A1588(void *h, u32 track);
extern int fn_1_45730(char *, Sig_fn_1_45730_LoadResult *);
extern u32 fn_1_45B2C(Sig_fn_1_45730_LoadResult *);
extern s32 fn_1_458A0(Sig_fn_1_45730_LoadResult *, void *, s32, u32);
extern void fn_1_45850(Sig_fn_1_45730_LoadResult *);
extern u32 fn_1_107B8(Sig_fn_1_101D0_Fn_1_101D0_State *);
extern void fn_1_862D4(int index, void *out);
extern void fn_1_15578(void *, void *, void *, void *, u32, void *, u32, u32, u32, u32);
extern void fn_8006E2B0(void *, Vec3 *);

#endif  // GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

/* end game/main_rel/live_camera_types.h */

extern s16 fn_1_7B054(void);
extern void fn_1_10138();
extern void fn_1_8840(void);
extern u32 fn_1_A1CE8(u32 arg0);
extern s32 fn_1_F2F34(void);
extern u8 fn_1_3F1F8(void);
extern u32 fn_1_4630();
extern void fn_80006E10(const char *path);
extern int sprintf(char *s, const char *format, ...);
extern u32 lbl_801A6410;
extern const f64 lbl_1_rodata_580;
extern const f64 lbl_1_rodata_588;
extern u32 lbl_1_bss_F5C;
extern s32 camera_get_state(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_864E8(int index);
extern s8 fn_1_86624(void);
extern void camera_set_result(s16 value);
extern void camera_set_selected_value(u8 value);
extern void fn_1_5370(s32 arg0, s16 arg1);
extern s32 fn_80008E30(u32);
extern s32 fn_1_40BB4(void);
extern void *lbl_8006D5A4(void *a, void *b, void *out, f32 t);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_862A8(int index, void *out);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern s32 fn_1_20A5C(void *pos, void *out_t);
extern s32 fn_1_4C10(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern void *fn_1_86254(int index);
extern void fn_1_6DD0(u8 index);
extern void fn_1_8A0C(s16 index);
extern u32 fn_1_56B8(void);
extern f32 lbl_1_rodata_4E0[];
extern f32 lbl_1_bss_1160[403];
extern u32 fn_1_A1964(u32 arg);
extern void fn_1_A2D84(u32 arg0);
extern u32 fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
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

/* lbl_1_bss_17C4 element, 0x54 bytes */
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

    raw = lbl_1_data_44F4;
    key = &((LiveCamKey *)lbl_1_bss_17C4)[cam->unk_4];
    if (cam->unk_0 == 3) {
        count = (s16)raw;
        if (fn_1_40BB4() == 0) {
            if ((lbl_1_bss_9F8[0].pressed.analog >> 1) & 1) {
                cam->unk_14++;
            }
            if (lbl_1_bss_9F8[0].pressed.analog & 1) {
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
extern void fn_1_862A8(int index, void *out);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_862D4(int index, void *out);
extern void fn_1_8645C(int index, void *arg);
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

/* fzgx:begin fn_1_1212C */
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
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
            if ((lbl_1_bss_9F8[0].pressed.analog >> 1) & 1) {
                cam->unk_14++;
            }
            if (lbl_1_bss_9F8[0].pressed.analog & 1) {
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
    Lc1212C_Follow(&cam->target, &at, lbl_1_data_4484);
    cam->unk_5C = -lbl_8006D24C(cam->target.x, cam->target.y);
    lbl_8006DAEC();
    handle = ((u32)fn_1_20A5C( (Vec3 *)(void *)(&cam->pos), (f32 *)(void *)(&info)));
    pos = Lc1212C_Pick(cam, &pt);
    fn_1_15578(&cam->pos, (fn_1_11544_LiveCamVec *)(Lc1212CVec *)(&pos), &info, &out, 0x40005, &handle, 1, 0, 0, 0);
    lbl_8006DB30();
}
/* fzgx:end fn_1_1212C */
