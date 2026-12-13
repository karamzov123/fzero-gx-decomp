#include "types.h"

extern u32 SJCRS_Unlock(void);
extern u32 SJCRS_Lock(void);
extern void *memset(void *destination, int value, u32 size);
extern u32 lbl_8018AE18[];
extern u8 lbl_8018AE1C[1156];


typedef u32 (*fn_80057774_Fn0)(s32, s32);


u32 SJMEM_IsGetChunk(u32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 var_r0;
    s32 temp_r3;
    fn_80057774_Fn0 temp_r12;

    SJCRS_Lock();
    if (arg1 == 0) {
        var_r0 = 0;
    } else if (arg1 == 1) {
        temp_r3 = *(s32 *)(arg0 + 12);
        var_r0 = (temp_r3 < arg2) ? temp_r3 : arg2;
    } else {
        var_r0 = 0;
        temp_r12 = *(fn_80057774_Fn0 *)(arg0 + 28);
        if (temp_r12 != NULL) {
            temp_r12(*(s32 *)(arg0 + 32), -3);
        }
    }
    *arg3 = var_r0;
    SJCRS_Unlock();
    return !(arg2 - var_r0);
}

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
    int available;
    int read_position;
    u8 *buffer;
    int buffer_size;
    SJErrorCallback error_callback;
    void *error_object;
} SJMemory;


/* WARNING: compiler-diff device, not original code: opt_dead_assignments off keeps the chunk->len load ahead of read_position (retail lwz 4(r30) first); without it 4 diff lines (two loads swapped); no spelling tried (-len + pos, pos -= len, local len, direct) reorders them */
#pragma opt_dead_assignments off
u32 SJMEM_UngetChunk(SJ *sj, int channel, SJCK *chunk) {
    int chunk_len;
    int position;
    int clamped_position;
    int data_position;
    SJMemory *memory;

    memory = (SJMemory *)sj;
    if (chunk->len > 0) {
        if (chunk->data == 0) {
            return (u32)memory;
        }
        SJCRS_Lock();
        if (channel == 0) {
            if (memory->error_callback != 0) {
                memory->error_callback(memory->error_object, -3);
            }
        } else if (channel == 1) {
            chunk_len = chunk->len;
            position = memory->read_position;
            position = position - chunk_len;
            clamped_position = position > 0 ? position : 0;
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
        return SJCRS_Unlock();
    }
    return (u32)memory;
}
#pragma opt_dead_assignments reset

typedef u32 (*fn_8005795C_Fn0)(u32, u32);
struct fn_8005795C_Arg2 {
    u8 pad_0[0x4];
    u32 unk_4;
};


u32 SJMEM_PutChunk(u32 arg0, u32 arg1, struct fn_8005795C_Arg2 *arg2) {
    u32 t1, t2;
    if ((s32)arg2->unk_4 > 0) {
    if (*(u32 *)(arg2) == 0) {
    return arg0;
    }
    SJCRS_Lock();
    if (arg1 > 1) {
    *(u32 *)((u8 *)(u32)arg2 + 4) = 0;
    *(u32 *)((u8 *)(u32)arg2 + 0) = 0;
    if (*(u32 *)(arg0 + 28) != 0) {
    t1 = ((fn_8005795C_Fn0)*(u32 *)(arg0 + 28))(*(u32 *)(arg0 + 32), -3);
    }
    }
    t2 = SJCRS_Unlock();
    return t2;
    }
    return arg0;
}

typedef u32 (*fn_800579F0_Fn0)(u32, u32);


void SJMEM_GetChunk(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    s32 var_r0;
    s32 (*temp_r12)(s32, s32);
    s32 temp_r3;

    SJCRS_Lock();
    if (arg1 == 0) {
        (*(s32 *)((u8 *)(arg3) + 4)) = 0;
        (*(s32 *)((u8 *)(arg3))) = 0;
    } else if (arg1 == 1) {
        temp_r3 = *(s32 *)((u8 *)(arg0) + 12);
        var_r0 = arg2;
        if (temp_r3 < arg2) {
            var_r0 = temp_r3;
        }
        (*(s32 *)((u8 *)(arg3) + 4)) = var_r0;
        (*(s32 *)((u8 *)(arg3))) = ((*(s32 *)((u8 *)(arg0) + 20)) + (*(s32 *)((u8 *)(arg0) + 16)));
        (*(s32 *)((u8 *)(arg0) + 16)) = ((*(s32 *)((u8 *)(arg0) + 16)) + (*(s32 *)((u8 *)(arg3) + 4)));
        (*(s32 *)((u8 *)(arg0) + 12)) = ((*(s32 *)((u8 *)(arg0) + 12)) - (*(s32 *)((u8 *)(arg3) + 4)));
    } else {
        (*(s32 *)((u8 *)(arg3) + 4)) = 0;
        (*(s32 *)((u8 *)(arg3))) = 0;
        temp_r12 = (s32 (*)(s32, s32))(*(s32 (**)(s32, s32))((u8 *)(arg0) + 28));
        if (temp_r12 != NULL) {
            temp_r12(*(s32 *)((u8 *)(arg0) + 32), -3);
        }
    }
    SJCRS_Unlock();
}

typedef void (*fn_80057AD8_Fn0)(u32, s32);

struct fn_80057AD8_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
    u8 pad_10[0xC];
    fn_80057AD8_Fn0 unk_1C;
    u32 unk_20;
};

