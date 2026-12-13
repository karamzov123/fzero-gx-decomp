#include "types.h"

extern u32 SJCRS_Unlock(void);
extern u32 SJCRS_Lock(void);
extern void *memset(void *dst, int val, u32 n);
extern u32 lbl_8018B2A0[];
extern u32 lbl_8018B2A4[];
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


u32 SJRBF_GetFlowCnt(u32 arg0, u32 arg1, u32 arg2) {
    u8 *ptr = (u8 *)arg0 + (arg1 << 3);
    ptr += arg2 << 2;
    return *(u32 *)(ptr + 0x28);
}

struct fn_80057DA0_Arg0 {
    u8 pad_0[0x24];
    u32 unk_24;
};

u32 SJRBF_GetXtrSize(struct fn_80057DA0_Arg0 *arg0) {
    return arg0->unk_24;
}

struct fn_80057DA8_Arg0 {
    u8 pad_0[0x20];
    u32 unk_20;
};

u32 SJRBF_GetBufSize(struct fn_80057DA8_Arg0 *arg0) {
    return arg0->unk_20;
}

struct fn_80057DB0_Arg0 {
    u8 pad_0[0x1C];
    u32 unk_1C;
};

u32 SJRBF_GetBufPtr(struct fn_80057DB0_Arg0 *arg0) {
    return arg0->unk_1C;
}

typedef struct Fn80057DB8Object Fn80057DB8Object;
typedef void (*Fn80057DB8Callback)(void *, int);

struct Fn80057DB8Object {
    u8 pad_0x00[0x0c];
    int value_0c;
    int value_10;
    int value_14;
    int value_18;
    u8 pad_0x1c[0x04];
    int value_20;
    int value_24;
    u8 pad_0x28[0x10];
    Fn80057DB8Callback callback_38;
    void *callback_arg_3c;
};


int SJRBF_IsGetChunk(Fn80057DB8Object *object, int mode, int limit, int *result) {
    int value;
    int clamped;

    SJCRS_Lock();
    if (mode == 0) {
        value = object->value_24;
        value += object->value_20 - object->value_14;
        if (object->value_10 < value) {
            value = object->value_10;
        }
        clamped = limit;
        if (value < limit) {
            clamped = value;
        }
        mode = clamped;
    } else if (mode == 1) {
        value = object->value_24;
        value += object->value_20 - object->value_18;
        if (object->value_0c < value) {
            value = object->value_0c;
        }
        clamped = limit;
        if (value < limit) {
            clamped = value;
        }
        mode = clamped;
    } else {
        mode = 0;
        if (object->callback_38 != 0) {
            object->callback_38(object->callback_arg_3c, -3);
        }
    }
    *result = mode;
    SJCRS_Unlock();
    return !(limit - mode);
}

struct fn_80057EC4_Arg2 {
    u8 pad_0[0x4];
    u32 unk_4;
};


u32 SJRBF_UngetChunk(u8 *arg0, s32 arg1, struct fn_80057EC4_Arg2 *arg2) {
    s32 (*temp_r12)(s32, s32);
    s32 t;
    s32 a;
    s32 b;

    if ((s32)arg2->unk_4 > 0) {
        if (*(u32 *)(arg2) == 0) {
            return (u32)arg0;
        }
        SJCRS_Lock();
        if (arg1 == 0) {
            t = *(s32 *)(arg0 + 0x20);
            a = *(s32 *)(arg0 + 0x14) + t - arg2->unk_4;
            b = (s32)*(u32 *)(arg2) - *(s32 *)(arg0 + 0x1c);
            if (a % t == b % t) {
                *(s32 *)(arg0 + 0x14) = a % t;
                *(u32 *)(arg0 + 0x10) += arg2->unk_4;
            } else {
                temp_r12 = (s32 (*)(s32, s32))(*(s32 (**)(s32, s32))(arg0 + 0x38));
                if (temp_r12 != NULL) {
                    temp_r12(*(s32 *)(arg0 + 0x3c), -3);
                }
            }
            *(u32 *)(arg0 + 0x28) -= arg2->unk_4;
        } else if (arg1 == 1) {
            t = *(s32 *)(arg0 + 0x20);
            a = *(s32 *)(arg0 + 0x18) + t - arg2->unk_4;
            b = (s32)*(u32 *)(arg2) - *(s32 *)(arg0 + 0x1c);
            if (a % t == b % t) {
                *(s32 *)(arg0 + 0x18) = a % t;
                *(u32 *)(arg0 + 0xc) += arg2->unk_4;
            } else {
                temp_r12 = (s32 (*)(s32, s32))(*(s32 (**)(s32, s32))(arg0 + 0x38));
                if (temp_r12 != NULL) {
                    temp_r12(*(s32 *)(arg0 + 0x3c), -3);
                }
            }
            *(u32 *)(arg0 + 0x30) -= arg2->unk_4;
        } else {
            arg2->unk_4 = 0;
            *(u32 *)((u8 *)arg2 + 0) = 0;
            temp_r12 = (s32 (*)(s32, s32))(*(s32 (**)(s32, s32))(arg0 + 0x38));
            if (temp_r12 != NULL) {
                temp_r12(*(s32 *)(arg0 + 0x3c), -3);
            }
        }
        return SJCRS_Unlock();
    }
    return (u32)arg0;
}

