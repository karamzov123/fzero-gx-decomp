#ifndef SOFDEC_MPS_H
#define SOFDEC_MPS_H

#include "sofdec/mwply.h"
#include "types.h"

/* CRI MPS (MPEG system decoder), GX version. Names come from the CC0 MK Deception reconstruction of a
 * later version; the layout is GX's (time stamps are 32-bit). */

typedef void (*MpsErrorFn)(void *object, int error);

typedef struct MpsPackHeader {
    int is_mpeg1;
    int scr;
    int mux_rate;
} MpsPackHeader;

typedef struct MpsSystemHeader {
    int header_length;
    int rate_bound;
    int audio_bound;
    int video_bound;
    int fixed_flag;
    int csps_flag;
    int audio_lock_flag;
    int video_lock_flag;
} MpsSystemHeader;

typedef struct MpsPacketHeader {
    int stream_id;
    int stream_type;
    int stream_index;
    int packet_length;
    int std_buffer_size;
    int pts;
    int dts;
    int payload_length;
} MpsPacketHeader;

typedef struct MpsHandle {
    int state;
    MpsErrorFn error_callback;
    void *error_object;
    int error;
    int packet_length_bytes;
    MpsPackHeader pack_header;
    MpsSystemHeader last_system_header;
    MpsSystemHeader system_headers[3];
    MpsPacketHeader packet_header;
} MpsHandle;

typedef struct MpsLibWork {
    MpsErrorFn error_callback;
    void *error_object;
    int error;
    int handle_count;
    MpsHandle handles[1];
} MpsLibWork;

/* Classes of start codes (MPS_CheckDelim, MPS_DecHd). */
#define MPS_DELIM_PACK 0x10000
#define MPS_DELIM_SYSHD 0x20000
#define MPS_DELIM_PKET 0x40000
#define MPS_DELIM_END 0x80000

int MPS_DecHd(MpsHandle *handle, const u8 *data, int size, int *consumed, int *header_flags); /* MPS_DecHd */
int MPS_CheckDelim(const u8 *data);                                      /* MPS_CheckDelim */
int MPS_GetPketHd(MpsHandle *handle, MpsPacketHeader *header);          /* MPS_GetPketHd */
int MPS_GetLastSysHd(MpsHandle *handle, MpsSystemHeader *header);          /* MPS_GetLastSysHd */
int MPS_GetSysHd(MpsHandle *handle, MpsSystemHeader *header, int index); /* MPS_GetSysHd */
int MPS_GetPackHd(MpsHandle *handle, MpsPackHeader *header);            /* MPS_GetPackHd */
int MPS_Destroy(MpsHandle *handle);
MpsHandle *MPS_Create(void);
int MPS_SetErrFn(MpsHandle *handle, MpsErrorFn callback, SfdHandle *object); /* MPS_SetErrFn */
void MPS_Finish(void);
int MPS_Init(int handle_count, void *work);
/* rel/movie_module/mps_dec.c */
void mps_dec_init_noop(void);
void mps_dec_finish_noop(void);
/* rel/movie_module/mps_del.c */
s32 MPS_ClassifyStartCode(const u8 *data);
/* rel/movie_module/mps_get.c */
void mps_get_init_noop(void);
void mps_get_finish_noop(void);
/* rel/movie_module/mps_lib.c */
int mps_set_error(MpsHandle *handle, int error);
intptr_t mps_check_handle_invalid(MpsHandle *handle);

#endif
