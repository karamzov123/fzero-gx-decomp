#include "types.h"
#include "msl/string.h"
#include "sofdec/sfd_tim.h"
#include "sofdec/sfd_mpv_tables.h"
extern int SFTIM_GetTime(void *handle, int *value, int *scale);

typedef struct SfdMpvTimeCodeSnapshot {
    int valid;
    SfdTimeCode timecode;
    int value;
    int scale;
} SfdMpvTimeCodeSnapshot;

typedef struct MPVMCContext MPVMCContext;
typedef struct SfdAudioOutputCallbacks SfdAudioOutputCallbacks;
typedef struct SfdSeeWork SfdSeeWork;
typedef struct SfdVideoFrameState SfdVideoFrameState;
typedef struct fn_12_26C0C_SfdHandle fn_12_26C0C_SfdHandle;
typedef struct fn_12_27C58_SJ fn_12_27C58_SJ;
typedef struct fn_12_27C58_SJInterface fn_12_27C58_SJInterface;
typedef struct fn_12_27C58_SfdMpvPictureUserData fn_12_27C58_SfdMpvPictureUserData;
typedef struct fn_12_27C58_SfdTransportSetup fn_12_27C58_SfdTransportSetup;
#include "sofdec/sj.h"
extern void (*const lbl_12_rodata_A18[14])(void);


typedef struct SfdCreateConfig {
    union {
        unsigned char padding_extent[68];
        struct {
            unsigned char padding_video_output_format[56];
            int video_output_format;
        } view_video_output_format;
    } fields;
} SfdCreateConfig;

typedef struct fn_12_27C58_SfdTransportState {
    union {
        unsigned char padding_extent[68];
        struct {
            unsigned char padding_context[8];
            void *context;
        } view_context;
        struct {
            unsigned char padding_state[32];
            int state;
        } view_state;
    } fields;
} fn_12_27C58_SfdTransportState;

typedef struct fn_12_27C58_SfdHandle fn_12_27C58_SfdHandle;

struct fn_12_27C58_SfdHandle {
    union {
        unsigned char padding_extent[13720];
        struct {
            SfdCreateConfig create_config;
        } view_create_config;
        struct {
            unsigned char padding_transports[6816];
            fn_12_27C58_SfdTransportState transports[9];
        } view_transports;
    } fields;
};

typedef int (*SfdTransportLifecycleFn)(fn_12_27C58_SfdHandle *handle);

typedef int (*SfdTransportPauseFn)(fn_12_27C58_SfdHandle *handle, int state);

typedef int (*SfdTransportBufferFn)(fn_12_27C58_SfdHandle *handle, void *buffer);

typedef int SfdTransportValue;

typedef int (*SfdTransportTransferFn)(fn_12_27C58_SfdHandle *handle, SfdTransportValue parameter, int value);

typedef struct SfdTransportInterface SfdTransportInterface;

struct SfdTransportInterface {
    SfdTransportLifecycleFn init;
    SfdTransportLifecycleFn finish;
    SfdTransportLifecycleFn exec_server;
    SfdTransportLifecycleFn create;
    SfdTransportLifecycleFn destroy;
    SfdTransportLifecycleFn standby;
    SfdTransportLifecycleFn start;
    SfdTransportLifecycleFn stop;
    SfdTransportPauseFn pause;
    SfdTransportBufferFn get_write;
    SfdTransportTransferFn add_write;
    SfdTransportBufferFn get_read;
    SfdTransportTransferFn add_read;
    SfdTransportTransferFn seek;
};

typedef struct fn_12_298AC_SfdTransportState {
    int prepared;
    int terminated;
    void *context;
    const SfdTransportInterface *interface;
    int parameter_10;
    int parameter_14;
    int parameter_18;
    int buffer_output3;
    int state;
    unsigned char unknown_0024[0x20];
} fn_12_298AC_SfdTransportState;

typedef struct fn_12_298AC_SfdHandle fn_12_298AC_SfdHandle;

struct fn_12_298AC_SfdHandle {
    unsigned char unknown_0000[0x28];
    int ring_alignment;
    unsigned char unknown_002C[0x1AA0 - 0x2C];
    fn_12_298AC_SfdTransportState transports[9];
};

typedef struct MovieBlob {
    s32 field_0000[10];
} MovieBlob;


typedef struct fn_12_284F8_SfdPlaybackSettings {
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_C;
    int unk_10;
    int frame_rate_code;
    u8 unk_18[8];
    int unk_20;
} fn_12_284F8_SfdPlaybackSettings;

typedef struct fn_12_284F8_SfdMpvDecodeTimer {
    u8 unk_000[0x1C];
    SfdMpvTimeCodeSnapshot initial;
    SfdMpvTimeCodeSnapshot maximum;
    u8 unk_06C[0x28];
    SfdMpvTimeCodeSnapshot current;
    u8 unk_0BC[0x58];
} fn_12_284F8_SfdMpvDecodeTimer;

typedef struct fn_12_284F8_MPVPictureInfo {
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int frame_rate_code;
    int temporal_reference;
    int picture_type;
    int drop_frame_flag;
    int time_code_hours;
    int time_code_minutes;
    int time_code_seconds;
    int time_code_pictures;
    int unk_30;
} fn_12_284F8_MPVPictureInfo;

typedef struct Entry {
    int unk_0;
    int unk_4;
    int unk_8;
} Entry;

typedef struct fn_12_284F8_SfdMpvFrameWork {
    void *decoder;
    u8 unk_004[0x84];
    int unk_88;
    fn_12_284F8_MPVPictureInfo picture_info;
    u8 unk_0C0[0x1C];
    int unk_DC;
    int unk_E0;
    int unk_E4;
    int unk_E8;
    int unk_EC;
    int unk_F0;
    Entry unk_F4;
    u8 unk_100[0x7C0];
    int picture_buffer_capacity;
    void *picture_buffer;
    int picture_buffer_size;
} fn_12_284F8_SfdMpvFrameWork;

typedef struct SeekBuffer {
    u8 unk_0[0x200];
    int unk_200;
} SeekBuffer;

typedef struct SeekEntry {
    int unk_0;
    int unk_4;
    int unk_8;
    SfdMpvTimeCodeSnapshot unk_C;
    SeekBuffer unk_34;
} SeekEntry;

typedef struct SeekWork {
    u8 unk_0[0xAC4];
    SeekEntry unk_AC4;
} SeekWork;

typedef struct fn_12_284F8_SfdHandle {
    u8 unk_0000[0x90C];
    fn_12_284F8_SfdPlaybackSettings playback_settings;
    u8 unk_0930[0x390];
    fn_12_284F8_SfdMpvDecodeTimer timer_state;
    int unk_DD4;
    u8 unk_0DD8[0xD58];
    fn_12_284F8_SfdMpvFrameWork *video_work;
    int unk_1B34;
    int video_parameter;
    u8 unk_1B3C[0xDCC];
    SeekWork *seek_work;
} fn_12_284F8_SfdHandle;

typedef struct fn_12_28CC4_SfdTransportSetup {
    u8 reserved_00[0xC];
    const void *audio_transport;
} fn_12_28CC4_SfdTransportSetup;

typedef struct fn_12_28CC4_SfdMpvDecodeTimer {
    u8 reserved_000[0x1C];
    SfdMpvTimeCodeSnapshot initial;
    SfdMpvTimeCodeSnapshot maximum;
    SfdMpvTimeCodeSnapshot reserved_snapshot;
    SfdMpvTimeCodeSnapshot current;
    SfdMpvTimeCodeSnapshot previous;
    u8 reserved_0E4[0x20];
    s32 reference_time_origin;
    u8 reserved_108[0x18];
    s32 reference_time_offset;
    u8 reserved_124[0x88];
    s32 total_samples;
} fn_12_28CC4_SfdMpvDecodeTimer;

typedef struct fn_12_28CC4_SfdMpvFrameWork {
    void *decoder;
    u8 reserved_004[0x74];
    s32 decode_mode;
    u8 reserved_07C[0xC];
    s32 concat_count;
    u8 reserved_08C[0x18];
    s32 picture_type;
} fn_12_28CC4_SfdMpvFrameWork;

typedef struct fn_12_28CC4_SfdHandle {
    fn_12_28CC4_SfdTransportSetup *transport_setup;
    u8 reserved_0004[0x968];
    s32 decode_wait;
    u8 reserved_0970[0x350];
    fn_12_28CC4_SfdMpvDecodeTimer timer;
    u8 reserved_0E70[0xCC0];
    fn_12_28CC4_SfdMpvFrameWork *video_work;
    u8 reserved_1B34[0x4];
    s32 video_buffer;
    u8 reserved_1B3C[0xC];
    s32 video_total;
} fn_12_28CC4_SfdHandle;

typedef struct MovieEntry {
    void *data;
    u32 field04;
    u32 field08;
    u32 field0c;
    u32 field10;
    u32 field14;
    u32 field18;
    u32 field1c;
    u32 field20;
    u32 field24;
    u32 field28;
    u32 field2c;
    u8 payload[0x40];
} MovieEntry;

typedef struct fn_12_26C2C_MovieModule {
    u8 pad[0x1b30];
    MovieEntry *entry;
} fn_12_26C2C_MovieModule;

typedef void (*Sig_fn_12_24A88_MovieCallback)(void *, s32);

typedef struct Sig_fn_12_24A88_MovieObject {
    u8 pad_0000[0x48];
    s32 state;
    u8 pad_004c[0x940];
    Sig_fn_12_24A88_MovieCallback callback;
    void *callback_context;
    s32 callback_data;
} Sig_fn_12_24A88_MovieObject;

typedef struct fn_12_26B18_MovieData {
    unsigned char pad_0[0x14];
    int field_14;
    int field_18;
} fn_12_26B18_MovieData;

struct fn_12_269E4_arg0_1138_E116 {
    u8 pad_0[0x28];
    u32 unk_28;
    u8 pad_2C[0x48];
};

struct fn_12_269E4_Arg0 {
    u8 pad_0[0x38];
    u32 unk_38;
    u8 pad_3C[0x10FC];
    struct fn_12_269E4_arg0_1138_E116 unk_1138[1];
    u8 pad_11AC[0x984];
    u32 unk_1B30;
    u8 pad_1B34[0x8];
    u32 unk_1B3C;
};

struct fn_12_269E4_Arg1 {
    u8 pad_0[0x4];
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u8 pad_38[0x8];
    u32 unk_40;
    u8 pad_44[0x18];
    u32 unk_5C;
    u32 unk_60;
    u32 unk_64;
    u32 unk_68;
    u32 unk_6C;
    u32 unk_70;
    u32 unk_74;
};

typedef struct SfdMpvFrameInfo {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
} SfdMpvFrameInfo;

typedef struct SfdMpvFrameEntry {
    u32 state;
    SfdMpvFrameInfo info;
} SfdMpvFrameEntry;

struct fn_12_269E4_Arg2 {
    SfdMpvFrameInfo *unk_0;
};


typedef void (*MPVErrorCallback)(void *object, int error);

typedef struct fn_12_27C58_SfdMpvFrame {
    union {
        unsigned char padding_extent[120];
        struct {
            int state;
        } view_state;
        struct {
            unsigned char padding_frame_buffer[4];
            void *frame_buffer;
        } view_frame_buffer;
        struct {
            unsigned char padding_display_time_value[8];
            int display_time_value;
        } view_display_time_value;
        struct {
            unsigned char padding_display_time_scale[12];
            int display_time_scale;
        } view_display_time_scale;
        struct {
            unsigned char padding_field_40[16];
            int field_40;
        } view_field_40;
        struct {
            unsigned char padding_field_44[20];
            int field_44;
        } view_field_44;
        struct {
            unsigned char padding_picture_order[24];
            int picture_order;
        } view_picture_order;
        struct {
            unsigned char padding_field_4C[28];
            int field_4C;
        } view_field_4C;
        struct {
            unsigned char padding_field_50[32];
            int field_50;
        } view_field_50;
        struct {
            unsigned char padding_picture_info[40];
            unsigned int picture_info[20];
        } view_picture_info;
    } fields;
} fn_12_27C58_SfdMpvFrame;


typedef struct fn_12_28CC4_SJCK {
    unsigned char *data;
    long len;
} fn_12_28CC4_SJCK;

typedef struct fn_12_28CC4_SJ fn_12_28CC4_SJ;

typedef struct fn_12_28CC4_SJInterface {
    void *reserved[6];
    void (*get_chunk)(fn_12_28CC4_SJ *sj, int channel, int max_size, fn_12_28CC4_SJCK *chunk);
    void (*unget_chunk)(fn_12_28CC4_SJ *sj, int channel, fn_12_28CC4_SJCK *chunk);
    void (*put_chunk)(fn_12_28CC4_SJ *sj, int channel, fn_12_28CC4_SJCK *chunk);
} fn_12_28CC4_SJInterface;

struct fn_12_28CC4_SJ {
    const fn_12_28CC4_SJInterface *interface;
};


typedef struct SfdMpvPlaybackSettings {
    union {
        unsigned char padding_extent[64];
        struct {
            int width;
        } view_width;
        struct {
            unsigned char padding_height[4];
            int height;
        } view_height;
    } fields;
} SfdMpvPlaybackSettings;

typedef struct SfdTimerTimeUnit {
    int active;
    int fields_04[7];
    unsigned short field_20;
    unsigned short field_22;
    int value;
    int scale;
} SfdTimerTimeUnit;


typedef struct fn_12_29524_SJCK {
    unsigned char *data;
    long len;
} fn_12_29524_SJCK;

typedef struct fn_12_29524_SfdBufferTransfer {
    fn_12_29524_SJCK chunks[2];
    int reserved[3];
} fn_12_29524_SfdBufferTransfer;


/* The cached sequence header bytes and their length are one record. */
typedef struct SfdMpvRawHeader {
    u8 data[0x200];
    int size;
} SfdMpvRawHeader;

typedef struct MovieData {
    s32 ready;
    u8 pad04[8];
    MovieBlob blob;
    SfdMpvRawHeader raw_header;
} MovieData;


typedef struct fn_12_270AC_2_MovieObject {
    u8 pad_0038[0x38];
    int field_0038;
    u8 pad_003c[0x1af4];
    void *field_1b30;
    u8 pad_1b34[0x38c];
    void *field_1ec0;
} fn_12_270AC_2_MovieObject;

typedef struct fn_12_267C0_2_MovieState {
    void *field_0000;
    u8 pad04[0x70];
    s32 field_0074;
    s32 field_0078;
    u8 pad7c[0xc];
    s32 field_0088;
} fn_12_267C0_2_MovieState;

typedef struct fn_12_267C0_2_MovieObject {
    u8 pad_0000[0xcdc];
    MovieBlob blob;
    u8 pad_0d04[0xe2c];
    fn_12_267C0_2_MovieState *state;
    u8 pad_1b34[0xdd4];
    MovieData *movie;
} fn_12_267C0_2_MovieObject;


typedef struct SfdPlaybackSettings {
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_C;
    int unk_10;
    int frame_rate_code;
    u8 unk_18[8];
    int unk_20;
} SfdPlaybackSettings;

typedef struct fn_12_284F8_2_SfdMpvDecodeTimer {
    u8 unk_000[0x1C];
    SfdMpvTimeCodeSnapshot initial;
    SfdMpvTimeCodeSnapshot maximum;
    u8 unk_06C[0x28];
    SfdMpvTimeCodeSnapshot current;
    u8 unk_0BC[0x58];
} fn_12_284F8_2_SfdMpvDecodeTimer;

typedef struct fn_12_284F8_2_MPVPictureInfo {
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int frame_rate_code;
    int temporal_reference;
    int picture_type;
    int drop_frame_flag;
    int time_code_hours;
    int time_code_minutes;
    int time_code_seconds;
    int time_code_pictures;
    int unk_30;
} fn_12_284F8_2_MPVPictureInfo;

typedef struct fn_12_284F8_2_SfdMpvFrameWork {
    void *decoder;
    u8 unk_004[0x84];
    int unk_88;
    fn_12_284F8_2_MPVPictureInfo picture_info;
    u8 unk_0C0[0x1C];
    int unk_DC;
    int unk_E0;
    int unk_E4;
    int unk_E8;
    int unk_EC;
    int unk_F0;
    Entry unk_F4;
    u8 unk_100[0x7C0];
    int picture_buffer_capacity;
    void *picture_buffer;
    int picture_buffer_size;
} fn_12_284F8_2_SfdMpvFrameWork;

typedef struct fn_12_284F8_SeekEntry {
    int unk_0;
    int unk_4;
    int unk_8;
    SfdMpvTimeCodeSnapshot unk_C;
    SeekBuffer unk_34;
} fn_12_284F8_SeekEntry;

typedef struct fn_12_284F8_SeekWork {
    u8 unk_0[0xAC4];
    fn_12_284F8_SeekEntry unk_AC4;
} fn_12_284F8_SeekWork;

typedef struct fn_12_284F8_2_SfdHandle {
    u8 unk_0000[0x90C];
    SfdPlaybackSettings playback_settings;
    u8 unk_0930[0x390];
    fn_12_284F8_2_SfdMpvDecodeTimer timer_state;
    int unk_DD4;
    u8 unk_0DD8[0xD58];
    fn_12_284F8_2_SfdMpvFrameWork *video_work;
    int unk_1B34;
    int video_parameter;
    u8 unk_1B3C[0xDCC];
    fn_12_284F8_SeekWork *seek_work;
} fn_12_284F8_2_SfdHandle;