s32 SJMEM_GetNumData(struct fn_80057AD8_Arg0 *arg0, s32 arg1) {
    if (arg1 == 1) {
        return arg0->unk_C;
    } else if (arg1 == 0) {
        return 0;
    } else {
        if (arg0->unk_1C != 0) {
            arg0->unk_1C(arg0->unk_20, -3);
        }
        return 0;
    }
}

struct fn_80057B34_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
    u32 unk_10;
    u8 pad_14[0x4];
    u32 unk_18;
};

void SJMEM_Reset(struct fn_80057B34_Arg0 *arg0) {
    arg0->unk_C = arg0->unk_18;
    arg0->unk_10 = 0;
}

struct fn_80057B48_Arg0 {
    u8 pad_0[0x1C];
    u32 unk_1C;
    u32 unk_20;
};

void SJMEM_EntryErrFunc(struct fn_80057B48_Arg0 *arg0, u32 arg1, u32 arg2) {
    arg0->unk_1C = arg1;
    arg0->unk_20 = arg2;
}

struct fn_80057B54_Arg0 {
    u8 pad_0[0x8];
    u32 unk_8;
};

u32 SJMEM_GetUuid(struct fn_80057B54_Arg0 *arg0) {
    return arg0->unk_8;
}

void SJMEM_Destroy(u32 arg0) {
    if (arg0 != 0) {
    memset((void *)arg0, 0, 36);
    *(u32 *)((u8 *)arg0 + 4) = 0;
    }
}

typedef struct {
    void *vtable;
    int active;
    void *type;
    void *link;
    int zero;
    void *arg0;
    void *arg1;
    void *callback;
    void *self;
} Fn80057B9CEntry;

static SJInterface sjmem_vtbl = {
    {0, 0, 0},
    (void (*)(SJ *))SJMEM_Destroy,
    (const void *(*)(SJ *))SJMEM_GetUuid,
    (void (*)(SJ *))SJMEM_Reset,
    (void (*)(SJ *, int, int, SJCK *))SJMEM_GetChunk,
    (void (*)(SJ *, int, SJCK *))SJMEM_UngetChunk,
    (void (*)(SJ *, int, SJCK *))SJMEM_PutChunk,
    (int (*)(SJ *, int))SJMEM_GetNumData,
    (int (*)(SJ *, int, int, int *))SJMEM_IsGetChunk,
    (void (*)(SJ *, SJErrorCallback, void *))SJMEM_EntryErrFunc,
};
const u8 lbl_800922E0[16] = {
    0xDDU, 0x9EU, 0xEEU, 0x41U, 0x16U, 0x79U, 0x11U, 0xD2U,
    0x93U, 0x6CU, 0x00U, 0x60U, 0x08U, 0x94U, 0x48U, 0xBCU,
};
extern void SJMEM_Error(void);

Fn80057B9CEntry *SJMEM_Create(void *arg0, void *arg1) {
    Fn80057B9CEntry *entry;
    int count;

    for (count = 0; count < 32; count++) {
        if (((Fn80057B9CEntry *)lbl_8018AE1C)[count].active == 0) {
            break;
        }
    }
    if (count == 32) {
        return 0;
    }
    entry = &((Fn80057B9CEntry *)lbl_8018AE1C)[count];
    entry->active = 1;
    entry->vtable = &sjmem_vtbl;
    entry->arg0 = arg0;
    entry->arg1 = arg1;
    entry->type = (u8 *)lbl_800922E0;
    entry->callback = SJMEM_Error;
    entry->self = entry;
    entry->link = entry->arg1;
    entry->zero = 0;
    return entry;
}

void SJMEM_Finish(void) {
    if (--lbl_8018AE18[0] == 0) {
        memset(lbl_8018AE1C, 0, 0x480);
    }
}

u32 SJMEM_Init(u32 arg0, u32 arg1) {
    u32 v0;
    if ((s32)lbl_8018AE18[0] == 0) {
        memset(lbl_8018AE1C, 0, 1152);
    }
    v0 = lbl_8018AE18[0];
    lbl_8018AE18[0] = v0 + 1;
    return v0;
}

extern u32 SJERR_CallErr(const void *);

void SJMEM_Error(void) {
    SJERR_CallErr("SJMEM Error");
}

u8 lbl_8018AE1C[1156];
u32 lbl_8018AE18[1];
