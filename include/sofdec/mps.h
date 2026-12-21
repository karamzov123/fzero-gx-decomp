#ifndef SOFDEC_MPS_H
#define SOFDEC_MPS_H

#include "types.h"

/* CRI MPS (MPEG system decoder), GX version. Names come from the CC0 MK Deception reconstruction of a
 * later version; the layout is GX's (time stamps are 32-bit). */

typedef void (*MpsErrorFn)(void *object, int error);

typedef struct MpsPackHeader {
    int scr;
    int is_mpeg1;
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
    int field_0C;
    int field_10;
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

int mps_decode_stream(MpsHandle *handle, const u8 *data, int size, int *consumed, int *header_flags); /* MPS_DecHd */
int MPS_ClassifyStartCodeExact(const u8 *data);                                      /* MPS_CheckDelim */
int MPS_GetValuesAtA0(MpsHandle *handle, MpsPacketHeader *header);          /* MPS_GetPketHd */
int MPS_GetValuesAt20(MpsHandle *handle, MpsSystemHeader *header);          /* MPS_GetLastSysHd */
int MPS_GetValuesAt40Indexed(MpsHandle *handle, MpsSystemHeader *header, int index); /* MPS_GetSysHd */
int MPS_GetValuesAt14(MpsHandle *handle, MpsPackHeader *header);            /* MPS_GetPackHd */
int mps_free_handle(MpsHandle *handle);                                   /* MPS_Destroy */
MpsHandle *mps_alloc_handle(void);                                         /* MPS_Create */
int mps_set_error_callback(MpsHandle *handle, MpsErrorFn callback, void *object); /* MPS_SetErrFn */
void mps_shutdown(void);                                               /* MPS_Finish */
int mps_init(int handle_count, void *work);                        /* MPS_Init */

#endif