typedef struct fn_12_29FF8_2_MovieModule {
    u8 pad_0000[0x2c];
    int field_2c;
    u8 pad_0030[0x48];
    int field_78;
    u8 pad_007c[0x78];
    int field_f4;
    u8 pad_00f8[0x854];
    int field_94c;
    u8 pad_0950[0x10];
    s32 field_960;
    u8 pad_0964[0x98];
    int field_9fc;
    u8 pad_a00[0x3a4];
    int field_da4;
    u8 pad_da8[0x1c];
    int field_dc4;
    u8 pad_dc8[0xd68];
    void *field_1b30;
    int field_1b34;
    int field_1b38;
    int field_1b3c;
    u8 pad_1b40[0x794];
    int field_22d4;
    u8 pad_22d8[0x8];
    int field_22e0;
} fn_12_29FF8_2_MovieModule;

typedef void (*MPVErrorCallback)(void *object, int error);

typedef struct fn_12_27C58_fn_12_27C58_SfdMpvFrame {
    union {
        unsigned char padding_extent[120];
        struct {
            int state;
        } fn_12_27C58_view_state;
        struct {
            unsigned char padding_frame_buffer[4];
            void *frame_buffer;
        } fn_12_27C58_view_frame_buffer;
        struct {
            unsigned char padding_display_time_value[8];
            int display_time_value;
        } fn_12_27C58_view_display_time_value;
        struct {
            unsigned char padding_display_time_scale[12];
            int display_time_scale;
        } fn_12_27C58_view_display_time_scale;
        struct {
            unsigned char padding_field_40[16];
            int field_40;
        } fn_12_27C58_view_field_40;
        struct {
            unsigned char padding_field_44[20];
            int field_44;
        } fn_12_27C58_view_field_44;
        struct {
            unsigned char padding_picture_order[24];
            int picture_order;
        } fn_12_27C58_view_picture_order;
        struct {
            unsigned char padding_field_4C[28];
            int field_4C;
        } fn_12_27C58_view_field_4C;
        struct {
            unsigned char padding_field_50[32];
            int field_50;
        } fn_12_27C58_view_field_50;
        struct {
            unsigned char padding_picture_info[40];
            unsigned int picture_info[20];
        } fn_12_27C58_view_picture_info;
    } fn_12_27C58_fields;
} fn_12_27C58_fn_12_27C58_SfdMpvFrame;

typedef struct fn_12_27C58_fn_12_27C58_SfdTransportState {
    union {
        unsigned char padding_extent[68];
        struct {
            unsigned char padding_context[8];
            void *context;
        } fn_12_27C58_view_context;
        struct {
            unsigned char padding_state[32];
            int state;
        } fn_12_27C58_view_state;
    } fn_12_27C58_fields;
} fn_12_27C58_fn_12_27C58_SfdTransportState;

typedef struct fn_12_27C58_fn_12_27C58_SfdHandle fn_12_27C58_fn_12_27C58_SfdHandle;

struct fn_12_27C58_fn_12_27C58_SfdHandle {
    union {
        unsigned char padding_extent[13720];
        struct {
            SfdCreateConfig create_config;
        } fn_12_27C58_view_create_config;
        struct {
            unsigned char padding_transports[6816];
            fn_12_27C58_fn_12_27C58_SfdTransportState transports[9];
        } fn_12_27C58_view_transports;
    } fn_12_27C58_fields;
};

typedef struct fn_12_28CC4_2_SJ fn_12_28CC4_2_SJ;

typedef struct fn_12_28CC4_2_SJCK {
    unsigned char *data;
    long len;
} fn_12_28CC4_2_SJCK;

typedef struct fn_12_28CC4_2_SJInterface {
    void *reserved[6];
    void (*get_chunk)(fn_12_28CC4_2_SJ *sj, int channel, int max_size, fn_12_28CC4_2_SJCK *chunk);
    void (*unget_chunk)(fn_12_28CC4_2_SJ *sj, int channel, fn_12_28CC4_2_SJCK *chunk);
    void (*put_chunk)(fn_12_28CC4_2_SJ *sj, int channel, fn_12_28CC4_2_SJCK *chunk);
} fn_12_28CC4_2_SJInterface;

struct fn_12_28CC4_2_SJ {
    const fn_12_28CC4_2_SJInterface *interface;
};


typedef struct fn_12_28304_2_SfdMpvDecodeTimer {
    unsigned char reserved_000[0x1C];
    SfdMpvTimeCodeSnapshot initial;
    SfdMpvTimeCodeSnapshot maximum;
} fn_12_28304_2_SfdMpvDecodeTimer;

typedef struct fn_12_28304_2_SfdHandle {
    unsigned char reserved_0000[0xCC0];
    fn_12_28304_2_SfdMpvDecodeTimer timer_state;
    unsigned char reserved_0D2C[0x1BDC];
    void *seek_work;
} fn_12_28304_2_SfdHandle;

typedef struct fn_12_28304_2_MPVPictureInfo {
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int frame_rate_code;
    int temporal_reference;
    int picture_type;
    int drop_frame_flag;
    int time_code_hours;
    int time_code_minutes;
    int time_code_seconds;
    int time_code_pictures;
} fn_12_28304_2_MPVPictureInfo;

extern s32 MPVHDEC_DecHeaderMem(void *arg0, void *, s32 *result);
extern int sflib_RecordError(void *, int);
extern int SFSET_GetCond(void *, int);
extern void sflib_Unlock();
extern void SFMPVF_EndDrawFrm(void *);
extern void sflib_Lock();
extern void UTY_MemsetD(u32 *dst, u32 value, u32 count);
extern void *MPV_Create(void);
extern int MPV_SetErrCallback(void *, void *, void *);
extern int MPV_Destroy(void *);
extern int MPV_SetCondition();
extern void *SFMPVF_AllocFrm(void *);
extern u32 SFMPVF_EndRefFrm(void *);
extern s64 UTY_TmrGetTick(void);
extern u32 SJRBF_GetFlowCnt(void *, s32, s32);
extern int MPV_DecFrame(void *, void *, void *);
extern void SFTMR_AddTsum(void *, long long elapsed);
extern void SFBUF_AddRtotSj(void *, s32 buffer, s32 size);
extern void SFMPVF_FreeFrm(void *);
extern void SFMPVF_SetGopStat(void *, int state);
extern void SFMPVF_RefStbyFrm(void *);
extern void SFMPVF_StbyFrm(void *);
extern void MPV_GetDecodeCounts(void *, void *, void *);
extern void SFPLY_AddDecPic(void *, int count, int picture_type);
extern int UTY_CmpTime(int a, int b, int c, int d);
extern s32 MPV_CheckEmptyMacroblocks(intptr_t arg0, intptr_t length, s32 count);
extern void SFTIM_UpdateItime(void *, int);
extern int SFTIM_GetNextItime(void *, int);
extern int MPV_GetLinkFlags(void *movie, void *out_a, void *out_b);
extern int SFMPVF_GetNumFrm(void *);
extern fn_12_26B18_MovieData *SFMPVF_HoldFrm(void *, int *);
extern void fn_12_269E4(struct fn_12_269E4_Arg0 *arg0, struct fn_12_269E4_Arg1 *arg1, struct fn_12_269E4_Arg2 *arg2);
extern void SFTIM_InitTtu(void *, s32 value);
extern s32 UTY_MulDivRound(s32 a, s32 b, s32 c);
extern void MPV_SetPicUsrBuf(void *decoder, void *buffer, int capacity); /* MPV_SetPicUsrBuf */
extern void MPV_GetPicUsr(void *decoder, void **buffer, int *size); /* MPV_GetPicUsr */
extern int MPVHDEC_DecHeader(void *decoder, void *);
extern int SFTIM_GetSpeed(void *handle);
extern s32 MPV_GetPictureAttrs(void *arg0, void *arg1);
extern u8 *mpv_find_start_code_fwd(u8 *data, s32 size, u32 mask);
extern int SFPTS_ReadPtsQue(void *, int parameter, const unsigned char *delimiter, void *);
extern unsigned int UTY_MulDiv(int multiplicand, int multiplier, int divisor);
extern void SFSET_SetCond(u8 *base, int index, int value);
extern int MPV_GetBitRate(void *obj, int *value);
extern int MPV_GetVbvInfo(void *movie, void *out_a, void *out_b, void *out_c);
extern int SFBUF_GetRingBufSiz(void *, int index);
extern void *MEM_Copy(void *dst, const void *src, u32 size);
extern int SFBUF_RingGetSj(void *, int, void *);
extern s32 SFBUF_GetRTot(void *, s32 buffer);
extern int SFCON_IsEndcodeSkip(void *);
extern int SFCON_ReadTotSmplQue(void *, s32 *samples, s32 *sample_rate);
extern void SFCON_UpdateConcatTime(void *arg0, int arg1);
extern int mpv_classify_start_code(const u8 *data);
extern int SFCON_IsVideoEndcodeSkip(void *);
extern int SFBUF_GetTermFlg(void *, s32 buffer);
extern void SFMPVF_TermDec(void *);
extern int SFBUF_RingGetRead(void *, int, void *);
extern int MPV_SkipToFrame(void *, void *);
extern void SFPLY_AddSkipPic(void *, s32 count, intptr_t picture_type);
extern void SFBUF_RingAddRead(void *, s32 buffer, s32 size);
extern int fn_12_29524(fn_12_29524_SfdBufferTransfer *, int, const unsigned char *);
extern char *mpv_find_start_code_bwd(char *text, s32 length, u32 mask);
int SFBUF_RingGetDataSiz(fn_12_298AC_SfdHandle *handle, int buffer_index);
extern void SFBUF_RingSetDlm(u8 *module, int index, void *movie, void *stream);
void SFBUF_RingGetDlm(fn_12_298AC_SfdHandle *handle, int buffer_index, unsigned char **position, unsigned char **end_position);
extern int sfhds_GetVideoInfoStatus(void *);
extern s32 sflib_CheckHandle();
extern int fn_12_298AC(fn_12_298AC_SfdHandle *handle, int *active_size, int *delimiter_type);
extern int SFBUF_GetPrepFlg(void *, int value);
extern int SFMPVF_IsTermDec(void *);
extern int SFBUF_GetWTot(void *, int value);
extern int SFTRN_IsSetup(void *, int value);
extern void SFBUF_SetPrepFlg(void *, int value, int flag);
extern void SFBUF_SetTermFlg(void *base, int index, int value);
extern int fn_12_29FF8();
extern void MPV_Finish(void);
extern s32 MPV_Init(s32 id, void *buf);
extern u32 SFMPVF_IsNextFrmReady(uintptr_t);

extern void (*const lbl_12_rodata_BD8[14])(void);


/* Forward decls for internal functions called from reversed order */
extern void fn_12_28304();
void fn_12_2814C(s32 value, s32 index, s32 drop, s32 offset, SfdTimeCode *out);
extern int fn_12_284F8();
extern int fn_12_28CC4();
extern int fn_12_27C58();
extern int fn_12_27884();
extern int fn_12_27478();
extern s32 fn_12_27224();
extern int fn_12_270AC();
extern s32 fn_12_26D68();
extern void fn_12_26D24();

typedef struct SfdMpvParams {
    u32 field0;
    u32 field1;
    u32 field2;
    u32 field3;
    u32 field4;
    u32 field5;
    u32 field6;
    s32 field7;
    u32 field8;
} SfdMpvParams;

typedef struct SfdMpvSize {
    u32 width;
    u32 height;
} SfdMpvSize;

/* .bss 0x96A0..0x1B730 (declared in reverse order for -inline deferred) */
u8 lbl_12_bss_9710[73760];
SfdMpvParams lbl_12_bss_96EC;
SfdMpvSize lbl_12_bss_96E4;
u32 lbl_12_bss_96A4[16];
u32 lbl_12_bss_96A0;

/* --- rel/movie_module/fn_12_29524.c --- */


static inline const unsigned char *fn_12_29524_sfmpv_SearchTransferDelimiter(fn_12_29524_SfdBufferTransfer *transfer, int delimiter_mask, int *code) { unsigned char boundary[8];
    const unsigned char *delimiter;
    long tail;
    long head;
    int i;
    int found_code;
    delimiter = ((const unsigned char *)mpv_find_start_code_fwd( (u8 *)(const unsigned char *)(transfer->chunks[0].data), transfer->chunks[0].len, delimiter_mask));
    if (delimiter != 0) {
        *code = ((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(delimiter)));
        return delimiter;
    }
    if (transfer->chunks[1].len == 0) {
        return 0;
    }
    tail = transfer->chunks[0].len < 3 ? transfer->chunks[0].len : 3;
    head = transfer->chunks[1].len < 3 ? transfer->chunks[1].len : 3;
    memcpy(boundary, transfer->chunks[0].data + transfer->chunks[0].len - tail, tail);
    memcpy(boundary + tail, transfer->chunks[1].data, head);
    for (i = 0; i < tail + head - 3; i++) {
        found_code = ((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(boundary + i)));
        if ((found_code & delimiter_mask) != 0) {
            *code = found_code;
            return transfer->chunks[0].data + transfer->chunks[0].len - tail + i;
        }
    }
    delimiter = ((const unsigned char *)mpv_find_start_code_fwd( (u8 *)(const unsigned char *)(transfer->chunks[1].data), transfer->chunks[1].len, delimiter_mask));
    if (delimiter != 0) {
        *code = ((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(delimiter)));
        return delimiter;
    }
    return 0;
}


void fn_12_2A6FC(SfdMpvParams *arg0, SfdMpvSize *arg1, u32 *arg2) {
    SfdMpvParams *params = &lbl_12_bss_96EC;
    SfdMpvSize *size = &lbl_12_bss_96E4;
    u32 *dst = lbl_12_bss_96A4;
    u32 *src = arg2;
    s32 i;

    lbl_12_bss_96EC = *arg0;
    params->field4 = 0;
    params->field8 = 0;
    lbl_12_bss_96E4.width = (arg1->width + 31) & ~31;
    size->height = (arg1->height + 31) & ~31;

    for (i = 0; i < 16; i++) {
        if (i < arg0->field7) {
            dst[0] = (src[0] + 31) & ~31;
        } else {
            dst[0] = 0;
        }
        src++;
        dst++;
    }
}

/* --- rel/movie_module/fn_12_2A674.c --- */
typedef struct MovieSize {
    s32 value0;
    s32 value1;
    s32 value2;
    s16 value3;
    s16 value4;
} MovieSize;

void fn_12_2A674(int arg0, int arg1, int arg2, MovieSize *out) {
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;

    a = (arg1 + 15) / 16;
    b = a << 4;
    c = (b + 31) / 32;
    d = b / 2;
    e = (d + 31) / 32;
    out->value4 = c << 5;
    out->value3 = e << 5;
    f = (arg2 + 15) / 16;
    g = f << 4;
    h = g / 2;
    out->value2 = arg0;
    out->value0 = out->value2 + g * (c << 5);
    out->value1 = out->value0 + h * (e << 5);
}

/* --- rel/movie_module/fn_12_2A5C8.c --- */

typedef struct fn_12_2A5C8_MovieModule {
    unsigned char _pad[0x1b30];
    void *field_1b30;
} fn_12_2A5C8_MovieModule;

int fn_12_2A5C8(fn_12_2A5C8_MovieModule *arg0, int arg1, int arg2) {
    int result;

    if (arg0 == 0) {
        result = 0;
    } else if (sflib_CheckHandle(arg0, arg1)) {
        return sflib_RecordError(0, 0xff000181);
    } else {
        result = *(int *)arg0->field_1b30;
    }

    if (arg1 == 5) {
        arg2 = 0;
    }
    if (MPV_SetCondition(result, arg1, arg2)) {
        return sflib_RecordError((void *)arg0, 0xff000f12);
    }
    return 0;
}

int fn_12_2A55C(void *arg0, int *arg1) {
    *arg1 = 0;
    if (sflib_CheckHandle(arg0, arg1)) {
        return sflib_RecordError(0, 0xff000182);
    }
    *arg1 = SFMPVF_GetNumFrm(arg0);
    return 0;
}

u32 fn_12_2A508(u32 arg0) {
    u32 v0;
    u32 t0, t1, t2;
    t0 = ((u32)sflib_CheckHandle(arg0));
    v0 = t0;
    if ((s32)t0 != 0) {
    v0 = 0;
    t1 = ((u32)sflib_RecordError((void *)v0, (0xFF000000 + 387)));
    v0 = t1;
    v0 = 0;
    } else {
    v0 = arg0;
    t2 = SFMPVF_IsNextFrmReady(v0);
    v0 = t2;
    }
    return v0;
}

/* --- rel/movie_module/fn_12_2A434.c --- */

typedef struct MovieQueueEntry {
    void *data;
    int unk;
} MovieQueueEntry;

typedef struct MovieQueue {
    void *source;
    int count;
    int stride;
    void *base;
    int unk10;
    MovieQueueEntry entries[16];
} MovieQueue;

typedef struct fn_12_2A434_MovieState {
    u8 pad[0x8b8];
    MovieQueue queue;
} fn_12_2A434_MovieState;

typedef struct fn_12_2A434_MovieModule {
    u8 pad[0x1b30];
    fn_12_2A434_MovieState *state;
} fn_12_2A434_MovieModule;