typedef struct SjRing {
    u8 pad_0[0xC];
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    char *unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    void (*unk38)(int, int);
    int unk3C;
} SjRing;

typedef struct SjSpan {
    char *ptr;
    int len;
} SjSpan;

extern void *memcpy(void *, const void *, u32);

void SJRBF_PutChunk(SjRing* p, int mode, SjSpan* span)
{
    if (span->len <= 0 || span->ptr == 0) {
        return;
    }

    SJCRS_Lock();

    if (mode == 1) {
        p->unkC += span->len;

        {
            int offset = (int)span->ptr - (int)p->unk1C;
            if (offset < p->unk24) {
                int n = p->unk24 - offset;
                if (span->len < n) {
                    n = span->len;
                }
                {
                    char* d = (char*)offset + (int)p->unk1C;
                    d = (char*)p->unk20 + (int)d;
                    memcpy(d, span->ptr, n);
                }
            }
        }

        {
            int end_offset = span->ptr - p->unk1C + span->len;
            if (end_offset > p->unk20) {
                int n = end_offset - p->unk20;
                if (span->len < n) {
                    n = span->len;
                }
                memcpy(p->unk1C, p->unk1C + (end_offset - n), n);
            }
        }

        p->unk34 += span->len;
    } else if (mode == 0) {
        p->unk10 += span->len;
        p->unk2C += span->len;
    } else {
        span->len = 0;
        span->ptr = 0;
        if (p->unk38 != 0) {
            p->unk38(p->unk3C, -3);
        }
    }

    SJCRS_Unlock();
}

typedef struct Fn800581CC_Ring {
    u8 pad_0[0xC];
    s32 write_avail;
    s32 read_avail;
    s32 read_pos;
    s32 write_pos;
    u8 *base;
    s32 size;
    s32 mirror;
    s32 read_total;
    u8 pad_2C[0x4];
    s32 write_total;
    u8 pad_34[0x4];
    void (*callback)(s32, s32);
    s32 callback_arg;
} Fn800581CC_Ring;

typedef struct Fn800581CC_Chunk {
    u8 *ptr;
    s32 len;
} Fn800581CC_Chunk;


void SJRBF_GetChunk(Fn800581CC_Ring *ring, s32 mode, s32 max, Fn800581CC_Chunk *chunk) {
    s32 space;

    SJCRS_Lock();
    if (mode == 0) {
        space = ring->mirror + (ring->size - ring->read_pos);
        chunk->len = ring->read_avail < space ? ring->read_avail : space;
        chunk->len = chunk->len < max ? chunk->len : max;
        chunk->ptr = ring->base + ring->read_pos;
        ring->read_pos = (ring->read_pos + chunk->len) % ring->size;
        ring->read_avail -= chunk->len;
        ring->read_total += chunk->len;
    } else if (mode == 1) {
        space = ring->mirror + (ring->size - ring->write_pos);
        chunk->len = ring->write_avail < space ? ring->write_avail : space;
        chunk->len = chunk->len < max ? chunk->len : max;
        chunk->ptr = ring->base + ring->write_pos;
        ring->write_pos = (ring->write_pos + chunk->len) % ring->size;
        ring->write_avail -= chunk->len;
        ring->write_total += chunk->len;
    } else {
        chunk->len = 0;
        chunk->ptr = NULL;
        if (ring->callback != NULL) {
            ring->callback(ring->callback_arg, -3);
        }
    }
    SJCRS_Unlock();
}

typedef struct Fn80058380Object Fn80058380Object;
typedef void (*Fn80058380Callback)(void *, int);

struct Fn80058380Object {
    u8 pad_0x00[0x0C];
    int value_0x0C;
    int value_0x10;
    u8 pad_0x14[0x24];
    Fn80058380Callback callback;
    void *callback_context;
};

int SJRBF_GetNumData(Fn80058380Object *object, int mode) {
    if (mode == 1) {
        return object->value_0x0C;
    }
    if (mode == 0) {
        return object->value_0x10;
    }
    if (object->callback) {
        object->callback(object->callback_context, -3);
    }
    return 0;
}

