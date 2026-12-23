#ifndef SOFDEC_MWPLY_H
#define SOFDEC_MWPLY_H

#include "types.h"
#include "sofdec/sj.h"
#include "sofdec/mwsst.h"

/* CRI MWPLY (Sofdec middleware player), GX version 2.73. Names come from the library's messages
 * and from the CC0 MK Deception reconstruction of a later version; the layout is GX's. */

typedef struct SfdHandle SfdHandle;
typedef struct SFXHandle SFXHandle;
typedef struct ADXStream ADXStream;
typedef struct LSC LSC;
typedef struct MwsPlayer MwsPlayer;

typedef void *(*MwsMallocFn)(void *object, int size);
typedef void (*MwsFreeFn)(void *object, void *memory);
typedef void (*MwsServerBorderFn)(void *object);

typedef struct MwsPlyInterface {
    void *reserved_00[3];
    void (*exec_vsync)(void);
    int (*exec_server)(MwsPlayer *player);
    void (*destroy)(void *handle);
    void (*start_fname)(MwsPlayer *player, const char *filename);
    void (*stop)(MwsPlayer *player);
    int (*get_stat)(MwsPlayer *player);
    void (*get_time)(MwsPlayer *player, s32 *value, s32 *scale);
    void (*pause)(MwsPlayer *player, int paused);
    void (*set_out_vol)(MwsPlayer *player, int volume);
    int (*get_out_vol)(MwsPlayer *player);
    void (*set_out_pan)(MwsPlayer *player, int channel, int pan);
    int (*get_out_pan)(MwsPlayer *player, int channel);
    void (*start_sj)(MwsPlayer *player, SJ *sj);
    void (*start_mem)(MwsPlayer *player, void *data, int size);
} MwsPlyInterface;

/* Picture user data of one decoded picture. */
typedef struct MwsPictureUserData {
    u8 *data;
    int size;
} MwsPictureUserData;

typedef struct SfdVideoFrameInfo {
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int picture_type;
    int display_time_value;
    int display_time_scale;
    int output_format;
    void *frame_buffer;
    int field_24;
    int field_28;
    int picture_order;
    int field_30;
    int field_34;
    MwsPictureUserData *picture_user;
    int structure;
    int field_40;
    int field_44;
    int field_48;
    int field_4C;
    int field_50;
    int field_54;
} SfdVideoFrameInfo;

/* Frame information that mwPlyGetCurFrm gives to the game. */
typedef struct MwsFrame {
    void *buffer;
    int structure;
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int picture_type;
    int frame_rate;
    int display_time;
    int display_time_source;
    int display_time_scale;
    int picture_order;
    int presentation_time;
    int presentation_source;
    int field_38;
    int field_3C;
    u8 *picture_user_data;
    int picture_user_size;
    int display_mode;
} MwsFrame;

typedef struct MwsCreateParams {
    int file_type;
    int maximum_bps;
    int width;
    int height;
    int frame_count;
    int decoder_count;
    void *work;
    int work_size;
    int composition_mode;
    int buffer_format;
    int field_28;
    int field_2C;
} MwsCreateParams;

typedef struct MwsPictureUserConfig {
    void *buffer;
    int buffer_size;
    int element_size;
} MwsPictureUserConfig;

struct MwsPlayer {
    const MwsPlyInterface *interface;
    int used;
    int status;
    MwsCreateParams create;
    int playback_mode;
    SfdHandle *sfd;
    ADXStream *stream;
    void *adxt;
    LSC *loader;
    int field_050;
    int frame_sync;
    int flow_limit;
    int sleeping_server;
    int in_mwply_server;
    int in_sfd_server;
    int decoder_server_active;
    int field_06C;
    s8 concat_play;
    s8 terminating_supply;
    s8 paused;
    s8 field_073;
    int entry_count;
    SfdVideoFrameInfo *current_frame;
    int frames_obtained;
    int frames_released;
    int frames_skipped_display;
    int frame_structure;
    int chroma_format;
    int frame_field_44;
    int frame_field_48;
    int frame_field_4C;
    int chroma_position_h;
    int chroma_position_v;
    int frame_field_0A4;
    SFXHandle *sfx;
    void *composition_work;
    int composition_work_size;
    int sfh_analyzed;
    int sfh_color_adjustment;
    MwsPictureUserConfig internal_picture_user;
    u8 unknown_0C8[12];
    MwsPictureUserConfig *picture_user;
    void *picture_user_buffer;
    int picture_user_capacity;
    void *picture_user_data;
    int picture_user_size;
    SJ *additional_info_sj;
    void *additional_info_buffer;
    int additional_info_buffer_size;
    void *additional_info_copy;
    int field_0F8;
    int previous_picture_order;
    int tag_state;
    u8 *tag_data;
    int tag_size;
    int field_10C;
    char *filename;
    int filename_capacity;
    int start_requested;
    int file_offset;
    int file_length;
    int file_end_position;
    SJ *supply_sj;
    SJ *input_sj;
    void *input_buffer;
    int input_buffer_size;
    int input_buffer_extra_size;
    int supply_mode;
    void *supply_buffer;
    int supply_buffer_size;
    int supply_buffer_extra_size;
    SJ *memory_sj;
    void *memory_buffer;
    int memory_buffer_size;
    u8 *arena;
    u32 arena_size;
    u8 *arena_cursor;
    u32 arena_used;
    int allocation_count;
    void *allocations[32];
    MwsStHandle sound;
    u8 unknown_204[0x24];
};

typedef struct MwsLibraryWork {
    int field_00;
    float frame_rate;
    int video_frequency;
    int frame_pool;
    int server_mode;
    u8 unknown_014[0x10];
    int sleeping_server;
    MwsMallocFn malloc_fn;
    MwsFreeFn free_fn;
    void *allocator_object;
    u8 unknown_034[4];
    int use_picture_user_data;
    int pause_border;
    MwsServerBorderFn enter_server;
    void *enter_server_object;
    MwsServerBorderFn leave_server;
    void *leave_server_object;
    u8 unknown_050[4];
    int server_lock;
    int vsync_lock;
    u8 unknown_05C[8];
    int error_code;
    MwsPlayer players[8];
} MwsLibraryWork;

typedef struct MwsInitParam {
    float frame_rate;
    int video_frequency;
    int frame_pool;
    int server_mode;
} MwsInitParam;

extern int lbl_12_bss_1B9DC; /* mwsfd_init_flag */

void MWSFSVM_Error(const char *format, ...);
MwsLibraryWork *MWSFLIB_GetLibWorkPtr(void);      /* MWSFLIB_GetLibWorkPtr */
int MWSFLIB_SetErrCode(int error);             /* MWSFLIB_SetErrCode */
int MWSFD_IsEnableHndl(MwsPlayer *player);     /* MWSFD_IsEnableHndl */
void MWSFD_SetCond(MwsPlayer *player, int condition, int value); /* MWSFD_SetCond */
SfdHandle *mwPlyGetSfdHn(MwsPlayer *player); /* mwPlyGetSfdHn */
void mwSfdStopDec(MwsPlayer *player); /* mwSfdStopDec */
void mwSfdPause(MwsPlayer *player, int paused);
void mwSfdDestroy(void *handle);

#endif