int fn_12_2A434(fn_12_2A434_MovieModule *module, void *source, int count, int stride) {
    fn_12_2A434_MovieState *state;
    MovieQueue *queue;
    int i;

    if (sflib_CheckHandle(module, source)) {
        return sflib_RecordError((void *)(void *)(0), 0xff000185);
    }

    state = module->state;
    queue = &state->queue;
    queue->source = source;
    queue->count = count < 0x10 ? count : 0x10;
    queue->stride = stride;
    queue->base = source;
    queue->unk10 = 0;
    for (i = 0; i < queue->count; i++) {
        queue->entries[i].data = (u8 *)source + stride * (i + 1);
        queue->entries[i].unk = 0;
    }
    return 0;
}

/* --- rel/movie_module/fn_12_2A34C.c --- */

s32 fn_12_2A34C(void) {
    u32 *state;
    s32 a;
    s32 b;
    s32 err;

    state = &lbl_12_bss_96A0;
    a = 0x50;
    b = 0x204;

    if (a != 0x50) {
        err = sflib_RecordError((void *)(void *)(0), 0xff000f1a);
    } else if (b > 0x204) {
        err = sflib_RecordError((void *)(void *)(0), 0xff000f1a);
    } else {
        err = 0;
    }

    if (err != 0) {
        for (;;) {
        }
    }

    err = MPV_Init(8, lbl_12_bss_9710);
    if (err != 0) {
        sflib_RecordError((void *)(void *)(0), err == 0xff03ff05 ? 0xff000f13 : 0xff000f01);
    } else {
        memset((u8 *)state + 0x4c, 0, 0x24);
        memset((u8 *)state + 0x44, 0, 8);
        memset((u8 *)state + 4, 0, 0x40);
        state[0] = 0;
        return 0;
    }
}

/* --- rel/movie_module/fn_12_2A328.c --- */

int fn_12_2A328(void) {
    MPV_Finish();
    return 0;
}

/* --- rel/movie_module/fn_12_2A308.c --- */
/* --- rel/movie_module/fn_12_2A308.c --- */

void fn_12_2A308(void) {
    fn_12_29FF8();
}

typedef struct fn_12_29FF8_MovieState {
    void *field_0;
    u8 pad_4[0xe0];
    int field_e4;
} fn_12_29FF8_MovieState;


static inline int sfmpv_SetMpvCondCore(fn_12_29FF8_2_MovieModule *handle, int condition, int value)
{
    void *decoder;

    if (handle == 0) {
        decoder = 0;
    } else {
        if (sflib_CheckHandle(handle) != 0) {
            return sflib_RecordError(0, 0xFF000181);
        }
        decoder = ((fn_12_29FF8_MovieState *)handle->field_1b30)->field_0;
    }
    if (condition == 5) {
        value = 0;
    }
    if (MPV_SetCondition(decoder, condition, value) != 0) {
        return sflib_RecordError(handle, 0xFF000F12);
    }
    return 0;
}

static inline int sfmpv_DecodeSomePic(fn_12_29FF8_2_MovieModule *handle)
{
    int result;
    int active_size;
    int processed;
    int delimiter_type;

    for (;;) {
        result = fn_12_298AC((fn_12_298AC_SfdHandle *)handle, &active_size, &delimiter_type);
        if (result != 0) {
            break;
        }
        result = fn_12_28CC4(handle, active_size, delimiter_type, &processed);
        if (result != 0) {
            break;
        }
        if (processed == 0) {
            break;
        }
    }
    return result;
}

static inline int sfmpv_IsEnoughData(fn_12_29FF8_2_MovieModule *handle)
{
    int buffer;
    fn_12_29FF8_MovieState *work = handle->field_1b30;
    void *decoder = work->field_0;
    int bit_rate;
    int ring_size;

    if (SFBUF_GetTermFlg(handle, handle->field_1b38) == 1) {
        return 1;
    }
    if (handle->field_78 != 0 && handle->field_f4 == 0) {
        return 1;
    }
    MPV_GetBitRate(decoder, &bit_rate);
    if (bit_rate == 0x3FFFF) {
        return 1;
    }
    if (SFBUF_GetWTot(handle, 1) >= work->field_e4) {
        return 1;
    }
    buffer = SFTRN_IsSetup(handle, 1) == 0;
    ring_size = SFBUF_GetRingBufSiz(handle, buffer);
    if (SFBUF_GetWTot(handle, buffer) >= ring_size) {
        return 1;
    }
    return 0;
}

static inline int sfmpv_IsPrepared(fn_12_29FF8_2_MovieModule *handle)
{
    int frame_limit;
    int configured_limit;

    if (SFMPVF_IsTermDec(handle) != 0) {
        return 1;
    }
    frame_limit = handle->field_9fc;
    configured_limit = handle->field_2c;
    if (frame_limit == -1) {
        frame_limit = configured_limit;
    }
    if (configured_limit < frame_limit) {
        frame_limit = configured_limit;
    }
    if (SFMPVF_GetNumFrm(handle) >= frame_limit && sfmpv_IsEnoughData(handle) != 0) {
        return 1;
    }
    return 0;
}

static inline void sfmpv_ChkPrep(fn_12_29FF8_2_MovieModule *handle)
{
    int output_buffer = handle->field_1b3c;
    int input_buffer = handle->field_1b38;

    if (SFBUF_GetPrepFlg(handle, output_buffer) != 1 && SFBUF_GetPrepFlg(handle, input_buffer) == 1) {
        if (sfmpv_IsPrepared(handle) != 0) {
            SFBUF_SetPrepFlg(handle, output_buffer, 1);
            if (handle->field_dc4 != 0x7FFFFFFF) {
                handle->field_da4 = 1;
            }
        }
    }
}

/* sfmpv_ExecServerSub (shape from the CC0 MK Deception decomp, sfd_mpv.c; GX's version has no user-header
   decode and no flow-count update) */
int fn_12_29FF8(handle)
fn_12_29FF8_2_MovieModule *handle;
{
    int result;
    int frame_count;

    if (SFSET_GetCond(handle, 5) == 0) {
        return 0;
    }
    if (SFBUF_GetTermFlg(handle, handle->field_1b3c) == 1) {
        return 0;
    }
    if (SFSET_GetCond(handle, 0x1c) != 0 && sfhds_GetVideoInfoStatus(handle) != -1) {
        sfmpv_SetMpvCondCore(handle, 5, 0);
    }
    result = sfmpv_DecodeSomePic(handle);
    sfmpv_ChkPrep(handle);
    frame_count = SFMPVF_GetNumFrm(handle);
    if (frame_count == -1 || (SFMPVF_IsTermDec(handle) != 0 && frame_count == 1 && handle->field_960 != 0)) {
        SFBUF_SetTermFlg(handle, handle->field_1b3c, 1);
        if (handle->field_94c == 0) {
            SFSET_SetCond((u8 *)handle, 5, 0);
        }
    }
    return result;
}

/* --- rel/movie_module/fn_12_298AC.c --- */
/* sfmpv_GetActiveSize, from the CC0 MK Deception decomp (sfd_mpv.c). GX's version has no
   has_data output. */

typedef struct SfdTransportInterface SfdTransportInterface;
/* GX's player handle predates MK Deception's layout; only the fields used here are placed. */


static inline int fn_12_298AC_sfmpv_DelimiterOffset(const fn_12_29524_SfdBufferTransfer *transfer, const unsigned char *delimiter) { if (transfer->chunks[0].data <= delimiter && delimiter < transfer->chunks[0].data + transfer->chunks[0].len) { return delimiter - transfer->chunks[0].data;
    }
    if (transfer->chunks[1].data <= delimiter &&
        delimiter < transfer->chunks[1].data + transfer->chunks[1].len) {
        return transfer->chunks[0].len + (delimiter - transfer->chunks[1].data);
    }
    return 0;
}

static inline const unsigned char *sfmpv_BsearchTransferDelimiter(const fn_12_29524_SfdBufferTransfer *transfer, int delimiter_mask, int *code) { const unsigned char *delimiter;
    if (transfer->chunks[1].len != 0) {
        unsigned char boundary[8];
        long tail;
        long head;
        int i;
        delimiter = ((void *)mpv_find_start_code_bwd( (char *)(const unsigned char *)(transfer->chunks[1].data + transfer->chunks[1].len),
                               transfer->chunks[1].len, delimiter_mask));
        if (delimiter != 0) {
            *code = ((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(delimiter)));
            return delimiter;
        }
        tail = transfer->chunks[0].len < 3 ? transfer->chunks[0].len : 3;
        head = transfer->chunks[1].len < 3 ? transfer->chunks[1].len : 3;
        memcpy(boundary, transfer->chunks[0].data + transfer->chunks[0].len - tail, tail);
        memcpy(boundary + tail, transfer->chunks[1].data, head);
        for (i = 0; i < tail + head - 3; i++) {
            int found_code = ((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(boundary + i)));
            if ((found_code & delimiter_mask) != 0) {
                *code = found_code;
                return transfer->chunks[0].data + transfer->chunks[0].len - tail + i;
            }
        }
    }
    delimiter = ((void *)mpv_find_start_code_bwd( (char *)(const unsigned char *)(transfer->chunks[0].data + transfer->chunks[0].len),
                           transfer->chunks[0].len, delimiter_mask));
    if (delimiter != 0) {
        *code = ((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(delimiter)));
        return delimiter;
    }
    return 0;
}

static inline int sfmpv_ChkRingSpace(fn_12_298AC_SfdHandle *handle) {
    int buffer_index = handle->transports[2].parameter_10;
    if (SFBUF_GetRingBufSiz( (fn_12_284F8_SfdHandle *)(fn_12_298AC_SfdHandle *)(handle), buffer_index) - SFBUF_RingGetDataSiz(handle, buffer_index) <
        handle->ring_alignment) {
        return sflib_RecordError((void *)(fn_12_298AC_SfdHandle *)(handle), 0xFF000F1C);
    }
    return 0;
}

int fn_12_298AC(fn_12_298AC_SfdHandle *handle, int *active_size, int *delimiter_type) {
    int buffer_index = handle->transports[2].parameter_10;
    fn_12_29524_SfdBufferTransfer transfer;
    const unsigned char *delimiter;
    unsigned char *cached_delimiter;
    unsigned char *cached_end;
    unsigned char *transfer_end;
    int type;
    int result;
    int ignored_code;
    *active_size = 0;
    *delimiter_type = 0;
    result = SFBUF_RingGetRead( (u8 *)(fn_12_298AC_SfdHandle *)(handle), buffer_index, (u32 *)(fn_12_29524_SfdBufferTransfer *)(&transfer));
    if (result != 0) {
        return result;
    }
    if (transfer.chunks[0].len == 0) {
        return 0;
    }
    type = 0;
    delimiter = fn_12_29524_sfmpv_SearchTransferDelimiter(&transfer, 0xCE, &type);
    if (delimiter != transfer.chunks[0].data) {
        if (delimiter != 0) {
            *active_size = fn_12_298AC_sfmpv_DelimiterOffset(&transfer, delimiter);
        } else {
            int size = transfer.chunks[0].len + transfer.chunks[1].len - 3;
            *active_size = size < 0 ? 0 : size;
        }
        return 0;
    }
    *delimiter_type = type;
    *active_size = 4;
    if ((type & 0x80) != 0) {
        return 0;
    }
    SFBUF_RingGetDlm(handle, buffer_index, &cached_delimiter, &cached_end);
    if (fn_12_29524(&transfer, type, cached_delimiter) != 0) {
        cached_delimiter = 0;
        if (transfer.chunks[1].len == 0) {
            transfer_end = transfer.chunks[0].data + transfer.chunks[0].len;
        } else {
            transfer_end = transfer.chunks[1].data + transfer.chunks[1].len;
        }
        if (cached_end != transfer_end) {
            cached_end = transfer_end;
            cached_delimiter =
                (unsigned char *)sfmpv_BsearchTransferDelimiter(&transfer, 0xCC, &ignored_code);
            SFBUF_RingSetDlm( (u8 *)(fn_12_298AC_SfdHandle *)(handle), buffer_index, (void *)(unsigned char *)(cached_delimiter), (void *)(unsigned char *)(cached_end));
        }
    }
    if (cached_delimiter == 0) {
        return sfmpv_ChkRingSpace(handle);
    }
    switch (((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(cached_delimiter)))) {
    case 8:
        if ((type & 0x40) != 0) {
            const unsigned char *next = fn_12_29524_sfmpv_SearchTransferDelimiter(&transfer, 8, &ignored_code);
            if (next == 0 || next == cached_delimiter) {
                return sfmpv_ChkRingSpace(handle);
            }
        }
        break;
    case 4:
        if ((type & 0x48) != 0) {
            const unsigned char *next = fn_12_29524_sfmpv_SearchTransferDelimiter(&transfer, 4, &ignored_code);
            if (next == 0 || next == cached_delimiter) {
                return sfmpv_ChkRingSpace(handle);
            }
        }
        break;
    case 0x40:
    case 0x80:
    default:
        break;
    }
    *active_size = fn_12_298AC_sfmpv_DelimiterOffset(&transfer, cached_delimiter);
    return 0;
}

int fn_12_29524(fn_12_29524_SfdBufferTransfer *transfer, int current_type, const unsigned char *delimiter) {
    unsigned char delimiter_bytes[4];
    int type;
    int ignored_code;
    if (delimiter == 0) {
        return 1;
    }
    if (delimiter == transfer->chunks[0].data) {
        return 1;
    }
    if ((unsigned long)delimiter >= (unsigned long)transfer->chunks[0].data &&
        (unsigned long)delimiter <
            (unsigned long)transfer->chunks[0].data + transfer->chunks[0].len) {
        int overflow = (unsigned long)delimiter + 4 -
                       ((unsigned long)transfer->chunks[0].data + transfer->chunks[0].len);
        if (overflow > 0) {
            if (overflow > transfer->chunks[1].len) {
                return 1;
            }
            memcpy(delimiter_bytes, delimiter, 4 - overflow);
            memcpy(delimiter_bytes + 4 - overflow, transfer->chunks[1].data, overflow);
        } else {
            memcpy(delimiter_bytes, delimiter, 4);
        }
    } else if ((unsigned long)delimiter >= (unsigned long)transfer->chunks[1].data &&
               (unsigned long)delimiter <
                   (unsigned long)transfer->chunks[1].data + transfer->chunks[1].len) {
        int overflow = (unsigned long)delimiter + 4 -
                       ((unsigned long)transfer->chunks[1].data + transfer->chunks[1].len);
        if (overflow > 0) {
            return 1;
        }
        memcpy(delimiter_bytes, delimiter, 4);
    } else {
        return 1;
    }
    type = ((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(delimiter_bytes)));
    switch (type) {
    case 8:
        if ((current_type & 0x40) != 0) {
            const unsigned char *next = fn_12_29524_sfmpv_SearchTransferDelimiter(transfer, 8, &ignored_code);
            if (next == 0 || next == delimiter) {
                return 1;
            }
        }
        break;
    case 4:
        if ((current_type & 0x48) != 0) {
            const unsigned char *next = fn_12_29524_sfmpv_SearchTransferDelimiter(transfer, 4, &ignored_code);
            if (next == 0 || next == delimiter) {
                return 1;
            }
        }
        break;
    case 0x40:
    case 0x80:
        break;
    default:
        return 1;
    }
    return 0;
}

typedef struct b_fn_12_28CC4_SJCK {
    unsigned char *data;
    long len;
} b_fn_12_28CC4_SJCK;

typedef struct b_fn_12_28CC4_SJ b_fn_12_28CC4_SJ;

typedef struct b_fn_12_28CC4_SJInterface {
    void *reserved[6];
    void (*get_chunk)(b_fn_12_28CC4_SJ *sj, int channel, int max_size, b_fn_12_28CC4_SJCK *chunk);
    void (*unget_chunk)(b_fn_12_28CC4_SJ *sj, int channel, b_fn_12_28CC4_SJCK *chunk);
    void (*put_chunk)(b_fn_12_28CC4_SJ *sj, int channel, b_fn_12_28CC4_SJCK *chunk);
} b_fn_12_28CC4_SJInterface;

struct b_fn_12_28CC4_SJ {
    const b_fn_12_28CC4_SJInterface *interface;
};
extern void (*const lbl_12_rodata_A18[14])(void);

/* sfmpv_DecodeOneUnit (CRI Sofdec, sfd_mpv.c), GX version. */

typedef struct b_fn_12_28CC4_SfdMpvDecodeTimer {
    u8 reserved_000[0x1C];
    SfdMpvTimeCodeSnapshot initial;
    SfdMpvTimeCodeSnapshot maximum;
    SfdMpvTimeCodeSnapshot reserved_snapshot;
    SfdMpvTimeCodeSnapshot current;
    SfdMpvTimeCodeSnapshot previous;
    u8 reserved_0E4[0x20];
    s32 reference_time_origin;
    u8 reserved_108[0x18];
    s32 reference_time_offset;
    u8 reserved_124[0x88];
    s32 total_samples;
} b_fn_12_28CC4_SfdMpvDecodeTimer;

typedef struct b_fn_12_28CC4_SfdMpvFrameWork {
    void *decoder;
    u8 reserved_004[0x74];
    s32 decode_mode;
    u8 reserved_07C[0xC];
    s32 concat_count;
    u8 reserved_08C[0x18];
    s32 picture_type;
} b_fn_12_28CC4_SfdMpvFrameWork;