void SJRBF_Reset(u32 arg0) {
    SJCRS_Lock();
    *(u32 *)((u8 *)arg0 + 12) = 0;
    *(u32 *)((u8 *)arg0 + 16) = *(u32 *)((u8 *)arg0 + 32);
    *(u32 *)((u8 *)arg0 + 20) = 0;
    *(u32 *)((u8 *)arg0 + 24) = 0;
    *(u32 *)((u8 *)arg0 + 40) = 0;
    *(u32 *)((u8 *)arg0 + 44) = 0;
    *(u32 *)((u8 *)arg0 + 48) = 0;
    *(u32 *)((u8 *)arg0 + 52) = 0;
    SJCRS_Unlock();
}

struct fn_80058434_Arg0 {
    u8 pad_0[0x38];
    u32 unk_38;
    u32 unk_3C;
};

void SJRBF_EntryErrFunc(struct fn_80058434_Arg0 *arg0, u32 arg1, u32 arg2) {
    arg0->unk_38 = arg1;
    arg0->unk_3C = arg2;
}

struct fn_80058440_Arg0 {
    u8 pad_0[0x8];
    u32 unk_8;
};

u32 SJRBF_GetUuid(struct fn_80058440_Arg0 *arg0) {
    return arg0->unk_8;
}

u32 SJRBF_Destroy(u32 arg0, u32 arg1, u32 arg2) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 t0, t1, t2;
    t0 = SJCRS_Lock();
    v0 = t0;
    v1 = arg1;
    v2 = arg2;
    if (arg0 != 0) {
    v0 = arg0;
    v1 = 0;
    v2 = 64;
    t1 = (u32)memset((void *)v0, v1, v2);
    v0 = t1;
    *(u32 *)((u8 *)arg0 + 4) = 0;
    }
    t2 = SJCRS_Unlock();
    v0 = t2;
    return v0;
}

struct SjRingObj {
    u32 unk0;
    s32 used;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
};

void SJRBF_Error(void);
static SJInterface sjrbf_vtbl = {
    {0, 0, 0},
    (void (*)(SJ *))SJRBF_Destroy,
    (const void *(*)(SJ *))SJRBF_GetUuid,
    (void (*)(SJ *))SJRBF_Reset,
    (void (*)(SJ *, int, int, SJCK *))SJRBF_GetChunk,
    (void (*)(SJ *, int, SJCK *))SJRBF_UngetChunk,
    (void (*)(SJ *, int, SJCK *))SJRBF_PutChunk,
    (int (*)(SJ *, int))SJRBF_GetNumData,
    (int (*)(SJ *, int, int, int *))SJRBF_IsGetChunk,
    (void (*)(SJ *, SJErrorCallback, void *))SJRBF_EntryErrFunc,
};

struct SjRingObj *SJRBF_Create(void *a0, u32 a1, u32 a2) {
    s32 i;
    struct SjRingObj *entry;

    SJCRS_Lock();

    for (i = 0; i < 0x100; i++) {
        if (((struct SjRingObj *)lbl_8018B2A4)[i].used == 0) {
            break;
        }
    }

    if (i == 0x100) {
        entry = 0;
    } else {
        entry = &((struct SjRingObj *)lbl_8018B2A4)[i];
        entry->used = 1;
        entry->unk0 = (u32)&sjrbf_vtbl;
        entry->unk1C = (u32)a0;
        entry->unk20 = a1;
        entry->unk24 = a2;
        entry->unk8 = (u32)lbl_80092330;
        entry->unk38 = (u32)SJRBF_Error;
        entry->unk3C = (u32)entry;

        SJCRS_Lock();
        entry->unkC = 0;
        entry->unk10 = entry->unk20;
        entry->unk14 = 0;
        entry->unk18 = 0;
        entry->unk28 = 0;
        entry->unk2C = 0;
        entry->unk30 = 0;
        entry->unk34 = 0;
        SJCRS_Unlock();
    }

    SJCRS_Unlock();
    return entry;
}

struct Counter {
    u32 value;
};

void SJRBF_Finish(void) {
    struct Counter *counter;
    SJCRS_Lock();
    counter = (struct Counter *)&lbl_8018B2A0;
    if (--counter->value == 0) {
        memset((void *)&lbl_8018B2A4, 0, 0x4000);
    }
    SJCRS_Unlock();
}

void SJRBF_Init(void) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 t1;
    /* Preserve the retail literal-pool read before initialization. */
    (void)sj_build;
    SJCRS_Lock();
    v1 = 0;
    v2 = 0;
    if ((s32)lbl_8018B2A0[0] == 0) {
        memset(lbl_8018B2A4, 0, 16384);
    }
    v3 = lbl_8018B2A0[0];
    lbl_8018B2A0[0] = (v3 + 1);
    SJCRS_Unlock();
}

extern u32 SJERR_CallErr(const void *);
static const char lbl_80092340[] = "SJRBF Error";

void SJRBF_Error(void) {
    SJERR_CallErr(lbl_80092340);
}

u32 lbl_8018B2A4[0x1001];
u32 lbl_8018B2A0[1];
