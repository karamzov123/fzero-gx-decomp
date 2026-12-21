#include "types.h"
#include "msl/string.h"

extern void SJCRS_Unlock(void);
extern void SJCRS_Lock(void);
extern void SJERR_CallErr(const char *message);
/* read through a volatile lvalue so the access is not optimised away */
const char *const volatile sj_build = "\nSJ/GC Ver.6.14 Build:May  9 2003 17:10:13\n";

typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

typedef struct SJ SJ;

typedef struct SJInterface SJInterface;

typedef void (*SJErrorCallback)(void *object, int error);

struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

struct SJ {
    const SJInterface *interface;
};

const u8 lbl_80092330[16] __attribute__((aligned(16))) = {
    0x3BU, 0x9AU, 0x9EU, 0x81U, 0x0DU, 0xBBU, 0x11U, 0xD2U,
    0xA6U, 0xBFU, 0x44U, 0x45U, 0x53U, 0x54U, 0x00U, 0x00U
};

/* A ring buffer stream joint (CRI SJ, version 6.14): the buffer plus `extra_size` bytes past its end that mirror its
 * start, so a chunk that wraps can be read in one piece. Channel 0 is the free space, channel 1 the data. */
typedef struct SJRingBuffer {
    const SJInterface *interface;
    s32 used;
    const u8 *uuid;
    s32 data_size;
    s32 free_size;
    s32 write_position;
    s32 read_position;
    u8 *buffer;
    s32 buffer_size;
    s32 extra_size;
    s32 flow_count[2][2];
    SJErrorCallback error_callback;
    void *error_object;
} SJRingBuffer;

#ifdef __MWERKS__
typedef char SJRingBufferSizeCheck[sizeof(SJRingBuffer) == 0x40 ? 1 : -1];
#endif

extern SJRingBuffer lbl_8018B2A4[256];
extern s32 lbl_8018B2A0;

void SJRBF_Error(void *object, int error);

int SJRBF_GetFlowCnt(SJ *sj, int channel, int counter) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;
    int flow_count;

    flow_count = ring->flow_count[channel][counter];
    return flow_count;
}

int SJRBF_GetXtrSize(SJ *sj) {
    return ((SJRingBuffer *)sj)->extra_size;
}

int SJRBF_GetBufSize(SJ *sj) {
    return ((SJRingBuffer *)sj)->buffer_size;
}

u8 *SJRBF_GetBufPtr(SJ *sj) {
    return ((SJRingBuffer *)sj)->buffer;
}

int SJRBF_IsGetChunk(SJ *sj, int channel, int size, int *available) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;
    s32 chunk_size;

    SJCRS_Lock();
    if (channel == 0) {
        chunk_size = ring->buffer_size - ring->write_position + ring->extra_size;
        if (ring->free_size < chunk_size) {
            chunk_size = ring->free_size;
        }
        channel = chunk_size < size ? chunk_size : size;
    } else if (channel == 1) {
        chunk_size = ring->buffer_size - ring->read_position + ring->extra_size;
        if (ring->data_size < chunk_size) {
            chunk_size = ring->data_size;
        }
        channel = chunk_size < size ? chunk_size : size;
    } else {
        channel = 0;
        if (ring->error_callback != 0) {
            ring->error_callback(ring->error_object, -3);
        }
    }
    *available = channel;
    SJCRS_Unlock();
    return !(size - channel);
}

void SJRBF_UngetChunk(SJ *sj, int channel, SJCK *chunk) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;
    int position;
    int chunk_position;

    if (chunk->len <= 0 || chunk->data == 0) {
        return;
    }
    SJCRS_Lock();
    if (channel == 0) {
        position = (ring->write_position + ring->buffer_size - chunk->len) % ring->buffer_size;
        chunk_position = (chunk->data - ring->buffer) % ring->buffer_size;
        if (position == chunk_position) {
            ring->write_position = position;
            ring->free_size += chunk->len;
        } else if (ring->error_callback != 0) {
            ring->error_callback(ring->error_object, -3);
        }
        ring->flow_count[0][0] -= chunk->len;
    } else if (channel == 1) {
        position = (ring->read_position + ring->buffer_size - chunk->len) % ring->buffer_size;
        chunk_position = (chunk->data - ring->buffer) % ring->buffer_size;
        if (position == chunk_position) {
            ring->read_position = position;
            ring->data_size += chunk->len;
        } else if (ring->error_callback != 0) {
            ring->error_callback(ring->error_object, -3);
        }
        ring->flow_count[1][0] -= chunk->len;
    } else {
        chunk->len = 0;
        chunk->data = 0;
        if (ring->error_callback != 0) {
            ring->error_callback(ring->error_object, -3);
        }
    }
    SJCRS_Unlock();
}

void SJRBF_PutChunk(SJ *sj, int channel, SJCK *chunk) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;

    if (chunk->len <= 0 || chunk->data == 0) {
        return;
    }
    SJCRS_Lock();
    if (channel == 1) {
        ring->data_size += chunk->len;
        {
            int offset = chunk->data - ring->buffer;
            if (offset < ring->extra_size) {
                int length = ring->extra_size - offset;
                if (chunk->len < length) {
                    length = chunk->len;
                }
                {
                    u8 *mirror = (u8 *)offset + (int)ring->buffer;
                    mirror = (u8 *)ring->buffer_size + (int)mirror;
                    memcpy(mirror, chunk->data, length);
                }
            }
        }
        {
            int end = chunk->data - ring->buffer + chunk->len;
            if (end > ring->buffer_size) {
                int length = end - ring->buffer_size;
                if (chunk->len < length) {
                    length = chunk->len;
                }
                memcpy(ring->buffer, ring->buffer + (end - length), length);
            }
        }
        ring->flow_count[1][1] += chunk->len;
    } else if (channel == 0) {
        ring->free_size += chunk->len;
        ring->flow_count[0][1] += chunk->len;
    } else {
        chunk->len = 0;
        chunk->data = 0;
        if (ring->error_callback != 0) {
            ring->error_callback(ring->error_object, -3);
        }
    }
    SJCRS_Unlock();
}