typedef struct b_fn_12_28CC4_SfdTransportSetup {
    u8 reserved_00[0xC];
    const void *audio_transport;
} b_fn_12_28CC4_SfdTransportSetup;

typedef struct b_fn_12_28CC4_SfdHandle {
    b_fn_12_28CC4_SfdTransportSetup *transport_setup;
    u8 reserved_0004[0x968];
    s32 decode_wait;
    u8 reserved_0970[0x350];
    b_fn_12_28CC4_SfdMpvDecodeTimer timer;
    u8 reserved_0E70[0xCC0];
    b_fn_12_28CC4_SfdMpvFrameWork *video_work;
    u8 reserved_1B34[0x4];
    s32 video_buffer;
    u8 reserved_1B3C[0xC];
    s32 video_total;
} b_fn_12_28CC4_SfdHandle;

typedef struct b_fn_12_28CC4_SfdBufferTransfer {
    b_fn_12_28CC4_SJCK chunks[2];
    s32 reserved[3];
} b_fn_12_28CC4_SfdBufferTransfer;


static inline void sfmpv_SkipEndcode(b_fn_12_28CC4_SfdHandle *handle, b_fn_12_28CC4_SJ *stream) {
    for (;;) {
        b_fn_12_28CC4_SJCK chunk;

        stream->interface->get_chunk(stream, 1, 4, &chunk);
        if (chunk.len == 4 && mpv_classify_start_code(chunk.data) == 0x80) {
            stream->interface->put_chunk(stream, 0, &chunk);
            SFBUF_AddRtotSj(handle, handle->video_buffer, 4);
        } else {
            stream->interface->unget_chunk(stream, 1, &chunk);
            break;
        }
    }
}

static inline s32 sfmpv_GetAudioConcatTime(b_fn_12_28CC4_SfdHandle *handle) {
    b_fn_12_28CC4_SfdMpvDecodeTimer *timer = &handle->timer;
    s32 samples;
    s32 sample_rate;
    s32 concat_time;

    if (handle->transport_setup->audio_transport != &lbl_12_rodata_A18) {
        samples = 0;
        sample_rate = 44100;
    } else if (SFCON_ReadTotSmplQue(handle, &samples, &sample_rate) == 0) {
        return -1;
    }
    {
        s32 scale = timer->initial.scale;

        timer->total_samples += samples;
        concat_time = UTY_MulDiv(timer->total_samples, scale, sample_rate) - timer->reference_time_offset;
    }
    if (concat_time < 0) {
        concat_time = 0;
    }
    return concat_time;
}

static inline s32 sfmpv_CalcConcatTime(SfdMpvTimeCodeSnapshot *maximum,
                                       SfdMpvTimeCodeSnapshot *initial) {
    SfdTimeCode timecode;
    int value;
    int scale;

    if (maximum->valid == 0) {
        return 0;
    }
    timecode = maximum->timecode;
    timecode.frame_offset++;
    SFTIM_Tc2Time(&timecode, &value, &scale);
    return value - initial->value;
}

static inline int sfmpv_UpdateConcatTime(b_fn_12_28CC4_SfdHandle *handle) {
    b_fn_12_28CC4_SfdMpvFrameWork *work = handle->video_work;
    b_fn_12_28CC4_SfdMpvDecodeTimer *timer = &handle->timer;
    s32 concat_time;

    if (SFSET_GetCond(handle, 6) == 0) {
        concat_time = sfmpv_CalcConcatTime(&timer->maximum, &timer->initial);
    } else {
        concat_time = sfmpv_GetAudioConcatTime(handle);
        if (concat_time < 0) {
            return -1;
        }
    }
    if (concat_time > 0) {
        SFCON_UpdateConcatTime(handle, concat_time);
        work->concat_count++;
    }
    SFTIM_InitTtu(&timer->initial, 0x7FFFFFFF);
    SFTIM_InitTtu(&timer->maximum, -1);
    work->decode_mode = 0xC0;
    return 0;
}

static inline int sfmpv_Concat(b_fn_12_28CC4_SfdHandle *handle, b_fn_12_28CC4_SJ *stream) {
    if (sfmpv_UpdateConcatTime(handle) == -1) {
        return -1;
    }
    sfmpv_SkipEndcode(handle, stream);
    return 0;
}

static inline int sfmpv_SkipFrm(b_fn_12_28CC4_SfdHandle *handle, b_fn_12_28CC4_SJ *stream) {
    b_fn_12_28CC4_SfdMpvFrameWork *work = handle->video_work;
    b_fn_12_28CC4_SfdMpvDecodeTimer *timer = &handle->timer;
    void *decoder = work->decoder;
    s32 flow_before;
    s32 consumed;
    int result;
    SfdMpvTimeCodeSnapshot *current = &timer->current;
    SfdMpvTimeCodeSnapshot *previous = &timer->previous;

    if (current->value < timer->reference_time_origin) {
        *previous = *current;
    }
    flow_before = SJRBF_GetFlowCnt(stream, 0, 1);
    result = MPV_SkipToFrame(decoder, stream);
    consumed = SJRBF_GetFlowCnt(stream, 0, 1) - flow_before;
    switch (result) {
    case 0:
        result = 0;
        break;
        case -2:
        if (consumed > 0) {
            result = 0;
        } else {
            result = sflib_RecordError(handle, -2);
        }
        break;
    case -3:
        if (consumed > 0) {
            result = 0;
        } else {
            result = sflib_RecordError(handle, -3);
        }
        break;
    default:
        result = sflib_RecordError(handle, 0xFF000F07);
        break;
    }
    SFBUF_AddRtotSj(handle, handle->video_buffer, consumed);
    if (result != 0) {
        return result;
    }
    SFPLY_AddSkipPic(handle, 1, work->picture_type);
    return 0;
}

static inline int sfmpv_IsTermDec(b_fn_12_28CC4_SfdHandle *handle, s32 active_size, s32 delimiter_type) {
    if (delimiter_type == 0x80) {
        return 1;
    }
    if (active_size <= 4 && SFBUF_GetTermFlg(handle, handle->video_buffer) == 1) {
        return 1;
    }
    return 0;
}

static inline const u8 *sfmpv_SearchTransferDelimiter(b_fn_12_28CC4_SfdBufferTransfer *transfer,
                                                      int delimiter_mask, int *code) {
    u8 boundary[8];
    const u8 *delimiter;
    long tail;
    long head;
    int i;
    int found_code;
    delimiter = mpv_find_start_code_fwd(transfer->chunks[0].data, transfer->chunks[0].len, delimiter_mask);
    if (delimiter != 0) {
        *code = mpv_classify_start_code(delimiter);
        return delimiter;
    }
    if (transfer->chunks[1].len == 0) {
        return 0;
    }
    tail = transfer->chunks[0].len < 3 ? transfer->chunks[0].len : 3;
    head = transfer->chunks[1].len < 3 ? transfer->chunks[1].len : 3;
    memcpy(boundary, transfer->chunks[0].data + transfer->chunks[0].len - tail, tail);
    memcpy(boundary + tail, transfer->chunks[1].data, head);
    for (i = 0; i < tail + head - 3; i++) {
        found_code = mpv_classify_start_code(boundary + i);
        if ((found_code & delimiter_mask) != 0) {
            *code = found_code;
            return transfer->chunks[0].data + transfer->chunks[0].len - tail + i;
        }
    }
    delimiter = mpv_find_start_code_fwd(transfer->chunks[1].data, transfer->chunks[1].len, delimiter_mask);
    if (delimiter != 0) {
        *code = mpv_classify_start_code(delimiter);
        return delimiter;
    }
    return 0;
}

static inline int sfmpv_DelimiterOffset(const b_fn_12_28CC4_SfdBufferTransfer *transfer, const u8 *delimiter) {
    if (transfer->chunks[0].data <= delimiter &&
        delimiter < transfer->chunks[0].data + transfer->chunks[0].len) {
        return delimiter - transfer->chunks[0].data;
    }
    if (transfer->chunks[1].data <= delimiter &&
        delimiter < transfer->chunks[1].data + transfer->chunks[1].len) {
        return transfer->chunks[0].len + (delimiter - transfer->chunks[1].data);
    }
    return 0;
}

static inline void sfmpv_GoDdelim(b_fn_12_28CC4_SfdHandle *handle, int delimiter_mask) {
    b_fn_12_28CC4_SfdBufferTransfer transfer;
    const u8 *delimiter;
    int ignored_code;
    s32 consumed;

    if (SFBUF_RingGetRead(handle, handle->video_buffer, &transfer) != 0 || transfer.chunks[0].len == 0) {
        return;
    }
    delimiter = sfmpv_SearchTransferDelimiter(&transfer, delimiter_mask, &ignored_code);
    if (delimiter == 0) {
        int size = transfer.chunks[0].len + transfer.chunks[1].len;
        size -= 3;
        consumed = size > 0 ? size : 0;
    } else {
        consumed = sfmpv_DelimiterOffset(&transfer, delimiter);
    }
    SFBUF_RingAddRead(handle, handle->video_buffer, consumed);
}

int fn_12_28CC4(b_fn_12_28CC4_SfdHandle *handle, s32 active_size, s32 delimiter_type, int *processed) {
    b_fn_12_28CC4_SfdMpvFrameWork *work;
    b_fn_12_28CC4_SfdMpvDecodeTimer *timer = &handle->timer;
    b_fn_12_28CC4_SJ *stream;
    b_fn_12_28CC4_SJCK chunk;
    int result;
    s32 buffer;

    *processed = 0;
    work = handle->video_work;
    buffer = handle->video_buffer;
    handle->decode_wait = 0;
    if (work->decode_mode != 0xCC) {
        delimiter_type &= 0xCC;
    }
    result = SFBUF_RingGetSj(handle, buffer, &stream);
    if (result != 0) {
        return 0;
    }
    if ((delimiter_type & 0xC8) != 0) {
        SFMPVF_SetGopStat(handle, 1);
    }
    if (delimiter_type == 0x80) {
        SfdMpvTimeCodeSnapshot *snapshot = &timer->reserved_snapshot;

        buffer = handle->video_buffer;
        if (handle->video_total < 0) {
            handle->video_total = SFBUF_GetRTot(handle, buffer) + 4;
        }
        if (snapshot->value < 0) {
            *snapshot = timer->maximum;
        }
    }
    if (delimiter_type == 0x80 && SFCON_IsEndcodeSkip(handle) != 0) {
        if (sfmpv_Concat(handle, stream) == 0) {
            *processed = 1;
        }
    } else if (delimiter_type == 0x80 && SFCON_IsVideoEndcodeSkip(handle) != 0) {
        sfmpv_SkipEndcode(handle, stream);
        *processed = 1;
    } else if (sfmpv_IsTermDec(handle, active_size, delimiter_type)) {
        SFMPVF_TermDec(handle);
    } else if (active_size <= 4) {
        handle->decode_wait = 1;
    } else if ((delimiter_type & 0x4C) != 0) {
        b_fn_12_28CC4_SfdBufferTransfer transfer;

        if (SFBUF_RingGetRead(handle, handle->video_buffer, &transfer) != 0) {
            chunk.data = NULL;
            chunk.len = 0;
        } else {
            chunk = transfer.chunks[0];
        }
        result = fn_12_284F8(handle, &chunk, stream, (delimiter_type & work->decode_mode) != 0);
        if (result != 0) {
            return result;
        }
        if ((delimiter_type & work->decode_mode) != 0) {
            work->decode_mode = 0xCC;
        }
        *processed = 1;
    } else if ((delimiter_type & 2) != 0) {
        if (timer->reference_time_offset < 0) {
            return 0;
        }
        if (fn_12_27884(handle, &chunk) != 0) {
            result = sfmpv_SkipFrm(handle, stream);
            if (result == 0) {
                *processed = 1;
            }
        } else {
            result = fn_12_27478(handle, stream);
        }
    } else if (delimiter_type != 0x80) {
        sfmpv_GoDdelim(handle, 0xCC);
        *processed = 1;
    }
    return result;
}

/* the 12-byte entry SFPTS_ReadPtsQue fills */


/* retail saves r21-r31 with stmw/lmw, as movie_module code does throughout */
static inline int check_result(fn_12_284F8_2_SfdHandle *handle, int result, int consumed, int error_code) {
    int error;
    switch (result) {
    case 0:
        error = 0;
        break;
    case -2:
        if (consumed > 0) {
            error = 0;
        } else {
            error = sflib_RecordError((void *)(fn_12_284F8_2_SfdHandle *)(handle), -2);
        }
        break;
    case -3:
        if (consumed > 0) {
            error = 0;
        } else {
            error = sflib_RecordError((void *)(fn_12_284F8_2_SfdHandle *)(handle), -3);
        }
        break;
    case -1:
    default:
        error = sflib_RecordError((void *)(fn_12_284F8_2_SfdHandle *)(handle), error_code);
        break;
    }
    return error;
}

static inline void get_timecode(fn_12_284F8_2_MPVPictureInfo *picture, SfdTimeCode *timecode) {
    timecode->frame_rate_code = picture->frame_rate_code;
    timecode->drop_frame = picture->drop_frame_flag;
    timecode->hours = picture->time_code_hours;
    timecode->minutes = picture->time_code_minutes;
    timecode->seconds = picture->time_code_seconds;
    timecode->frames = picture->time_code_pictures;
    timecode->frame_offset = picture->temporal_reference;
}

static inline void calc_pts(fn_12_284F8_2_SfdHandle *handle, fn_12_284F8_2_MPVPictureInfo *picture, fn_12_284F8_2_SfdMpvFrameWork *work, Entry *entry, int changed, int *pts) { int count;
    int rate;
    int span;

    rate = lbl_12_rodata_E10[picture->frame_rate_code];
    count = picture->temporal_reference;
    if (handle->unk_DD4 < 0) {
        *pts = entry->unk_0 - UTY_MulDiv(count, 22500000, rate);
        handle->unk_DD4 = *pts > 0 ? *pts : 0;
    }
    span = entry->unk_0 - handle->unk_DD4;
    *pts = span > 0 ? span : 0;
    if (memcmp(&work->unk_F4, entry, 4) != 0) {
        work->unk_F4 = *entry;
        work->unk_EC = 0;
        work->unk_E8 = count;
        if (picture->picture_type == 3) {
            work->unk_F0 = 1;
        } else {
            work->unk_F0 = 0;
        }
    } else {
        if (changed != 0) {
            work->unk_EC += work->unk_F0 + 1;
            work->unk_F0 = 0;
            work->unk_E8 = 0;
        }
        span = count - work->unk_E8;
        work->unk_F0 = work->unk_F0 > span ? work->unk_F0 : span;
        *pts += UTY_MulDiv(work->unk_EC + span, 22500000, rate);
        *pts = *pts > 0 ? *pts : 0;
    }
}

static inline int get_pts(fn_12_284F8_2_SfdHandle *handle, fn_12_284F8_2_MPVPictureInfo *picture, SJCK *chunk, fn_12_284F8_2_SfdMpvFrameWork *frame) {
    int pts;
    int changed;
    int parameter;
    const unsigned char *delimiter;
    Entry entry;
    fn_12_284F8_2_SfdMpvFrameWork *work;

    changed = frame->unk_E0;
    work = handle->video_work;
    pts = -1;
    parameter = handle->video_parameter;
    delimiter = ((const unsigned char *)mpv_find_start_code_fwd( (u8 *)(const unsigned char *)(chunk->data), chunk->len, 4));
    if (delimiter != 0) {
        SFPTS_ReadPtsQue( (fn_12_284F8_SfdHandle *)(fn_12_284F8_2_SfdHandle *)(handle), parameter, delimiter, &entry);
        if (entry.unk_0 >= 0) {
            calc_pts(handle, picture, work, &entry, changed, &pts);
        }
    }
    return pts;
}

static inline int is_past_maximum(fn_12_284F8_2_SfdHandle *handle, fn_12_284F8_2_MPVPictureInfo *picture) {
    SfdTimeCode timecode;
    int value;
    int maximum;
    int scale;
    int count;

    if (handle->timer_state.maximum.valid == 0) {
        return 0;
    }
    get_timecode(picture, &timecode);
    SFTIM_Tc2Time(&timecode, &value, &scale);
    SFTIM_Tc2Time(&handle->timer_state.maximum.timecode, &maximum, &scale);
    count = scale * SFSET_GetCond( (fn_12_270AC_2_MovieObject *)(fn_12_284F8_2_SfdHandle *)(handle), 0x35);
    if (value <= maximum) {
        return 1;
    }
    if (value >= maximum + count) {
        return 1;
    }
    return 0;
}

static inline fn_12_284F8_SeekEntry *get_seek_entry(fn_12_284F8_2_SfdHandle *handle) {
    fn_12_284F8_SeekWork *seek = handle->seek_work;
    fn_12_284F8_2_SfdMpvFrameWork *work = handle->video_work;
    if (seek == 0) {
        return 0;
    }
    if (work->unk_88 > 0) {
        return 0;
    }
    return &seek->unk_AC4;
}

static inline void save_seek_entry(fn_12_284F8_2_SfdHandle *handle, SJCK *chunk, int code) {
    fn_12_284F8_SeekEntry *entry = get_seek_entry(handle);
    SeekBuffer *buffer;
    if (entry != 0 && entry->unk_0 == 0) {
        buffer = &entry->unk_34;
        buffer->unk_200 = chunk->len < 0x200 ? chunk->len : 0x200;
        MEM_Copy(buffer->unk_0, chunk->data, buffer->unk_200);
        if (code == 0x3FFFF) {
            entry->unk_4 = 0;
            entry->unk_8 = 0;
        } else {
            entry->unk_4 = code * 50;
            entry->unk_8 = 1;
        }
        entry->unk_C = handle->timer_state.initial;
        entry->unk_0 = 1;
    }
}

