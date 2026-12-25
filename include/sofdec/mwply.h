#ifndef SOFDEC_MWPLY_H
#define SOFDEC_MWPLY_H

#include "types.h"
#include "sofdec/sj.h"
#include "sofdec/mwsst.h"
#include "sofdec/sfd_frame.h"

/* CRI MWPLY (Sofdec middleware player), GX version 2.73. Names come from the library's messages
 * and from the CC0 MK Deception reconstruction of a later version; the layout is GX's. */

typedef struct SfdHandle SfdHandle;
struct SFXHandle;
typedef struct ADXStream ADXStream;
typedef struct LSCObject LSCObject;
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



/* Frame information that mwPlyGetCurFrm gives to the game. */
typedef struct MwsFrame {
    void *buffer;
    int buffer_format;
    int width;
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int picture_type;
    int frame_rate;
    int total_frame_number;
    int total_time_value;
    int display_time_scale;
    int concat_count;
    int movie_frame_number;
    int movie_time_value;
    int error_count;
    int recovered_count;
    u8 *picture_user_data;
    int picture_user_size;
    int frame_type;
} MwsFrame;

/* Playback statistics that mwPlyGetPlyInf gives to the game. */
typedef struct MwsPlyInf {
    int drop_frames;
    int skip_decode;
    int skip_display;
    int skip_empty_b;
    int buffer_pause_count;
} MwsPlyInf;

typedef struct MwsCreateParams {
    int file_type;
    int maximum_bps;
    int width;
    int height;
    int frame_count;
    int stream_count;
    void *work;
    int work_size;
    int composition_mode;
    int buffer_format;
    int copied_word_28;
    int copied_word_2C;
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
    LSCObject *loader;
    int composition_mode;
    int frame_sync;
    int flow_limit;
    int sleeping_server;
    int in_mwply_server;
    int in_sfd_server;
    int decoder_server_active;
    int unread_one;
    s8 concat_play;
    s8 terminating_supply;
    s8 paused;
    s8 cleared_byte;
    int entry_count;
    SfdVideoFrameInfo *current_frame;
    int frames_obtained;
    int frames_released;
    int frames_skipped_display;
    int frame_structure;
    int chroma_format;
    int progressive_frame;
    int copied_word_48;
    int copied_word_4C;
    int chroma_position_h;
    int chroma_position_v;
    int cleared_frame_word;
    struct SFXHandle *sfx;
    void *composition_work;
    int composition_work_size;
    int sfh_analyzed;
    int sfh_color_adjustment;
    MwsPictureUserConfig internal_picture_user;
    u8 unused_after_internal_picture_user[12];
    MwsPictureUserConfig *picture_user;
    struct MwsPictureUserWork *picture_user_buffer;
    int picture_user_capacity;
    void *picture_user_data;
    int picture_user_size;
    SJ *additional_info_sj;
    void *additional_info_buffer;
    int additional_info_buffer_size;
    void *additional_info_copy;
    int unused_after_additional_info;
    int previous_concat_count;
    int tag_state;
    u8 *tag_data;
    int tag_size;
    int unused_after_tag_size;
    char *filename;
    int filename_capacity;
    int start_requested;
    void *file_directory;
    int file_offset;
    int file_sectors;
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
    u8 unused_tail[0x24];
};

typedef struct MwsLibraryWork {
    int cleared_word;
    float frame_rate;
    int display_cycle;
    int display_latency;
    int server_mode;
    u8 unused_after_server_mode[0x10];
    int sleeping_server;
    MwsMallocFn malloc_fn;
    MwsFreeFn free_fn;
    void *allocator_object;
    u8 unused_after_allocator_object[4];
    int use_picture_user_data;
    int pause_border;
    MwsServerBorderFn enter_server;
    void *enter_server_object;
    MwsServerBorderFn leave_server;
    void *leave_server_object;
    u8 unused_after_leave_server_object[4];
    int server_lock;
    int vsync_lock;
    u8 unused_after_vsync_lock[8];
    int error_code;
    MwsPlayer players[8];
} MwsLibraryWork;

typedef struct MwsInitParam {
    float frame_rate;
    int display_cycle;
    int display_latency;
    int server_mode;
    int reserved[4]; /* the game clears 0x20 bytes */
} MwsInitParam;

extern int mwsfd_init_flag; /* mwsfd_init_flag */

void MWSFSVM_Error(const char *format, ...);
MwsLibraryWork *MWSFLIB_GetLibWorkPtr(void);      /* MWSFLIB_GetLibWorkPtr */
int MWSFLIB_SetErrCode(int error);             /* MWSFLIB_SetErrCode */
int MWSFD_IsEnableHndl(MwsPlayer *player);     /* MWSFD_IsEnableHndl */
void MWSFD_SetCond(MwsPlayer *player, int condition, intptr_t value); /* MWSFD_SetCond */
SfdHandle *mwPlyGetSfdHn(MwsPlayer *player); /* mwPlyGetSfdHn */
void mwSfdStopDec(MwsPlayer *player); /* mwSfdStopDec */
void mwSfdPause(MwsPlayer *player, int paused);
void mwSfdDestroy(void *handle);

#endif