void SJRBF_GetChunk(SJ *sj, int channel, int max_size, SJCK *chunk) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;
    s32 chunk_size;

    SJCRS_Lock();
    if (channel == 0) {
        chunk_size = ring->buffer_size - ring->write_position + ring->extra_size;
        chunk->len = ring->free_size < chunk_size ? ring->free_size : chunk_size;
        chunk->len = chunk->len < max_size ? chunk->len : max_size;
        chunk->data = ring->buffer + ring->write_position;
        ring->write_position = (ring->write_position + chunk->len) % ring->buffer_size;
        ring->free_size -= chunk->len;
        ring->flow_count[0][0] += chunk->len;
    } else if (channel == 1) {
        chunk_size = ring->buffer_size - ring->read_position + ring->extra_size;
        chunk->len = ring->data_size < chunk_size ? ring->data_size : chunk_size;
        chunk->len = chunk->len < max_size ? chunk->len : max_size;
        chunk->data = ring->buffer + ring->read_position;
        ring->read_position = (ring->read_position + chunk->len) % ring->buffer_size;
        ring->data_size -= chunk->len;
        ring->flow_count[1][0] += chunk->len;
    } else {
        chunk->len = 0;
        chunk->data = 0;
        if (ring->error_callback != 0) {
            ring->error_callback(ring->error_object, -3);
        }
    }
    SJCRS_Unlock();
}

int SJRBF_GetNumData(SJ *sj, int channel) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;

    if (channel == 1) {
        return ring->data_size;
    }
    if (channel == 0) {
        return ring->free_size;
    }
    if (ring->error_callback != 0) {
        ring->error_callback(ring->error_object, -3);
    }
    return 0;
}

void SJRBF_Reset(SJ *sj) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;

    SJCRS_Lock();
    ring->data_size = 0;
    ring->free_size = ring->buffer_size;
    ring->write_position = 0;
    ring->read_position = 0;
    ring->flow_count[0][0] = 0;
    ring->flow_count[0][1] = 0;
    ring->flow_count[1][0] = 0;
    ring->flow_count[1][1] = 0;
    SJCRS_Unlock();
}

void SJRBF_EntryErrFunc(SJ *sj, SJErrorCallback callback, void *object) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;

    ring->error_callback = callback;
    ring->error_object = object;
}

const void *SJRBF_GetUuid(SJ *sj) {
    return ((SJRingBuffer *)sj)->uuid;
}

void SJRBF_Destroy(SJ *sj) {
    SJRingBuffer *ring = (SJRingBuffer *)sj;

    SJCRS_Lock();
    if (ring != 0) {
        memset(ring, 0, sizeof(*ring));
        ring->used = 0;
    }
    SJCRS_Unlock();
}

static SJInterface sjrbf_vtbl = {
    {0, 0, 0},
    SJRBF_Destroy,
    SJRBF_GetUuid,
    SJRBF_Reset,
    SJRBF_GetChunk,
    SJRBF_UngetChunk,
    SJRBF_PutChunk,
    SJRBF_GetNumData,
    SJRBF_IsGetChunk,
    SJRBF_EntryErrFunc,
};

SJ *SJRBF_Create(void *buffer, int buffer_size, int extra_size) {
    SJRingBuffer *ring;
    int index;

    SJCRS_Lock();
    for (index = 0; index < 256; index++) {
        if (lbl_8018B2A4[index].used == 0) {
            break;
        }
    }
    if (index == 256) {
        ring = 0;
    } else {
        ring = &lbl_8018B2A4[index];
        ring->used = 1;
        ring->interface = &sjrbf_vtbl;
        ring->buffer = buffer;
        ring->buffer_size = buffer_size;
        ring->extra_size = extra_size;
        ring->uuid = lbl_80092330;
        ring->error_callback = SJRBF_Error;
        ring->error_object = ring;
        SJRBF_Reset((SJ *)ring);
    }
    SJCRS_Unlock();
    return (SJ *)ring;
}

void SJRBF_Finish(void) {
    SJCRS_Lock();
    if (--lbl_8018B2A0 == 0) {
        memset(lbl_8018B2A4, 0, sizeof(lbl_8018B2A4));
    }
    SJCRS_Unlock();
}

void SJRBF_Init(void) {
    (void)sj_build;
    SJCRS_Lock();
    if (lbl_8018B2A0 == 0) {
        memset(lbl_8018B2A4, 0, sizeof(lbl_8018B2A4));
    }
    lbl_8018B2A0++;
    SJCRS_Unlock();
}

static const char lbl_80092340[] = "SJRBF Error";

void SJRBF_Error(void *object, int error) {
    SJERR_CallErr(lbl_80092340);
}

SJRingBuffer lbl_8018B2A4[256];
s32 lbl_8018B2A0;