static inline void set_settings(SfdPlaybackSettings *settings, fn_12_284F8_2_MPVPictureInfo *picture, int bit_rate, int value) { settings->unk_0 = picture->width;
    settings->unk_4 = picture->height;
    settings->unk_8 = picture->macroblocks_per_row;
    settings->unk_C = picture->macroblock_rows;
    settings->frame_rate_code = picture->frame_rate_code;
    settings->unk_10 = bit_rate;
    settings->unk_20 = value;
}

static inline void start_timecode(fn_12_284F8_2_SfdHandle *handle, fn_12_284F8_2_MPVPictureInfo *picture, int pts, int changed) {
    int ready = SFSET_GetCond( (fn_12_270AC_2_MovieObject *)(fn_12_284F8_2_SfdHandle *)(handle), 0x34);
    if (ready == 0 && (pts >= 0 || (changed != 0 && is_past_maximum(handle, picture)))) {
        SFSET_SetCond( (u8 *)(fn_12_284F8_2_SfdHandle *)(handle), 0x34, 1);
        ready = 1;
    }
    if (ready == 1) {
        fn_12_28304( (fn_12_28304_2_SfdHandle *)(fn_12_284F8_2_SfdHandle *)(handle), (fn_12_28304_2_MPVPictureInfo *)(fn_12_284F8_2_MPVPictureInfo *)(picture), pts, changed);
    }
}

static inline int set_sequence(fn_12_284F8_2_SfdHandle *handle, void *decoder, fn_12_284F8_2_MPVPictureInfo *picture, SJCK *chunk) {
    SfdPlaybackSettings *settings;
    fn_12_284F8_2_SfdMpvFrameWork *work;
    int bit_rate;
    int value_a;
    int value_b;
    int value_c;
    int limit;

    settings = &handle->playback_settings;
    work = handle->video_work;
    if (settings->unk_10 != 0) {
        return 0;
    }
    if (MPV_GetBitRate(decoder, &bit_rate) != 0) {
        return sflib_RecordError((void *)(fn_12_284F8_2_SfdHandle *)(handle), 0xFF000F16);
    }
    MPV_GetVbvInfo(decoder, (void *)(int *)(&value_a), (void *)(int *)(&value_b), (void *)(int *)(&value_c));
    if (SFSET_GetCond( (fn_12_270AC_2_MovieObject *)(fn_12_284F8_2_SfdHandle *)(handle), 0x3C) == 0) {
        work->unk_E4 = 0;
    } else {
        limit = SFBUF_GetRingBufSiz( (fn_12_284F8_SfdHandle *)(fn_12_284F8_2_SfdHandle *)(handle), 1);
        if (value_c == -1) {
            value_c = value_a;
        }
        work->unk_E4 = value_c < limit ? value_c : limit;
    }
    save_seek_entry(handle, chunk, bit_rate);
    set_settings(settings, picture, bit_rate, value_a);
    return fn_12_27C58( (fn_12_27C58_fn_12_27C58_SfdHandle *)(fn_12_284F8_2_SfdHandle *)(handle), (SfdMpvPlaybackSettings *)(SfdPlaybackSettings *)(settings));
}

static inline void update_current(fn_12_284F8_2_SfdHandle *handle, fn_12_284F8_2_MPVPictureInfo *picture) {
    fn_12_284F8_2_SfdMpvDecodeTimer *timer;
    SfdMpvTimeCodeSnapshot *maximum;
    SfdMpvTimeCodeSnapshot *current;
    SfdTimeCode timecode;
    int value;
    int scale;

    timer = &handle->timer_state;
    maximum = &timer->maximum;
    current = &timer->current;
    get_timecode(picture, &timecode);
    SFTIM_Tc2Time(&timecode, &value, &scale);
    current->timecode = timecode;
    current->value = value - timer->initial.value;
    current->scale = scale;
    current->valid = 1;
    if (maximum->value <= current->value) {
        *maximum = *current;
    }
}

int fn_12_284F8(fn_12_284F8_2_SfdHandle *handle, SJCK *chunk, SJ *stream, int flag) {
    fn_12_284F8_2_SfdMpvFrameWork *work;
    void *decoder;
    fn_12_284F8_2_MPVPictureInfo *picture;
    SfdTimeCode start;
    int before;
    int consumed;
    int error;
    int pts;
    int start_scale;
    int start_value;

    work = handle->video_work;
    decoder = work->decoder;
    picture = &work->picture_info;
    MPV_SetPicUsrBuf(decoder, work->picture_buffer, work->picture_buffer_capacity);
    before = ((int)SJRBF_GetFlowCnt((void *)(SJ *)(stream), 0, 1));
    error = MPVHDEC_DecHeader(decoder, stream);
    consumed = ((int)SJRBF_GetFlowCnt((void *)(SJ *)(stream), 0, 1)) - before;
    error = check_result(handle, error, consumed, 0xFF000F04);
    SFBUF_AddRtotSj( (fn_12_28CC4_SfdHandle *)(fn_12_284F8_2_SfdHandle *)(handle), handle->video_parameter, consumed);
    if (error != 0) {
        return error;
    }
    MPV_GetPicUsr(decoder, 0, &work->picture_buffer_size);
    if (MPV_GetPictureAttrs((void *)decoder, (void *)picture) != 0) {
        return sflib_RecordError((void *)(fn_12_284F8_2_SfdHandle *)(handle), 0xFF000F05);
    }
    if (work->unk_DC != picture->unk_30) {
        work->unk_DC = picture->unk_30;
        work->unk_E0 = 1;
    } else {
        work->unk_E0 = 0;
    }
    pts = get_pts(handle, picture, chunk, work);
    if (flag == 0) {
        return 0;
    }
    start_timecode(handle, picture, pts, work->unk_E0);
    if (handle->timer_state.initial.valid == 0) {
        get_timecode(picture, &start);
        start.frame_offset = 0;
        SFTIM_Tc2Time(&start, &start_value, &start_scale);
        handle->timer_state.initial.timecode = start;
        handle->timer_state.initial.value = start_value;
        handle->timer_state.initial.scale = start_scale;
        handle->timer_state.initial.valid = 1;
    }
    update_current(handle, picture);

    return set_sequence(handle, decoder, picture, chunk);
}

/* sfmpv_DoReformTc (sfd_mpv.c, CRI Sofdec), GX version */

typedef struct b_fn_12_28304_SfdMpvDecodeTimer {
    unsigned char reserved_000[0x1C];
    SfdMpvTimeCodeSnapshot initial;
    SfdMpvTimeCodeSnapshot maximum;
} b_fn_12_28304_SfdMpvDecodeTimer;

typedef struct b_fn_12_28304_MPVPictureInfo {
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int frame_rate_code;
    int temporal_reference;
    int picture_type;
    int drop_frame_flag;
    int time_code_hours;
    int time_code_minutes;
    int time_code_seconds;
    int time_code_pictures;
} b_fn_12_28304_MPVPictureInfo;

typedef struct b_fn_12_28304_SfdHandle {
    unsigned char reserved_0000[0xCC0];
    b_fn_12_28304_SfdMpvDecodeTimer timer_state;
    unsigned char reserved_0D2C[0x1BDC];
    void *seek_work;
} b_fn_12_28304_SfdHandle;


static inline void sfmpv_SetPicTc(b_fn_12_28304_MPVPictureInfo *picture, SfdTimeCode *timecode) {
    picture->time_code_hours = timecode->hours;
    picture->time_code_minutes = timecode->minutes;
    picture->time_code_seconds = timecode->seconds;
    picture->time_code_pictures = timecode->frames;
}

/* The time code of the next frame.
 * REVIEW NOTE: inferred helper.  This file has one site; later versions of the library have the same
 * code at two, and the CC0 Shadow the Hedgehog source writes it as a helper. */
static inline void sfmpv_NextTc(SfdTimeCode *source, int frame_rate, int drop_frame, SfdTimeCode *timecode) {
    int hours;
    int minutes;
    int seconds;
    int frame;
    int fps_round;

    fps_round = lbl_12_rodata_C10[frame_rate];
    frame = source->frames + source->frame_offset + 1;
    seconds = source->seconds;
    minutes = source->minutes;
    hours = source->hours;
    seconds += frame / fps_round;
    frame %= fps_round;
    minutes += seconds / 60;
    seconds %= 60;
    hours += minutes / 60;
    minutes %= 60;
    if (drop_frame != 0 && seconds == 0 && minutes % 10 != 0 && (frame == 0 || frame == 1)) {
        frame = 2;
    }
    timecode->hours = hours;
    timecode->minutes = minutes;
    timecode->seconds = seconds;
    timecode->frames = frame;
}

void fn_12_28304(b_fn_12_28304_SfdHandle *handle, b_fn_12_28304_MPVPictureInfo *picture, int pts, int group_changed) {
    int frame_rate;
    SfdTimeCode timecode;
    SfdTimeCode *source;
    int drop_frame;
    int temporal_reference;
    b_fn_12_28304_SfdMpvDecodeTimer *timer;
    timer = &handle->timer_state;
    source = &timer->maximum.timecode;
    frame_rate = picture->frame_rate_code;
    drop_frame = picture->drop_frame_flag;
    temporal_reference = picture->temporal_reference;

    if (group_changed != 0 && pts >= 0) {
        fn_12_2814C(pts, frame_rate, drop_frame, temporal_reference, &timecode);
        sfmpv_SetPicTc(picture, &timecode);
    } else if (timer->maximum.valid == 0) {
        if (handle->seek_work == 0) {
            picture->drop_frame_flag = 0;
            picture->time_code_hours = 0;
            picture->time_code_minutes = 0;
            picture->time_code_seconds = 0;
            picture->time_code_pictures = 0;
        } else {
            return;
        }
    } else if (group_changed != 0) {
        sfmpv_NextTc(source, frame_rate, drop_frame, &timecode);
        sfmpv_SetPicTc(picture, &timecode);
    } else {
        sfmpv_SetPicTc(picture, source);
    }
}

/* --- rel/movie_module/fn_12_2814C.c --- */

void fn_12_2814C(s32 value, s32 index, s32 drop, s32 offset, SfdTimeCode *out) {
    s32 rate;
    s32 scale;
    s32 frames;
    s32 fraction;
    s32 seconds;
    s32 rem;
    s32 minutes;
    s32 hours;
    s32 blocks;
    rate = lbl_12_rodata_C10[index];
    scale = lbl_12_rodata_E10[index];
    frames = UTY_MulDivRound(value, scale, 22500000) - offset;
    frames = frames > 0 ? frames : 0;
    if (drop && (scale == 29970 || scale == 59940)) {
        const SfdDropFrameTiming *table = scale == 29970 ? &lbl_12_rodata_C34 : &lbl_12_rodata_C54;
        hours = frames / table->frames_per_hour;
        rem = frames % table->frames_per_hour;
        blocks = rem / table->frames_per_block;
        rem %= table->frames_per_block;
        if (rem < table->frames_first_minute) {
            minutes = 0;
            seconds = rem / table->frames_per_second;
            fraction = rem % table->frames_per_second;
        } else {
            rem -= table->frames_first_minute;
            minutes = rem / table->frames_per_drop_minute + 1;
            rem %= table->frames_per_drop_minute;
            if (rem < table->frames_first_second) {
                seconds = 0;
                fraction = rem + table->dropped_frames;
            } else {
                rem -= table->frames_first_second;
                seconds = rem / table->frames_per_second + 1;
                fraction = rem % table->frames_per_second;
            }
        }
        minutes += table->minutes_per_block * blocks;
    } else {
        seconds = frames / rate;
        fraction = frames % rate;
        minutes = seconds / 60;
        seconds %= 60;
        hours = minutes / 60;
        minutes %= 60;
    }
    out->hours = hours;
    out->minutes = minutes;
    out->seconds = seconds;
    out->frames = fraction;
}

/* --- rel/movie_module/fn_12_27C58.c --- */
typedef struct b_fn_12_27C58_fn_12_27C58_SJCK {
    unsigned char *data;
    long len;
} b_fn_12_27C58_fn_12_27C58_SJCK;

typedef struct b_fn_12_27C58_fn_12_27C58_SJ b_fn_12_27C58_fn_12_27C58_SJ;

typedef struct b_fn_12_27C58_fn_12_27C58_SJInterface b_fn_12_27C58_fn_12_27C58_SJInterface;

typedef void (*b_fn_12_27C58_SJErrorCallback)(void *object, int error);

