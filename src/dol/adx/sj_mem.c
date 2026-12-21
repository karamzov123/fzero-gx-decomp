#include "types.h"
#include "msl/string.h"

extern void SJCRS_Unlock(void);
extern void SJCRS_Lock(void);
extern void SJERR_CallErr(const char *message);

typedef struct SJCK {
    unsigned char *data;
    s32 len;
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

typedef struct SJMemoryUuid {
    u32 time_low;
    u16 time_mid;
    u16 time_high_and_version;
    u8 clock_sequence_and_node[8];
} SJMemoryUuid;

typedef struct SJMemory {
    const SJInterface *interface;
    int used;
    const SJMemoryUuid *uuid;
    s32 available;
    int read_position;
    u8 *buffer;
    int buffer_size;
    SJErrorCallback error_callback;
    void *error_object;
} SJMemory;


#ifdef __MWERKS__
typedef char SJMemorySizeCheck[sizeof(SJMemory) == 0x24 ? 1 : -1];
#endif

/* A memory stream joint (CRI SJ, version 6.14): a fixed buffer read once from the start. Channel 1 is the data,
 * channel 0 (free space) is always empty. */
extern SJMemory lbl_8018AE1C[32];
extern s32 lbl_8018AE18;

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int SJMEM_IsGetChunk(SJ *sj, int channel, int size, int *available) {
    SJMemory *memory = (SJMemory *)sj;
    int obtainable;
    s32 data_size;

    SJCRS_Lock();
    if (channel == 0) {
        obtainable = 0;
    } else if (channel == 1) {
        data_size = memory->available;
        obtainable = data_size < size ? data_size : size;
    } else {
        obtainable = 0;
        if (memory->error_callback != 0) {
            memory->error_callback(memory->error_object, -3);
        }
    }
    *available = obtainable;
    SJCRS_Unlock();
    return !(size - obtainable);
}

void SJMEM_UngetChunk(SJ *sj, int channel, SJCK *chunk) {
    int position;
    int clamped_position;
    int data_position;
    SJMemory *memory;

    memory = (SJMemory *)sj;
    if (chunk->len <= 0 || chunk->data == 0) {
        return;
    }
    SJCRS_Lock();
    if (channel == 0) {
        if (memory->error_callback != 0) {
            memory->error_callback(memory->error_object, -3);
        }
    } else if (channel == 1) {
        clamped_position = MAX(memory->read_position - chunk->len, 0);
        memory->read_position = clamped_position;

        position = memory->available + chunk->len;
        memory->available = memory->buffer_size < position ? memory->buffer_size : position;

        data_position = chunk->data - memory->buffer;
        if (clamped_position != data_position && memory->error_callback != 0) {
            memory->error_callback(memory->error_object, -3);
        }
    } else {
        chunk->len = 0;
        chunk->data = 0;
        if (memory->error_callback != 0) {
            memory->error_callback(memory->error_object, -3);
        }
    }
    SJCRS_Unlock();
}

void SJMEM_PutChunk(SJ *sj, int channel, SJCK *chunk) {
    SJMemory *memory = (SJMemory *)sj;

    if (chunk->len <= 0 || chunk->data == 0) {
        return;
    }
    SJCRS_Lock();
    if (channel == 0) {
    } else if (channel == 1) {
    } else {
        chunk->len = 0;
        chunk->data = 0;
        if (memory->error_callback != 0) {
            memory->error_callback(memory->error_object, -3);
        }
    }
    SJCRS_Unlock();
}

void SJMEM_GetChunk(SJ *sj, int channel, int max_size, SJCK *chunk) {
    SJMemory *memory = (SJMemory *)sj;
    s32 data_size;

    SJCRS_Lock();
    if (channel == 0) {
        chunk->len = 0;
        chunk->data = 0;
    } else if (channel == 1) {
        data_size = memory->available;
        chunk->len = data_size < max_size ? data_size : max_size;
        chunk->data = memory->buffer + memory->read_position;
        memory->read_position += chunk->len;
        memory->available -= chunk->len;
    } else {
        chunk->len = 0;
        chunk->data = 0;
        if (memory->error_callback != 0) {
            memory->error_callback(memory->error_object, -3);
        }
    }
    SJCRS_Unlock();
}

int SJMEM_GetNumData(SJ *sj, int channel) {
    SJMemory *memory = (SJMemory *)sj;

    if (channel == 1) {
        return memory->available;
    } else if (channel == 0) {
        return 0;
    } else {
        if (memory->error_callback != 0) {
            memory->error_callback(memory->error_object, -3);
        }
        return 0;
    }
}

void SJMEM_Reset(SJ *sj) {
    SJMemory *memory = (SJMemory *)sj;

    memory->available = memory->buffer_size;
    memory->read_position = 0;
}

void SJMEM_EntryErrFunc(SJ *sj, SJErrorCallback callback, void *object) {
    SJMemory *memory = (SJMemory *)sj;

    memory->error_callback = callback;
    memory->error_object = object;
}

const void *SJMEM_GetUuid(SJ *sj) {
    return ((SJMemory *)sj)->uuid;
}

void SJMEM_Destroy(SJ *sj) {
    SJMemory *memory = (SJMemory *)sj;

    if (memory != 0) {
        memset(memory, 0, sizeof(*memory));
        memory->used = 0;
    }
}

static SJInterface sjmem_vtbl = {
    {0, 0, 0},
    SJMEM_Destroy,
    SJMEM_GetUuid,
    SJMEM_Reset,
    SJMEM_GetChunk,
    SJMEM_UngetChunk,
    SJMEM_PutChunk,
    SJMEM_GetNumData,
    SJMEM_IsGetChunk,
    SJMEM_EntryErrFunc,
};
const SJMemoryUuid lbl_800922E0 = {0xDD9EEE41, 0x1679, 0x11D2, {0x93, 0x6C, 0x00, 0x60, 0x08, 0x94, 0x48, 0xBC}};
void SJMEM_Error(void *object, int error);

SJ *SJMEM_Create(void *buffer, int buffer_size) {
    SJMemory *memory;
    int index;

    for (index = 0; index < 32; index++) {
        if (lbl_8018AE1C[index].used == 0) {
            break;
        }
    }
    if (index == 32) {
        return 0;
    }
    memory = &lbl_8018AE1C[index];
    memory->used = 1;
    memory->interface = &sjmem_vtbl;
    memory->buffer = buffer;
    memory->buffer_size = buffer_size;
    memory->uuid = &lbl_800922E0;
    memory->error_callback = SJMEM_Error;
    memory->error_object = memory;
    SJMEM_Reset((SJ *)memory);
    return (SJ *)memory;
}

void SJMEM_Finish(void) {
    if (--lbl_8018AE18 == 0) {
        memset(lbl_8018AE1C, 0, sizeof(lbl_8018AE1C));
    }
}

void SJMEM_Init(void) {
    if (lbl_8018AE18 == 0) {
        memset(lbl_8018AE1C, 0, sizeof(lbl_8018AE1C));
    }
    lbl_8018AE18++;
}

void SJMEM_Error(void *object, int error) {
    SJERR_CallErr("SJMEM Error");
}

SJMemory lbl_8018AE1C[32];
s32 lbl_8018AE18;