struct b_fn_12_27C58_fn_12_27C58_SJInterface {
    void *reserved[3];
    void (*destroy)(b_fn_12_27C58_fn_12_27C58_SJ *sj);
    const void *(*get_uuid)(b_fn_12_27C58_fn_12_27C58_SJ *sj);
    void (*reset)(b_fn_12_27C58_fn_12_27C58_SJ *sj);
    void (*get_chunk)(b_fn_12_27C58_fn_12_27C58_SJ *sj, long channel, long max_size, b_fn_12_27C58_fn_12_27C58_SJCK *chunk);
    void (*unget_chunk)(b_fn_12_27C58_fn_12_27C58_SJ *sj, int channel, b_fn_12_27C58_fn_12_27C58_SJCK *chunk);
    void (*put_chunk)(b_fn_12_27C58_fn_12_27C58_SJ *sj, int channel, b_fn_12_27C58_fn_12_27C58_SJCK *chunk);
    int (*get_num_data)(b_fn_12_27C58_fn_12_27C58_SJ *sj, int channel);
    int (*is_get_chunk)(b_fn_12_27C58_fn_12_27C58_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(b_fn_12_27C58_fn_12_27C58_SJ *sj, b_fn_12_27C58_SJErrorCallback callback, void *object);
};

struct b_fn_12_27C58_fn_12_27C58_SJ {
    const b_fn_12_27C58_fn_12_27C58_SJInterface *interface;
};


typedef struct b_fn_12_27C58_DctFsriParams {
    union {
        unsigned char padding_extent[84];
        struct {
            unsigned char padding_field_4C[76];
            u8 field_4C[8];
        } view_field_4C;
    } fields;
} b_fn_12_27C58_DctFsriParams;


typedef struct b_fn_12_27C58_MPVMCContext b_fn_12_27C58_MPVMCContext;

typedef void (*b_fn_12_27C58_MPVMCFunction)(b_fn_12_27C58_MPVMCContext *context);

struct b_fn_12_27C58_MPVMCContext {
    b_fn_12_27C58_MPVMCFunction functions08[4];
    u8 field_10[8];
    u8 *destination;
    u32 field_1c;
    s32 reference_stride;
    const u8 *reference0;
    const u8 *reference1;
    u8 field_2c[8];
    b_fn_12_27C58_MPVMCFunction functions16[4];
};

typedef struct b_fn_12_27C58_MPVPlaneSet {
    union {
        unsigned char padding_extent[16];
        struct {
            u8 *planes[3];
        } view_planes;
        struct {
            unsigned char padding_chroma_stride[12];
            s16 chroma_stride;
        } view_chroma_stride;
        struct {
            unsigned char padding_luma_stride[14];
            s16 luma_stride;
        } view_luma_stride;
    } fields;
} b_fn_12_27C58_MPVPlaneSet;


typedef struct b_fn_12_27C58_MPVYccPlane {
    union {
        unsigned char padding_extent[16];
        struct {
            unsigned char padding_chroma_stride[12];
            s16 chroma_stride;
        } view_chroma_stride;
        struct {
            unsigned char padding_luma_stride[14];
            s16 luma_stride;
        } view_luma_stride;
    } fields;
} b_fn_12_27C58_MPVYccPlane;


typedef struct b_fn_12_27C58_MPVPictureAttributes {
    union {
        unsigned char padding_extent[128];
        struct {
            int width;
        } view_width;
        struct {
            unsigned char padding_height[4];
            int height;
        } view_height;
        struct {
            unsigned char padding_field_40[64];
            int field_40;
        } view_field_40;
        struct {
            unsigned char padding_field_44[68];
            int field_44;
        } view_field_44;
        struct {
            unsigned char padding_field_50[80];
            s16 field_50;
        } view_field_50;
    } fields;
} b_fn_12_27C58_MPVPictureAttributes;

typedef b_fn_12_27C58_MPVPictureAttributes b_fn_12_27C58_fn_12_27C58_MPVPictureInfo;

typedef struct b_fn_12_27C58_fn_12_27C58_MPVFrameBuffers {
    union {
        unsigned char padding_extent[48];
        struct {
            unsigned char padding_picture_info[36];
            b_fn_12_27C58_fn_12_27C58_MPVPictureInfo *picture_info;
        } view_picture_info;
    } fields;
} b_fn_12_27C58_fn_12_27C58_MPVFrameBuffers;


typedef void *b_fn_12_27C58_SfdCallbackObject;

typedef int b_fn_12_27C58_SfdConditionValue;

typedef int (*b_fn_12_27C58_SfdUserIsSkipFn)(fn_12_27C58_SfdHandle *handle, int picture_type, int value, int scale);

typedef int (*b_fn_12_27C58_SfdTimeSourceFn)(fn_12_27C58_SfdHandle *handle, int *value, int *scale);


typedef int (*b_fn_12_27C58_SfdExternalClockFn)(b_fn_12_27C58_SfdCallbackObject object, int *value, int *scale);


typedef struct b_fn_12_27C58_SfdSeeWork b_fn_12_27C58_SfdSeeWork;


typedef void (*b_fn_12_27C58_SfdErrorCallback)(b_fn_12_27C58_SfdCallbackObject object, int error);


typedef struct b_fn_12_27C58_SfdHeaderVideoInfo {
    union {
        unsigned char padding_extent[52];
        struct {
            unsigned char padding_width[8];
            int width;
        } view_width;
        struct {
            unsigned char padding_height[12];
            int height;
        } view_height;
    } fields;
} b_fn_12_27C58_SfdHeaderVideoInfo;


typedef struct b_fn_12_27C58_fn_12_27C58_SfdTransportSetup b_fn_12_27C58_fn_12_27C58_SfdTransportSetup;

typedef struct b_fn_12_27C58_SfdVideoFrameState b_fn_12_27C58_SfdVideoFrameState;

typedef void (*b_fn_12_27C58_SfdBufferHandleCallback)(fn_12_27C58_SfdHandle *handle, int stream_index);

typedef void (*b_fn_12_27C58_SfdBufferObjectCallback)(b_fn_12_27C58_SfdCallbackObject object, int stream_index);

typedef struct b_fn_12_27C58_SfdBufferChannel {
    b_fn_12_27C58_fn_12_27C58_SJ *stream_joint;
    b_fn_12_27C58_SfdBufferHandleCallback handle_callback;
    b_fn_12_27C58_SfdBufferObjectCallback object_callback;
    b_fn_12_27C58_SfdCallbackObject object;
} b_fn_12_27C58_SfdBufferChannel;

typedef struct b_fn_12_27C58_SfdPtsEntry {
    long long pts;
    unsigned char *data;
    int size;
} b_fn_12_27C58_SfdPtsEntry;

typedef struct b_fn_12_27C58_SfdPtsQueue {
    b_fn_12_27C58_SfdPtsEntry *entries;
    int capacity;
    int count;
    int write_index;
    int read_index;
} b_fn_12_27C58_SfdPtsQueue;

typedef struct b_fn_12_27C58_SfdBufferSupply {
    int kind;
    b_fn_12_27C58_fn_12_27C58_SJ *stream_joint;
    unsigned char *buffer;
    int buffer_size;
    int extra_size;
    int field_14;
} b_fn_12_27C58_SfdBufferSupply;

typedef struct b_fn_12_27C58_SfdBufferRingWork {
    b_fn_12_27C58_SfdBufferSupply supply;
    unsigned char *delimiter_position;
    unsigned char *delimiter_end;
    int write_total;
    int read_total;
    b_fn_12_27C58_SfdPtsQueue pts_queue;
} b_fn_12_27C58_SfdBufferRingWork;

typedef struct b_fn_12_27C58_SfdBufferVideoWork {
    unsigned char *buffer;
    int buffer_size;
    int reserved_08;
    int reserved_0C;
    b_fn_12_27C58_SfdVideoFrameState *video_frames;
} b_fn_12_27C58_SfdBufferVideoWork;

typedef struct b_fn_12_27C58_SfdBufferAudioWork {
    unsigned char *buffer;
    int buffer_size;
    int reserved[7];
    int reserved_tail[3];
} b_fn_12_27C58_SfdBufferAudioWork;

typedef union b_fn_12_27C58_SfdBufferWork {
    b_fn_12_27C58_SfdBufferRingWork ring;
    b_fn_12_27C58_SfdBufferVideoWork video;
    b_fn_12_27C58_SfdBufferAudioWork audio;
    b_fn_12_27C58_SfdBufferChannel user_channels[3];
} b_fn_12_27C58_SfdBufferWork;


typedef struct b_fn_12_27C58_SfdVideoFrameInfo {
    union {
        unsigned char padding_extent[128];
        struct {
            unsigned char padding_display_time_scale[24];
            int display_time_value, display_time_scale;
        } view_display_time_scale;
        struct {
            unsigned char padding_frame_buffer[32];
            void *frame_buffer;
        } view_frame_buffer;
    } fields;
} b_fn_12_27C58_SfdVideoFrameInfo;

struct b_fn_12_27C58_SfdVideoFrameState {
    union {
        unsigned char padding_extent[136];
        struct {
            int state;
        } view_state;
    } fields;
};


typedef struct b_fn_12_27C58_SfdUserOutputWork {
    union {
        unsigned char padding_extent[52];
        struct {
            int state;
        } view_state;
    } fields;
} b_fn_12_27C58_SfdUserOutputWork;

struct b_fn_12_27C58_fn_12_27C58_SfdTransportSetup {
    const SfdTransportInterface *entries[9];
};

typedef struct b_fn_12_27C58_SfdAudioOutputCallbacks b_fn_12_27C58_SfdAudioOutputCallbacks;

typedef int (*b_fn_12_27C58_SfdAudioSetPanFn)(fn_12_27C58_SfdHandle *, int, int, b_fn_12_27C58_SfdAudioOutputCallbacks *);

typedef int (*b_fn_12_27C58_SfdAudioGetPanFn)(fn_12_27C58_SfdHandle *, int, b_fn_12_27C58_SfdAudioOutputCallbacks *);

typedef int (*b_fn_12_27C58_SfdAudioSetVolumeFn)(fn_12_27C58_SfdHandle *, int, b_fn_12_27C58_SfdAudioOutputCallbacks *);

typedef int (*b_fn_12_27C58_SfdAudioGetVolumeFn)(fn_12_27C58_SfdHandle *, b_fn_12_27C58_SfdAudioOutputCallbacks *);

typedef void (*b_fn_12_27C58_SfdAudioSetSpeedFn)(fn_12_27C58_SfdHandle *, int);

struct b_fn_12_27C58_SfdAudioOutputCallbacks {
    void *output_context;
    b_fn_12_27C58_SfdAudioSetPanFn set_pan;
    b_fn_12_27C58_SfdAudioGetPanFn get_pan;
    b_fn_12_27C58_SfdAudioSetVolumeFn set_volume;
    b_fn_12_27C58_SfdAudioGetVolumeFn get_volume;
    b_fn_12_27C58_SfdAudioSetSpeedFn set_speed;
    int reserved_18;
};


typedef struct b_fn_12_27C58_fn_12_27C58_SfdMpvPictureUserData b_fn_12_27C58_fn_12_27C58_SfdMpvPictureUserData;

typedef struct b_fn_12_27C58_SfdMpvParameters {
    union {
        unsigned char padding_extent[36];
        struct {
            unsigned char padding_width[8];
            s32 width;
        } view_width;
        struct {
            unsigned char padding_height[12];
            s32 height;
        } view_height;
        struct {
            unsigned char padding_reference_buffer[16];
            s32 reference_buffer;
        } view_reference_buffer;
        struct {
            unsigned char padding_frame_count[28];
            s32 frame_count;
        } view_frame_count;
        struct {
            unsigned char padding_frame_buffer[32];
            s32 frame_buffer;
        } view_frame_buffer;
    } fields;
} b_fn_12_27C58_SfdMpvParameters;


typedef struct b_fn_12_27C58_fn_12_27C58_SfdMpvFrameWork {
    union {
        unsigned char padding_extent[3968];
        struct {
            unsigned char padding_setup_values[4];
            b_fn_12_27C58_SfdMpvParameters setup_values;
        } view_setup_values;
        struct {
            unsigned char padding_saved_pair[40];
            void *saved_pair[2];
        } view_saved_pair;
        struct {
            unsigned char padding_address_table[48];
            void *address_table[16];
        } view_address_table;
        struct {
            unsigned char padding_picture_info[140];
            b_fn_12_27C58_fn_12_27C58_MPVPictureInfo picture_info;
        } view_picture_info;
        struct {
            unsigned char padding_planes[264];
            b_fn_12_27C58_MPVPlaneSet planes[2];
        } view_planes;
        struct {
            unsigned char padding_reference_frames[296];
            fn_12_27C58_SfdMpvFrame *reference_frames[2];
        } view_reference_frames;
        struct {
            unsigned char padding_frame_count[308];
            int frame_count;
        } view_frame_count;
        struct {
            unsigned char padding_frames[312];
            fn_12_27C58_SfdMpvFrame frames[16];
        } view_frames;
    } fields;
} b_fn_12_27C58_fn_12_27C58_SfdMpvFrameWork;

struct b_fn_12_27C58_fn_12_27C58_SfdMpvPictureUserData {
    void *buffer;
    int size;
};


static inline void sfmpv_InitFrame(fn_12_27C58_SfdMpvFrame *frame, void **frame_buffer) {
    frame->fields.view_state.state = 0;

    frame->fields.view_frame_buffer.frame_buffer = *frame_buffer;
    frame->fields.view_display_time_value.display_time_value = 0;
    frame->fields.view_display_time_scale.display_time_scale = 1;
    frame->fields.view_field_40.field_40 = 0;
    frame->fields.view_field_44.field_44 = 0;
    frame->fields.view_picture_order.picture_order = 0;
    frame->fields.view_field_4C.field_4C = 0;
    frame->fields.view_field_50.field_50 = 0;
    UTY_MemsetD( (u32 *)(unsigned int *)(frame->fields.view_picture_info.picture_info), -1, 20);
}

static inline void sfmpv_InitSavedFrames(b_fn_12_27C58_fn_12_27C58_SfdMpvFrameWork *work, fn_12_27C58_SfdMpvFrame *frame) {
    int i;
    for (i = 0; i < 2; i++, frame++) {
        sfmpv_InitFrame(frame, &work->fields.view_saved_pair.saved_pair[i]);
    }
}

static inline void sfmpv_InitDecodedFrames(b_fn_12_27C58_fn_12_27C58_SfdMpvFrameWork *work, fn_12_27C58_SfdMpvFrame *frame, int count) {
    int i;
    for (i = 0; i < count; i++, frame++) {
        sfmpv_InitFrame(frame, &work->fields.view_address_table.address_table[i]);
    }
}

static inline int sfmpv_CalcFrameSize(int width, int height) {
    int aligned_width = ((width + 15) / 16) * 16;
    int aligned_height = ((height + 15) / 16) * 16;
    int luma_size = aligned_height * (((aligned_width + 31) / 32) * 32);
    int chroma_size = (aligned_height / 2) * ((((aligned_width / 2) + 31) / 32) * 32);
    return luma_size + chroma_size * 2 + 0x20;
}

static inline void sfmpv_SetPlane(void **buffer, int luma_stride, int chroma_stride, int luma_size, int chroma_size, b_fn_12_27C58_MPVPlaneSet *plane) { plane->fields.view_luma_stride.luma_stride = luma_stride;
    plane->fields.view_chroma_stride.chroma_stride = chroma_stride;
    plane->fields.view_planes.planes[2] = *buffer;
    plane->fields.view_planes.planes[0] = plane->fields.view_planes.planes[2] + luma_size;
    plane->fields.view_planes.planes[1] = plane->fields.view_planes.planes[0] + chroma_size;
}

int fn_12_27C58(fn_12_27C58_SfdHandle *handle, SfdMpvPlaybackSettings *settings) {
    b_fn_12_27C58_fn_12_27C58_SfdMpvFrameWork *work =
        handle->fields.view_transports.transports[2].fields.view_context.context;
    unsigned char *frame_buffer;
    int frame_size;
    int configured_width = work->fields.view_setup_values.setup_values.fields.view_width.width;
    int configured_height = work->fields.view_setup_values.setup_values.fields.view_height.height;
    int width;
    int height;
    int aligned_width;
    int aligned_height;
    int luma_stride;
    int chroma_stride;
    int luma_size;
    int chroma_size;
    int configured_size;
    int requested_count =
        work->fields.view_setup_values.setup_values.fields.view_frame_count.frame_count;
    int frame_count;
    int decoded_count;
    int i;
    unsigned char *reference_buffer;
    fn_12_27C58_SfdMpvFrame *frames = work->fields.view_frames.frames;
    width = settings->fields.view_width.width;
    height = settings->fields.view_height.height;
    aligned_width = ((width + 15) / 16) * 16;
    aligned_height = ((height + 15) / 16) * 16;
    luma_stride = ((aligned_width + 31) / 32) * 32;
    chroma_size = (aligned_height / 2) * (chroma_stride = (((aligned_width / 2) + 31) / 32) * 32);
    luma_size = aligned_height * luma_stride;
    frame_size = luma_size + chroma_size * 2 + 0x20;
    configured_size = sfmpv_CalcFrameSize(configured_width, configured_height);
    if (frame_size * 2 > configured_size * 2) {
        return sflib_RecordError((void *)(fn_12_27C58_SfdHandle *)(handle), 0xFF000F17);
    }
    frame_buffer =
        (unsigned char *)
            work->fields.view_setup_values.setup_values.fields.view_frame_buffer.frame_buffer;
    if (frame_buffer == 0) {
        frame_count = requested_count;
    } else {
        int available_size = requested_count * configured_size;
        int used_size = frame_size;
        for (frame_count = 1; frame_count <= 16; frame_count++) {
            if (used_size > available_size) {
                frame_count--;
                break;
            }
            used_size += frame_size;
        }
        if (frame_count < requested_count) {
            return sflib_RecordError((void *)(fn_12_27C58_SfdHandle *)(handle), 0xFF000F17);
        }
        reference_buffer = (unsigned char *)work->fields.view_setup_values.setup_values.fields
                               .view_reference_buffer.reference_buffer;
        work->fields.view_saved_pair.saved_pair[0] = reference_buffer;
        work->fields.view_saved_pair.saved_pair[1] = reference_buffer + frame_size;
        for (i = 0; i < frame_count; i++) {
            work->fields.view_address_table.address_table[i] = frame_buffer + i * frame_size;
        }
    }
    sfmpv_SetPlane(&work->fields.view_saved_pair.saved_pair[0], luma_stride, chroma_stride,
                   luma_size, chroma_size, &work->fields.view_planes.planes[0]);
    sfmpv_SetPlane(&work->fields.view_saved_pair.saved_pair[1], luma_stride, chroma_stride,
                   luma_size, chroma_size, &work->fields.view_planes.planes[1]);
    if (handle->fields.view_create_config.create_config.fields.view_video_output_format
            .video_output_format == 3) {
        decoded_count = frame_count < 14 ? frame_count : 14;
        work->fields.view_frame_count.frame_count = decoded_count + 2;
        sfmpv_InitSavedFrames(work, frames);
        sfmpv_InitDecodedFrames(work, frames + 2, decoded_count);
        work->fields.view_reference_frames.reference_frames[0] = SFMPVF_AllocFrm(handle);
        work->fields.view_reference_frames.reference_frames[1] = SFMPVF_AllocFrm(handle);
    } else {
        decoded_count = frame_count < 16 ? frame_count : 16;
        work->fields.view_frame_count.frame_count = decoded_count;
        sfmpv_InitDecodedFrames(work, frames, decoded_count);
    }
    return 0;
}


/* --- rel/movie_module/fn_12_27884.c --- */
typedef struct b_fn_12_27884_MovieTimeCode {
    int valid;
    u8 pad_04[0x1C];
    int value;
    int scale;
} b_fn_12_27884_MovieTimeCode;
typedef struct b_fn_12_27884_MovieDecodeTimer {
    u8 pad_00[0x94];
    b_fn_12_27884_MovieTimeCode current;
    u8 pad_bc[0x28];
    b_fn_12_27884_MovieTimeCode output_start;
} b_fn_12_27884_MovieDecodeTimer;
struct b_fn_12_27884_fn_12_27884_Arg0 {
    u8 pad_0[0xCC0];
    b_fn_12_27884_MovieDecodeTimer timer;
    u8 pad_dcc[0x1B30 - 0xDCC];
    u32 unk_1B30;
};
typedef struct b_fn_12_27884_fn_12_27884_Arg0 b_fn_12_27884_MovieModule;
#define I(p, o) (*(int *)((u8 *)(p) + (o)))
#define U(p, o) (*(u32 *)((u8 *)(p) + (o)))
typedef int (*b_fn_12_27884_MovieCallback)(b_fn_12_27884_MovieModule *, int, int, int);

static inline int ready(b_fn_12_27884_MovieModule *movie) {
    b_fn_12_27884_MovieDecodeTimer *timer = &movie->timer;
    b_fn_12_27884_MovieTimeCode *current = &timer->current;
    b_fn_12_27884_MovieTimeCode *output_start = &timer->output_start;
    if (I(movie, 0x2910) < 0) return 0;
    if (output_start->valid != 0) return 0;
    if (UTY_CmpTime(I(movie, 0x2910), I(movie, 0x2914), current->value, current->scale) != 0) return 0;
    return 1;
}
static inline int missing(b_fn_12_27884_MovieModule *movie, int mode) {
    int value;
    switch (mode) {
    case 1: value = I(movie, 0x9a8); break;
    case 2: value = I(movie, 0x9ac); break;
    case 3: value = I(movie, 0x9b0); break;
    default: return 1;
    }
    if (value == 0) return 1;
    return 0;
}

static inline int check_input(b_fn_12_27884_MovieModule *movie, int *input, int mode) {
    int result;
    if (mode != 3) return 0;
    if ((int)SFSET_GetCond((u8 *)movie, 7) != 0) return 0;
    result = MPV_CheckEmptyMacroblocks(input[0], input[1], I(movie, 0x914) * I(movie, 0x918));
    if (0 != result) I(movie, 0x95c)++;
    return result;
}
static inline int pic_state(b_fn_12_27884_MovieModule *movie) {
    void *work = (void *)movie->unk_1B30;
    return I(work, 0x74);
}
static inline int check_state(b_fn_12_27884_MovieModule *movie, int mode) {
    int state = pic_state(movie);
    int result = 0;
    switch (state) {
    case 2:
        if (mode == 2 || mode == 3) result = 1;
        break;
    case 3:
        if (mode == 3) result = 1;
        break;
    case 4:
        result = 0;
        break;
    case 5:
    default:
        break;
    }
    return result;
}
static inline int check_time(b_fn_12_27884_MovieModule *movie, int mode) {
    struct CheckTimeTimer {
        u8 pad_00[0x18];
        b_fn_12_27884_MovieCallback callback;
        u8 pad_1C[0x98];
        int unk_b4;
        int duration;
        u8 pad_BC[0x28];
        int unk_e4;
        u8 pad_E8[0x1C];
        int unk_104;
        u8 pad_108[0x18];
        int unk_120;
    };
    void *data = (void *)movie->unk_1B30;
    int time;
    int duration;
    struct CheckTimeTimer *p = (struct CheckTimeTimer *)((u8 *)movie + 0xcc0);
    b_fn_12_27884_MovieCallback callback;
    int state;
    int value;
    if (p->unk_e4 == 0) time = 0;
    else time = p->unk_120 + (p->unk_b4 - p->unk_104);
    callback = p->callback;
    duration = p->duration;
    if (callback != 0) return callback(movie, mode, time, duration);
    if (mode == 1) SFTIM_UpdateItime(p, time);
    if (mode == 1 || mode == 2) time = SFTIM_GetNextItime(p, time);
    if (SFTIM_GetSpeed(movie) <= 1000 && I(data, 0x84) >= I(movie, 0xa38)) return 0;
    SFTIM_GetTime(movie, &state, &value);
    if (state < 0) return 0;
    time -= duration * I(movie, 0xa48) / I(movie, 0xa4c);
    if (UTY_CmpTime(state, value, time, duration) != 0) return 0;
    I(data, 0x84)++;
    return 1;
}
static inline void update_pic_stat(b_fn_12_27884_MovieModule *movie, void *v0, int skip) {
    void *work = (void *)movie->unk_1B30;
    void *decoder = *(void **)work;
    int state = I(work, 0x74);
    if (I(work, 0xe0) != 0) {
        int a;
        int b;
        MPV_GetLinkFlags(decoder, &a, &b);
        if (a == 0 && b == 1) state = 2;
        if (a == 1) state = 5;
    }
    if (skip == 1) {
        if (I(v0, 0xa4) == 1 || I(v0, 0xa4) == 2) state = 2;
    } else {
        if (state == 2) state = 3;
        else if (state == 3) state = 5;
    }
    I(work, 0x74) = state;
}

int fn_12_27884(b_fn_12_27884_MovieModule *arg0, int *arg1) {
    void *v0;
    int v4;
    int v3;
    v0 = (void *)arg0->unk_1B30;
    if ((int)SFSET_GetCond((u8 *)arg0, 47) == 1) return 1;
    if ((int)SFSET_GetCond((u8 *)arg0, 39) == 1) return 0;
    if (U(v0, 0x130) != 0) return 0;
    v3 = I(v0, 0xa4);
    if (ready(arg0)) v4 = 1;
    else if (missing(arg0, v3)) v4 = 1;
    else if (check_input(arg0, arg1, v3)) v4 = 1;
    else if (check_state(arg0, v3)) v4 = 1;
    else if (check_time(arg0, v3)) v4 = 1;
    else v4 = 0;
    update_pic_stat(arg0, v0, v4);
    return v4;
}

/* --- rel/movie_module/fn_12_27478.c --- */
/* sfmpv_DecodeFrm (sfd_mpv.c, CRI Sofdec), GX layout */

typedef struct b_fn_12_27478_SJ b_fn_12_27478_SJ;
typedef struct b_fn_12_27478_MPVContext b_fn_12_27478_MPVContext;

typedef struct b_fn_12_27478_SfdMpvDecodeTimer {
    unsigned char reserved_000[0x1C];
    SfdMpvTimeCodeSnapshot initial;
    unsigned char reserved_044[0x50];
    SfdMpvTimeCodeSnapshot current;
    unsigned char reserved_0BC[0x28];
    SfdMpvTimeCodeSnapshot output_start;
    unsigned char reserved_10C[0x14];
    int field_120;
} b_fn_12_27478_SfdMpvDecodeTimer;

typedef struct b_fn_12_27478_SfdMpvPictureUserData {
    void *buffer;
    int size;
} b_fn_12_27478_SfdMpvPictureUserData;

typedef struct b_fn_12_27478_SfdMpvFrame {
    int state;
    void *frame_buffer;
    int display_time_value;
    int display_time_scale;
    int field_40;
    int field_44;
    int picture_order;
    int field_4C;
    int field_50;
    b_fn_12_27478_SfdMpvPictureUserData *picture_user_buffer;
    unsigned int picture_info[20];
} b_fn_12_27478_SfdMpvFrame;

typedef struct b_fn_12_27478_MPVPictureInfo {
    int fields_00[6];
    int picture_type;
    int fields_1C[6];
    int field_38;
} b_fn_12_27478_MPVPictureInfo;

typedef struct b_fn_12_27478_MPVFrameBuffers {
    int planes[10];
    int decoded_dct_count;
    int skipped_dct_count;
} b_fn_12_27478_MPVFrameBuffers;

typedef struct b_fn_12_27478_SfdMpvFrameWork {
    b_fn_12_27478_MPVContext *decoder;
    unsigned char reserved_004[0x70];
    int decode_state;
    unsigned char reserved_078[0xC];
    int field_084;
    int field_088;
    b_fn_12_27478_MPVPictureInfo picture_info;
    unsigned char reserved_0C4[0x6C];
    b_fn_12_27478_SfdMpvFrame *pending_frame;
    unsigned char reserved_134[0x790];
    void *picture_buffer;
    int picture_buffer_size;
} b_fn_12_27478_SfdMpvFrameWork;

typedef struct b_fn_12_27478_SfdTimerSummary {
    int fields[8];
} b_fn_12_27478_SfdTimerSummary;

typedef struct b_fn_12_27478_SfdHandle {
    unsigned char reserved_0000[0x38];
    int video_output_format;
    unsigned char reserved_003C[0x918];
    int runtime_field_08;
    int runtime_field_0C;
    unsigned char reserved_095C[0x3C];
    int error_field_0C;
    int error_field_10;
    unsigned char reserved_09A0[0x10];
    int conditions_primary_4;
    unsigned char reserved_09B4[0x30C];
    b_fn_12_27478_SfdMpvDecodeTimer timer_state;
    unsigned char reserved_0DE4[0x11C];
    int latest_time_value;
    int latest_time_scale;
    unsigned char reserved_0F08[0xC28];
    b_fn_12_27478_SfdMpvFrameWork *video_work;
    int video_field_1B34;
    int video_parameter;
    unsigned char reserved_1B3C[0xDDC];
    b_fn_12_27478_SfdTimerSummary timer_summaries[4];
} b_fn_12_27478_SfdHandle;


static inline void sfmpv_SetVofst(b_fn_12_27478_SfdHandle *handle) {
    b_fn_12_27478_SfdMpvDecodeTimer *timer = &handle->timer_state;
    SfdMpvTimeCodeSnapshot *initial = &timer->initial;
    SfdMpvTimeCodeSnapshot *output_start = &timer->output_start;
    int mode;
    SfdMpvTimeCodeSnapshot *current = &timer->current;

    if (output_start->valid == 0) {
        SfdTimeCode timecode = current->timecode;
        b_fn_12_27478_SfdMpvFrameWork *work = handle->video_work;
        int value;
        int scale;

        mode = 0;
        switch (work->decode_state) {
        case 2:
            mode = 1;
            break;
        case 3:
            mode = 1;
            break;
        case 4:
            mode = 0;
            break;
        case 5:
            break;
        default:
            break;
        }
        if (mode == 0 && handle->conditions_primary_4 != 0) {
            timecode.frame_offset = 0;
        }
        SFTIM_Tc2Time(&timecode, &value, &scale);
        output_start->timecode = timecode;
        output_start->value = value - initial->value;
        output_start->scale = scale;
        output_start->valid = 1;
    }
}

static inline int sfmpv_ChkDecRet(b_fn_12_27478_SfdHandle *handle, int result, int consumed, int error_code) {
    int error;
    switch (result) {
    case 0:
        error = 0;
        break;
    case -2:
        if (consumed > 0) {
            error = 0;
        } else {
            error = sflib_RecordError(handle, -2);
        }
        break;
    case -3:
        if (consumed > 0) {
            error = 0;
        } else {
            error = sflib_RecordError(handle, -3);
        }
        break;
    case -1:
    default:
        error = sflib_RecordError(handle, error_code);
        break;
    }
    return error;
}

static inline void sfmpv_SetFrmTime(b_fn_12_27478_SfdHandle *handle, b_fn_12_27478_SfdMpvFrame *frame) {
    b_fn_12_27478_SfdMpvDecodeTimer *timer = &handle->timer_state;
    frame->display_time_scale = timer->current.scale;
    frame->display_time_value = timer->field_120 + (timer->current.value - timer->output_start.value);
    frame->field_4C = timer->current.value;
    frame->field_50 = timer->current.value + timer->field_120;
    if (handle->latest_time_value < frame->display_time_value) {
        handle->latest_time_value = frame->display_time_value;
        handle->latest_time_scale = frame->display_time_scale;
    }
}

int fn_12_27478(b_fn_12_27478_SfdHandle *handle, b_fn_12_27478_SJ *stream) {
    int result;
    int flow_before;
    int consumed;
    b_fn_12_27478_SfdMpvFrameWork *work;
    b_fn_12_27478_MPVContext *decoder;
    b_fn_12_27478_MPVPictureInfo *picture;
    b_fn_12_27478_MPVFrameBuffers buffers;
    b_fn_12_27478_SfdMpvFrame *frame;
    unsigned long long start;
    int error;

    work = handle->video_work;
    picture = &work->picture_info;
    decoder = work->decoder;
    if (fn_12_27224(handle, picture, &buffers, &frame) != 0) {
        return 0;
    }
    if (work->picture_buffer_size > 0) {
        memcpy(frame->picture_user_buffer->buffer, work->picture_buffer, work->picture_buffer_size);
        frame->picture_user_buffer->size = work->picture_buffer_size;
    }
    sfmpv_SetVofst(handle);

    start = UTY_TmrGetTick();
    flow_before = SJRBF_GetFlowCnt(stream, 0, 1);
    result = MPV_DecFrame(decoder, stream, &buffers);
    consumed = SJRBF_GetFlowCnt(stream, 0, 1) - flow_before;
    SFTMR_AddTsum(&handle->timer_summaries[picture->picture_type], UTY_TmrGetTick() - start);
    handle->error_field_0C += buffers.decoded_dct_count;
    handle->error_field_10 += buffers.skipped_dct_count;
    error = sfmpv_ChkDecRet(handle, result, consumed, 0xFF000F06);
    SFBUF_AddRtotSj(handle, handle->video_parameter, consumed);
    if (error != 0) {
        SFMPVF_FreeFrm(frame);
        return error;
    }
    if (consumed > 0) {
        SFMPVF_SetGopStat(handle, 0);
        sfmpv_SetFrmTime(handle, frame);
        frame->picture_order = work->field_088;
        frame->field_40 = buffers.decoded_dct_count;
        frame->field_44 = buffers.skipped_dct_count;
        if (picture->field_38 != 3 && work->pending_frame == 0) {
            work->pending_frame = frame;
        } else {
            work->pending_frame = 0;
        }
        if (work->pending_frame == 0) {
            if (handle->video_output_format == 3 &&
                (picture->picture_type == 1 || picture->picture_type == 2)) {
                SFMPVF_RefStbyFrm(frame);
            } else {
                SFMPVF_StbyFrm(frame);
            }
            MPV_GetDecodeCounts(decoder, &handle->runtime_field_08, &handle->runtime_field_0C);
            SFPLY_AddDecPic(handle, 1, picture->picture_type);
            work->field_084 = 0;
        }
    } else if (work->pending_frame == 0) {
        SFMPVF_FreeFrm(frame);
    }
    return 0;
}

/* --- rel/movie_module/fn_12_27224.c --- */
/* Picture parameters of one decoded frame (copied with it). */
typedef struct MpvFramePicture {
    s32 width;
    s32 height;
    u8 pad_08[0x10];
    s32 picture_type;
    u8 pad_1C[0x34];
} MpvFramePicture;

/* One frame buffer of the frame pool. */
typedef struct MpvFrameBuffer {
    u32 unk_0;
    u8 *pixels;
    u8 pad_08[0x20];
    MpvFramePicture picture;
} MpvFrameBuffer;

/* Plane pointers of one picture: chroma first, then the luma base and the two pitches. */
typedef struct MpvPlanes {
    u8 *cb;
    u8 *cr;
    u8 *y;
    s16 chroma_pitch;
    s16 luma_pitch;
} MpvPlanes;

/* Output of fn_12_27224: the picture to decode into and its reference. */
typedef struct MpvDecodeTarget {
    MpvPlanes current;
    MpvPlanes reference;
    u8 *pixels;
    MpvFramePicture *picture;
    u32 unk_28;
    u32 unk_2C;
} MpvDecodeTarget;

typedef struct MpvFramePool {
    u8 pad_000[0x100];
    u32 current;
    u32 reference;
    MpvPlanes planes[2];
    MpvFrameBuffer *forward;
    MpvFrameBuffer *backward;
    MpvFrameBuffer *fixed;
} MpvFramePool;

typedef struct MpvDecodeHandle {
    u8 pad_000[0x38];
    s32 output_format;
    u8 pad_03C[0x970 - 0x3C];
    s32 no_frame;
    u8 pad_974[0x1B30 - 0x974];
    MpvFramePool *pool;
} MpvDecodeHandle;

/* Row pitch of a plane: the width rounded up to a multiple of 32 bytes. */
static inline s32 mpv_pitch(s32 width) { return (width + 31) / 32 << 5; }

s32 fn_12_27224(MpvDecodeHandle *handle, MpvFramePicture *picture, MpvDecodeTarget *target, MpvFrameBuffer **frame) {
    MpvFramePool *pool;
    MpvPlanes *planes;
    s32 chroma_pitch;
    s32 luma_pitch;
    s32 width_mb;
    s32 height_mb;
    s32 width;
    s32 height;
    s32 luma_size;
    s32 chroma_size;

    pool = handle->pool;
    if (pool->fixed != NULL) {
        *frame = pool->fixed;
    } else {
        *frame = SFMPVF_AllocFrm(handle);
        if (*frame == NULL) {
            handle->no_frame = 1;
            return -1;
        }
    }
    (*frame)->picture = *picture;
    if (handle->output_format == 3) {
        if (picture->picture_type == 1 || picture->picture_type == 2) {
            if (pool->fixed == NULL) {
                SFMPVF_EndRefFrm(pool->forward);
                pool->forward = pool->backward;
                pool->backward = *frame;
            }
        }
        width = picture->width;
        height = picture->height;
        width_mb = (width + 15) / 16;
        width = width_mb << 4;
        luma_pitch = mpv_pitch(width);
        target->current.luma_pitch = luma_pitch;
        chroma_pitch = mpv_pitch(width / 2);
        height_mb = (height + 15) / 16;
        target->current.chroma_pitch = chroma_pitch;
        height = height_mb << 4;
        luma_size = height * luma_pitch;
        target->current.y = pool->forward->pixels;
        target->current.cb = target->current.y + luma_size;
        chroma_size = height / 2 * chroma_pitch;
        target->current.cr = target->current.cb + chroma_size;
        target->reference.luma_pitch = luma_pitch;
        target->reference.chroma_pitch = chroma_pitch;
        target->reference.y = pool->backward->pixels;
        target->reference.cb = target->reference.y + luma_size;
        target->reference.cr = target->reference.cb + chroma_size;
    } else {
        if (picture->picture_type == 1 || picture->picture_type == 2) {
            pool->current ^= 1;
            pool->reference ^= 1;
        }
        planes = pool->planes;
        target->current = planes[pool->current];
        target->reference = planes[pool->reference];
    }
    target->pixels = (*frame)->pixels;
    target->picture = &(*frame)->picture;
    target->unk_28 = 0;
    target->unk_2C = 0;
    handle->no_frame = 0;
    return 0;
}

/* --- rel/movie_module/fn_12_270AC.c --- */
typedef struct b_fn_12_270AC_MovieObject {
    u8 pad_0038[0x38];
    int field_0038;
    u8 pad_003c[0x1af4];
    void *field_1b30;
    u8 pad_1b34[0x38c];
    void *field_1ec0;
} b_fn_12_270AC_MovieObject;


int fn_12_270AC(b_fn_12_270AC_MovieObject *movie) {
    void *movie_data;
    void *movie_slot;
    int result;

    if (SFSET_GetCond(movie, 5) == 0) {
        return 0;
    }

    movie_data = &movie->field_1ec0;
    movie->field_1b30 = movie_data;
    result = fn_12_26D68(movie, movie_data);
    if (result != 0) {
        return result;
    }

    movie_slot = MPV_Create();
    if (movie_slot == 0) {
        return sflib_RecordError(movie, (int)0xff000f0a);
    }

    if (MPV_SetErrCallback(movie_slot, fn_12_26D24, movie) != 0) {
        MPV_Destroy(movie_slot);
        return sflib_RecordError(movie, (int)0xff000f0b);
    }

    MPV_SetCondition(movie_slot, 1, SFSET_GetCond(movie, 0));
    MPV_SetCondition(movie_slot, 2, SFSET_GetCond(movie, 1));
    MPV_SetCondition(movie_slot, 3, 0);
    MPV_SetCondition(movie_slot, 4, 0);
    MPV_SetCondition(movie_slot, 5, 0);
    MPV_SetCondition(movie_slot, 6, movie->field_0038);
    MPV_SetCondition(movie_slot, 7, 0x7fffffff);
    MPV_SetCondition(movie_slot, 8, 0);
    MPV_SetCondition(movie_slot, 9, 0);
    *(void **)movie_data = movie_slot;
    return 0;
}

/* --- rel/movie_module/fn_12_26D68.c --- */

/* 36-byte movie description */
typedef struct b_fn_12_26D68_MovieInfo {
    u32 field00;
    u32 field04;
    u32 field08;
    u32 field0c;
    u32 buf0;      /* 0x10 */
    u32 field14;
    u32 field18;
    s32 count;     /* 0x1c */
    u32 buf1;      /* 0x20 */
} b_fn_12_26D68_MovieInfo;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base
 * (dtk's lbl_12_bss_96A0 covers the first four objects) */

typedef struct b_fn_12_26D68_MovieChannel {
    u32 field00;
    u32 buf;
    u32 field08;
    u32 field0c;
    u32 field10;
    u32 field14;
    u32 field18;
    u32 field1c;
    u32 field20;
    u32 *slot;
    u32 queue[20];
} b_fn_12_26D68_MovieChannel;

typedef struct b_fn_12_26D68_MovieSetup {
    u32 field000;
    b_fn_12_26D68_MovieInfo info;        /* 0x004 */
    u32 pair[2];           /* 0x028 */
    u32 bufs[16];          /* 0x030 */
    u32 field070;
    u32 field074;
    u32 field078;
    u32 field07c;
    u32 field080;
    u32 field084;
    u32 field088;
    u32 queue[20];         /* 0x08c */
    s32 field0dc;
    u32 field0e0;
    s32 field0e4;
    u32 field0e8;
    u32 field0ec;
    u32 field0f0;
    s32 field0f4;
    u32 field0f8;
    s32 field0fc;
    u32 field100;
    u32 field104;
    u8 pad108[0x20];
    u32 field128;
    u32 field12c;
    u32 field130;
    u32 pad134;
    b_fn_12_26D68_MovieChannel ch[16];   /* 0x138 */
    u32 field8b8;
    u32 field8bc;
    u32 field8c0;
    u32 field8c4;
    u32 field8c8;
    u32 slots[16][2];      /* 0x8cc */
} b_fn_12_26D68_MovieSetup;

s32 fn_12_26D68(Sig_fn_12_24A88_MovieObject *movie, b_fn_12_26D68_MovieSetup *setup) {
    s32 i;
    b_fn_12_26D68_MovieChannel *ch;
    u32 *bp;
    u32 j;
    u32 k;
    s32 err;

    /* the pending description: count in range, and when either direct buffer is
     * missing, the pair and every per-stream buffer must be set.  The loop counter
     * is shared with the channel loop below (retail reuses one variable). */
    if ((*(b_fn_12_26D68_MovieInfo *)&lbl_12_bss_96EC).count <= 0 || (*(b_fn_12_26D68_MovieInfo *)&lbl_12_bss_96EC).count > 16) {
        err = -1;
        goto done; /* fzgx-allow: S1 retail joins the four failures on one error value */
    }
    if ((*(b_fn_12_26D68_MovieInfo *)&lbl_12_bss_96EC).buf0 == 0 || (*(b_fn_12_26D68_MovieInfo *)&lbl_12_bss_96EC).buf1 == 0) {
        for (i = 0; i < 2; i++) {
            if (((u32 *)&lbl_12_bss_96E4)[i] == 0) {
                err = -1;
                goto done; /* fzgx-allow: S1 */
            }
        }
        for (i = 0; i < (*(b_fn_12_26D68_MovieInfo *)&lbl_12_bss_96EC).count; i++) {
            if (lbl_12_bss_96A4[i] == 0) {
                err = -1;
                goto done; /* fzgx-allow: S1 */
            }
        }
    }
    err = 0;
done:
    if (err != 0) {
        return sflib_RecordError(movie, 0xff000f15);
    }

    setup->info = *(b_fn_12_26D68_MovieInfo *)&lbl_12_bss_96EC;
    memcpy(setup->pair, ((u32 *)&lbl_12_bss_96E4), 8);
    memcpy(setup->bufs, lbl_12_bss_96A4, 0x40);
    setup->field000 = 0;
    setup->field070 = 0;
    setup->field074 = 5;
    setup->field078 = 0xc0;
    setup->field100 = 0;
    setup->field104 = 1;
    setup->field07c = 0;
    setup->field080 = 0;
    setup->field128 = 0;
    setup->field12c = 0;
    setup->field130 = 0;
    for (i = 0, bp = (u32 *)setup, ch = setup->ch; i < 16; i++, bp++, ch++) {
        ch->field00 = 0;
        ch->buf = bp[12];
        ch->field08 = 0;
        ch->field0c = 1;
        ch->field10 = 0;
        ch->field14 = 0;
        ch->field18 = 0;
        ch->field1c = 0;
        ch->field20 = 0;
        UTY_MemsetD(ch->queue, -1, 0x14);
    }
    setup->field084 = 0;
    setup->field088 = 0;
    UTY_MemsetD(setup->queue, -1, 0x14);
    setup->field0dc = -1;
    setup->field0e0 = 0;
    setup->field0e4 = 0x7fffffff;
    setup->field0e8 = 0;
    setup->field0ec = 0;
    setup->field0f0 = 0;
    setup->field0f4 = -1;
    setup->field0f8 = 0;
    setup->field0fc = -1;
    setup->field8b8 = 0;
    setup->field8bc = 0;
    setup->field8c0 = 0;
    setup->field8c4 = 0;
    setup->field8c8 = 0;
    for (j = 0; j < 16; j++) {
        setup->slots[j][0] = 0;
        setup->slots[j][1] = 0;
    }
    for (k = 0; k < 16; k++) {
        setup->ch[k].slot = setup->slots[k];
    }
    return 0;
}

/* --- rel/movie_module/fn_12_26D24.c --- */
typedef void (*b_fn_12_26D24_Sig_fn_12_24A88_MovieCallback)(void *, s32);

typedef struct b_fn_12_26D24_Sig_fn_12_24A88_MovieObject {
    u8 pad_0000[0x48];
    s32 state;
    u8 pad_004c[0x940];
    b_fn_12_26D24_Sig_fn_12_24A88_MovieCallback callback;
    void *callback_context;
    s32 callback_data;
} b_fn_12_26D24_Sig_fn_12_24A88_MovieObject;


void fn_12_26D24(b_fn_12_26D24_Sig_fn_12_24A88_MovieObject *movie, s32 code) {
    switch (code) {
    case -3:
    case -2:
    case 0:
        break;
    default:
        sflib_RecordError(movie, code);
        break;
    }
}

/* --- rel/movie_module/fn_12_26C2C.c --- */

struct Copy8 {
    u32 a[2];
};

struct Copy28 {
    u32 a[7];
};


int fn_12_26C2C(fn_12_26C2C_MovieModule *module) {
    u32 *globals;
    MovieEntry *entry;
    void *movie;
    u32 value1;
    u32 value0;

    globals = &lbl_12_bss_96A0;
    entry = module->entry;
    movie = entry->data;
    if (movie == 0) {
        return 0;
    }

    *(struct Copy8 *)&globals[19] = *(struct Copy8 *)&entry->field04;
    *(struct Copy28 *)&globals[21] = *(struct Copy28 *)&entry->field0c;
    memcpy(&globals[17], &entry->field28, 8);
    memcpy(&globals[1], entry->payload, 0x40);

    if (MPV_Destroy(movie) != 0) {
        return sflib_RecordError(module, 0xff000f0c);
    } else {
        entry->data = 0;
        return 0;
    }
}

/* --- rel/movie_module/fn_12_26C24.c --- */
// fn_12_26C24: returns a constant.
int fn_12_26C24(void) {
    return 0;
}

/* --- rel/movie_module/fn_12_26C1C.c --- */
// fn_12_26C1C: returns a constant.
int fn_12_26C1C(void) {
    return 0;
}

typedef struct fn_12_26C0C_SfdHandle fn_12_26C0C_SfdHandle;

typedef struct fn_12_26C0C_SfdTransportState {
    union {
        unsigned char padding_extent[68];
        struct {
            unsigned char padding_context[8];
            void *context;
        } fn_12_26C0C_view_context;
    } fn_12_26C0C_fields;
} fn_12_26C0C_SfdTransportState;

struct fn_12_26C0C_SfdHandle {
    union {
        unsigned char padding_extent[13720];
        struct {
            unsigned char padding_transports[6816];
            fn_12_26C0C_SfdTransportState transports[9];
        } fn_12_26C0C_view_transports;
    } fn_12_26C0C_fields;
};

static inline int sfmpv_StopSub(fn_12_26C0C_SfdHandle *handle) {
    int result;
    result = 0;
    if (handle->fn_12_26C0C_fields.fn_12_26C0C_view_transports.transports[2].fn_12_26C0C_fields.fn_12_26C0C_view_context.context == 0) {
        result = 0;
    }
    return result;
}

int fn_12_26C0C(fn_12_26C0C_SfdHandle *handle) { return sfmpv_StopSub(handle); }

/* --- rel/movie_module/fn_12_26C04.c --- */
// fn_12_26C04: returns a constant.
int fn_12_26C04(void) {
    return 0;
}

/* --- rel/movie_module/fn_12_26BDC.c --- */
/* --- rel/movie_module/fn_12_26BDC.c --- */

void fn_12_26BDC(void *arg) {
    sflib_RecordError((void *)(void *)(arg), 0xff000f0d);
}

/* --- rel/movie_module/fn_12_26BB4.c --- */

void fn_12_26BB4(int arg0) {
    sflib_RecordError((void *)arg0, 0xff000f0d);
}

/* --- rel/movie_module/fn_12_26B18.c --- */
typedef struct fn_12_26B18_MovieObject {
    unsigned char pad_0[0xef8];
    int field_ef8;
    int field_efc;
} fn_12_26B18_MovieObject;


int fn_12_26B18(fn_12_26B18_MovieObject *movie, fn_12_26B18_MovieData **out) {
    int local;
    fn_12_26B18_MovieData *data;

    if (SFMPVF_GetNumFrm(movie) == -1) {
        *out = 0;
        return 0;
    }

    data = SFMPVF_HoldFrm(movie, &local);
    if (data == 0) {
        *out = 0;
        return 0;
    }

    fn_12_269E4( (struct fn_12_269E4_Arg0 *)(void *)(movie), (struct fn_12_269E4_Arg1 *)(fn_12_26B18_MovieData *)(data), (struct fn_12_269E4_Arg2 *)(fn_12_26B18_MovieData **)(out));
    movie->field_ef8 = (*out)->field_14;
    movie->field_efc = (*out)->field_18;
    return 0;
}

/* --- rel/movie_module/fn_12_269E4.c --- */


void fn_12_269E4(struct fn_12_269E4_Arg0 *arg0, struct fn_12_269E4_Arg1 *arg1, struct fn_12_269E4_Arg2 *arg2) {
    struct {
        u8 pad_0[0x70];
        u32 unk_70;
    } *v1;
    SfdMpvFrameEntry *entry;
    entry = (SfdMpvFrameEntry *)arg0->unk_1138[arg0->unk_1B3C].unk_28;
    v1 = (void *)arg0->unk_1B30;
    arg2->unk_0 = &entry->info;
    entry->state = 1;
    v1->unk_70 = (u32)arg1;
    arg2->unk_0->unk_0 = arg1->unk_28;
    arg2->unk_0->unk_4 = arg1->unk_2C;
    arg2->unk_0->unk_8 = arg1->unk_30;
    arg2->unk_0->unk_C = arg1->unk_34;
    arg2->unk_0->unk_10 = arg1->unk_40;
    arg2->unk_0->unk_14 = arg1->unk_8;
    arg2->unk_0->unk_18 = arg1->unk_C;
    arg2->unk_0->unk_1C = arg0->unk_38;
    arg2->unk_0->unk_20 = arg1->unk_4;
    arg2->unk_0->unk_24 = arg1->unk_10;
    arg2->unk_0->unk_28 = arg1->unk_14;
    arg2->unk_0->unk_2C = arg1->unk_18;
    arg2->unk_0->unk_30 = arg1->unk_1C;
    arg2->unk_0->unk_34 = arg1->unk_20;
    arg2->unk_0->unk_38 = arg1->unk_24;
    arg2->unk_0->unk_3C = arg1->unk_5C;
    arg2->unk_0->unk_40 = arg1->unk_60;
    arg2->unk_0->unk_44 = arg1->unk_64;
    arg2->unk_0->unk_48 = arg1->unk_68;
    arg2->unk_0->unk_4C = arg1->unk_6C;
    arg2->unk_0->unk_50 = arg1->unk_70;
    arg2->unk_0->unk_54 = arg1->unk_74;
}


/* --- rel/movie_module/fn_12_2692C.c --- */
/* --- rel/movie_module/fn_12_2692C.c --- */

typedef struct Fn12_2692CObj {
    u8 pad_0[0x1b30];
    void *unk_1B30;
    u8 pad_1B34[0x8];
    int unk_1B3C;
} Fn12_2692CObj;

int fn_12_2692C(void *arg0, void *arg1) {
    u8 local[8];
    Fn12_2692CObj *obj = (Fn12_2692CObj *)arg0;
    int index;
    void *context;
    void *entry;
    int result;

    sflib_Unlock(local);
    index = obj->unk_1B3C;
    context = obj->unk_1B30;
    entry = (u8 *)arg0 + index * 0x74;
    entry = *(void **)((u8 *)entry + 0x1160);
    if (*(int *)entry != 1) {
        result = sflib_RecordError((void *)(fn_12_267C0_2_MovieObject *)(arg0), 0xff000f0e);
    } else if ((u8 *)entry + 4 != (u8 *)arg1) {
        result = sflib_RecordError((void *)(fn_12_267C0_2_MovieObject *)(arg0), 0xff000f0f);
    } else {
        *(int *)entry = 0;
        SFMPVF_EndDrawFrm(*(void **)((u8 *)context + 0x70));
        result = 0;
    }
    sflib_Lock(local);
    return result;
}

/* --- rel/movie_module/SFMPV_Seek.c --- */

/* Decodes the sequence header that the seek work keeps. */
static inline int sfmpv_SeekVhdr(fn_12_267C0_2_MovieObject *self, int *restored) {
    fn_12_267C0_2_MovieState *state = self->state;
    MovieData *cache;
    SfdMpvRawHeader *raw_header;
    void *decoder;
    fn_12_28CC4_SJCK header;
    s32 consumed;

    if (self->movie == 0) {
        cache = 0;
    } else if (state->field_0088 > 0) {
        cache = 0;
    } else {
        cache = (MovieData *)((u8 *)self->movie + 0xac4);
    }
    if (cache == 0) {
        return 0;
    }
    if (cache->ready == 0) {
        return 0;
    }
    decoder = state->field_0000;
    self->blob = cache->blob;
    raw_header = &cache->raw_header;
    header.data = raw_header->data;
    header.len = raw_header->size;
    if (MPVHDEC_DecHeaderMem(decoder, &header, &consumed) != 0) {
        return sflib_RecordError(self, 0xff000f1b);
    }
    *restored = 1;
    return 0;
}

int SFMPV_Seek(fn_12_267C0_2_MovieObject *self) {
    int restored = 0;
    fn_12_267C0_2_MovieState *state = self->state;
    int result;

    result = sfmpv_SeekVhdr(self, &restored);
    if (result != 0) {
        return result;
    }
    state->field_0074 = 2;
    if (restored == 0 || SFSET_GetCond((fn_12_270AC_2_MovieObject *)self, 0x30) == 0) {
        state->field_0078 = 0xc0;
    } else {
        state->field_0078 = 0xc8;
    }
    return 0;
}

void (*const lbl_12_rodata_BD8[14])(void) = {
    (void (*)(void))fn_12_2A34C,
    (void (*)(void))fn_12_2A328,
    (void (*)(void))fn_12_2A308,
    (void (*)(void))fn_12_270AC,
    (void (*)(void))fn_12_26C2C,
    (void (*)(void))fn_12_26C24,
    (void (*)(void))fn_12_26C1C,
    (void (*)(void))fn_12_26C0C,
    (void (*)(void))fn_12_26C04,
    (void (*)(void))fn_12_26BDC,
    (void (*)(void))fn_12_26BB4,
    (void (*)(void))fn_12_26B18,
    (void (*)(void))fn_12_2692C,
    (void (*)(void))SFMPV_Seek
};
