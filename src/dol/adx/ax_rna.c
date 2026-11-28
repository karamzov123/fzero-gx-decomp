#include "types.h"



extern u32 lbl_80190178[];
extern u32 lbl_8019017C[];

void fn_8005A588(u32 arg0, u32 arg1);

void fn_8005A59C(void);

// The retail code performs this read even though its value is discarded.
extern volatile u32 lbl_80092528[36];
extern u8 lbl_801324F0[104];

u8 *fn_8005A5A8(void);

typedef void (*fn_8005A5BC_Fn0)(u32, u32);
struct fn_8005A5BC_lbl_80190B70 {
    u32 unk_0;
    u32 unk_4;
    char buffer[1];
};

extern u32 lbl_80190B70[];
extern void strncpy(void *, void *, int);


extern u32 lbl_80190B74[];


extern void fn_800576DC(void);

void fn_8005A628(void);

extern u32 fn_80057728(void);

void fn_8005A648(void);


// The retail code performs this read even though its value is discarded.

struct fn_8005A668_Arg0 {
    u8 pad_0[0xA0];
    u16 unk_A0;
};

void AXRNA_SetAdjsfreqFlg(struct fn_8005A668_Arg0 *arg0, u32 arg1) {
    if (arg0 == 0) { return; }
    arg0->unk_A0 = arg1;
}

// AXRNA_DiscardData: returns a constant.
int AXRNA_DiscardData(void) {
    return 0;
}

// AXRNA_SetStmHdInfo: returns a constant.
int AXRNA_SetStmHdInfo(void) {
    return 0;
}

struct fn_8005A688_Arg0 {
    u8 pad_0[0x80];
    u32 unk_80;
};

void AXRNA_SetBitPerSmpl(struct fn_8005A688_Arg0 *arg0, u32 arg1) {
    if (arg0 == 0) { return; }
    arg0->unk_80 = arg1;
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

typedef void (*ARQCallback)(unsigned long request_address);

typedef struct ARQRequest {
    struct ARQRequest *next;
    unsigned long owner;
    unsigned long type;
    unsigned long priority;
    unsigned long source;
    unsigned long destination;
    unsigned long length;
    ARQCallback callback;
} ARQRequest;

typedef struct AXPBMIX {
    unsigned short vL, vDeltaL, vR, vDeltaR;
    unsigned short vAuxAL, vDeltaAuxAL, vAuxAR, vDeltaAuxAR;
    unsigned short vAuxBL, vDeltaAuxBL, vAuxBR, vDeltaAuxBR;
    unsigned short vAuxBS, vDeltaAuxBS, vS, vDeltaS;
    unsigned short vAuxAS, vDeltaAuxAS;
} AXPBMIX;

typedef struct AXPBITD {
    unsigned short flag, bufferHi, bufferLo, shiftL, shiftR;
    unsigned short targetShiftL, targetShiftR;
} AXPBITD;

typedef struct AXPBUPDATE {
    unsigned short updNum[5];
    unsigned short dataHi, dataLo;
} AXPBUPDATE;

typedef struct AXPBDPOP {
    short aL, aAuxAL, aAuxBL, aR, aAuxAR, aAuxBR, aS, aAuxAS, aAuxBS;
} AXPBDPOP;

typedef struct AXPBVE {
    unsigned short currentVolume;
    short currentDelta;
} AXPBVE;

typedef struct AXPBFIR {
    unsigned short numCoefs, coefsHi, coefsLo;
} AXPBFIR;

typedef struct AXPBADDR {
    unsigned short loopFlag, format;
    unsigned short loopAddressHi, loopAddressLo;
    unsigned short endAddressHi, endAddressLo;
    unsigned short currentAddressHi, currentAddressLo;
} AXPBADDR;

typedef struct AXPBADPCM {
    unsigned short a[8][2];
    unsigned short gain, pred_scale, yn1, yn2;
} AXPBADPCM;

typedef struct AXPBSRC {
    unsigned short ratioHi, ratioLo, currentAddressFrac;
    unsigned short last_samples[4];
} AXPBSRC;

typedef struct AXPBADPCMLOOP {
    unsigned short loop_pred_scale, loop_yn1, loop_yn2;
} AXPBADPCMLOOP;

typedef struct AXPBLPF {
    unsigned short on, yn1, a0, b0;
} AXPBLPF;

typedef struct AXPB {
    unsigned short nextHi, nextLo, currHi, currLo;
    unsigned short srcSelect, coefSelect, mixerCtrl, state, type;
    AXPBMIX mix;
    AXPBITD itd;
    AXPBUPDATE update;
    AXPBDPOP dpop;
    AXPBVE ve;
    AXPBFIR fir;
    AXPBADDR addr;
    AXPBADPCM adpcm;
    AXPBSRC src;
    AXPBADPCMLOOP adpcmLoop;
    AXPBLPF lpf;
    unsigned short pad[25];
} AXPB;

typedef struct _AXVPB {
    struct _AXVPB *next;
    struct _AXVPB *prev;
    struct _AXVPB *next1;
    unsigned long priority;
    void (*callback)(void *);
    unsigned long user_context;
    unsigned long index, sync, depop;
    unsigned long updateMS, updateCounter, updateTotal;
    unsigned short *updateWrite;
    unsigned short updateData[128];
    void *itdBuffer;
    AXPB pb;
} AXVPB;

typedef struct RNAResource RNAResource;

typedef struct AXRNAHandle {
    signed char used;
    unsigned char switches;
    signed char allocated_channels;
    signed char num_channels;
    int play_position;
    AXVPB *voices[2];
    RNAResource *resources[2];
    u32 aram_addresses[2];
    int buffer_size;
    int sample_rate;
    u32 request_owners[2];
    SJ *inputs[2];
    SJ *buffers[2];
    SJCK input_chunks[2];
    SJCK buffer_chunks[2];
// Hardware or OS state can change asynchronously.
    volatile int transfer_pending[2];
    int transfer_samples;
    int transfer_position;
// Hardware or OS state can change asynchronously.
    volatile int flash_pending[2];
    int flash_samples;
    int flash_position;
    int bits_per_sample;
    int output_volume;
    int output_pan[2];
    int surround_pan;
    int aux_a;
    int aux_b;
    int fader;
    short adjust_sample_rate;
    short sample_rate_state;
    int source_type;
    ARQRequest requests[2];
} AXRNAHandle;

void fn_80026EE0(AXVPB *voice, int pan);

extern int axrna_pan_tbl[31];

void AXRNA_SetOutPan(AXRNAHandle *handle, int channel, int pan) {
    AXVPB *voice;
    if (handle != 0) {
        if (channel < handle->allocated_channels) {
            pan = pan < 15 ? pan : 15;
            pan = pan > -15 ? pan : -15;
            if (pan != handle->output_pan[channel]) {
                handle->output_pan[channel] = pan;
                fn_8005A648();
                voice = handle->voices[channel];
                if (voice != 0) {
                    fn_80026EE0(voice, axrna_pan_tbl[pan + 15]);
                }
                fn_8005A628();
            }
        }
    }
}

struct fn_80026D90_Arg0;
extern u32 fn_80026D90(struct fn_80026D90_Arg0 *, u32);

struct AXRNAHandle;

void AXRNA_SetOutVol(struct AXRNAHandle *handle, s32 value) {
    u8 *slot;
    u32 volume;
    s32 i;
    u32 nonpositive;
    u32 channel_volume;
    struct fn_80026D90_Arg0 *voice;

    channel_volume = value;
    if (handle != 0) {
        nonpositive = channel_volume & ((s32)channel_volume >> 31);
        volume = -999;
        if ((s32)nonpositive > -999) {
            volume = nonpositive;
        }
        if ((s32)volume != (s32)*(u32 *)((u8 *)handle + 132)) {
            *(u32 *)((u8 *)handle + 132) = volume;
            i = 0;
            slot = (u8 *)handle;
            while (i < (s8)*(u8 *)((u8 *)handle + 2)) {
                fn_8005A648();
                voice = *(struct fn_80026D90_Arg0 **)(slot + 8);
                if (voice != 0) {
                    channel_volume = volume;
                    fn_80026D90(voice, channel_volume);
                }
                fn_8005A628();
                slot += 4;
                i++;
            }
        }
    }
}

extern void fn_800230A4(void *, s32);
extern void fn_80023438(void *, void *);

typedef struct AdxtSlot {
    u8 _pad0[2];
    s8 count;
    u8 _pad3[5];
    void *voice[7];
    s32 rate;
    u8 _pad28[0x78];
    s16 flagA0;
    s16 flagA2;
    u32 flagA4;
} AdxtSlot;

#pragma opt_loop_invariants off
void AXRNA_SetSfreq(AdxtSlot *p, s32 rate) {
    s16 sync[7];
    s32 i;
    s32 adj;
    s32 v0;
    u16 v1;

    if (p != 0) {
        p->rate = rate;
        adj = (rate * 1124 + 1124) / 1125;
        v0 = rate / 32000;
        v1 = ((rate << 8) / 125);
        {
    s32 fzgx_loop_i_651;
for (fzgx_loop_i_651 = 0; fzgx_loop_i_651 < p->count; fzgx_loop_i_651++) {
            fn_8005A648();
            if (p->voice[fzgx_loop_i_651] != 0) {
                if (p->flagA0 == 1) {
                    if (rate == 32000 && p->flagA2 == 0 && p != 0) {
                        p->flagA4 = 0;
                        p->flagA2 = 1;
                    }
                    sync[0] = (u16)((u32)adj / 32000);
                    sync[1] = (u16)((u32)(adj << 8) / 125);
                } else {
                    sync[0] = v0;
                    sync[1] = v1;
                }
                sync[2] = 0;
                sync[3] = 0;
                sync[4] = 0;
                sync[5] = 0;
                sync[6] = 0;
                fn_800230A4(p->voice[fzgx_loop_i_651], p->flagA4);
                fn_80023438(p->voice[fzgx_loop_i_651], sync);
            }
            fn_8005A628();
        }
    i = fzgx_loop_i_651;
}
    }
}
#pragma opt_loop_invariants reset

void AXRNA_SetNumChan(u8 *ptr, u8 value) {
    if (ptr != 0) {
        ptr[3] = value;
    }
}

void AXRNA_ExecHndl(AXRNAHandle *handle);


u32 axrna_init_cnt;
u8 *lbl_80190C7C;
int lbl_80190C80;
int lbl_80190C80__fzgx_offset_4;
int axrna_update_pos;
int axrna_update_hist[32];
u8 lbl_80190C8C__fzgx_offset_80[0x103E];
AXRNAHandle axrna_obj[16];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s; // fzgx-allow: S2 BSS primer ordering
    s = *(u8 *)&axrna_init_cnt;
    s = *(u8 *)&lbl_80190C7C;
    s = *(u8 *)&lbl_80190C80;
    s = *(u8 *)&lbl_80190C80__fzgx_offset_4;
    s = *(u8 *)&axrna_update_pos;
    s = *(u8 *)&axrna_update_hist;
    s = *(u8 *)&lbl_80190C8C__fzgx_offset_80;
    s = *(u8 *)&axrna_obj;
}
#pragma section code_type ".text"

void AXRNA_ExecServer(void) {
    unsigned int i;
    for (i = 0; i < 16; i++) {
        if (axrna_obj[i].used == 1) {
            AXRNA_ExecHndl(&axrna_obj[i]);
        }
    }
}

void fn_800589BC(const SJCK *source, int nbyte, SJCK *first, SJCK *remainder);

void ARQPostRequest(void *request, unsigned long owner, unsigned long type, unsigned long priority,
                    unsigned long source, unsigned long destination, unsigned long length,
                    ARQCallback callback);

void DCFlushRange(void *address, unsigned long length);

void axrna_end_flash(unsigned long request_address);

void axrna_end_trans(unsigned long request_address);

void axrna_update_play(AXRNAHandle *handle);


static inline int axrna_get_play_switch(const AXRNAHandle *handle) {
    if (handle == 0) {
        return -1;
    }
    return (handle->switches >> 1) & 1;
}

static inline int axrna_get_transfer_switch(const AXRNAHandle *handle) {
    if (handle == 0) {
        return -1;
    }
    return handle->switches & 1;
}

static inline void axrna_transfer(AXRNAHandle *handle) {
    SJCK input_chunk;
    SJCK input_remainder;
    SJCK buffer_chunk;
    SJCK buffer_remainder;
    register int channel;
    register int transfer_size;

    for (channel = 0; channel < handle->num_channels; channel++) {
        if (handle->voices[channel] == 0 || handle->transfer_pending[channel] != 0) {
            continue;
        }
        handle->buffers[channel]->interface->get_chunk(handle->buffers[channel], 0, 0x2000,
                                                       &buffer_chunk);
        handle->inputs[channel]->interface->get_chunk(handle->inputs[channel], 1,
                                                      buffer_chunk.len, &input_chunk);
        transfer_size = input_chunk.len < buffer_chunk.len ? input_chunk.len : buffer_chunk.len;
        transfer_size = (transfer_size / 32) * 32;
        fn_800589BC(&buffer_chunk, transfer_size, &buffer_chunk, &buffer_remainder);
        handle->buffers[channel]->interface->unget_chunk(handle->buffers[channel], 0,
                                                         &buffer_remainder);
        fn_800589BC(&input_chunk, transfer_size, &input_chunk, &input_remainder);
        handle->inputs[channel]->interface->unget_chunk(handle->inputs[channel], 1,
                                                        &input_remainder);
        if (transfer_size == 0) {
            return;
        }
        if (input_chunk.len == buffer_chunk.len) {
        } else {
            for (;;) {
            }
        }
        handle->input_chunks[channel] = input_chunk;
        handle->buffer_chunks[channel] = buffer_chunk;
        handle->transfer_samples = (unsigned int)transfer_size >> 1;
        DCFlushRange(handle->input_chunks[channel].data, handle->input_chunks[channel].len);
        handle->transfer_pending[channel] = 1;
        ARQPostRequest(&handle->requests[channel], handle->request_owners[channel], 0, 1,
                       (unsigned long)input_chunk.data, (unsigned long)buffer_chunk.data,
                       transfer_size, axrna_end_trans);
    }
}

static inline void axrna_flash(AXRNAHandle *handle) {
    SJCK flash_chunk;
    SJCK flash_remainder;
    register int channel;
    register int transfer_size;

    for (channel = 0; channel < handle->num_channels; channel++) {
        if (handle->flash_pending[channel] != 0) {
            continue;
        }
        handle->buffers[channel]->interface->get_chunk(handle->buffers[channel], 0, 0x2000,
                                                       &flash_chunk);
        transfer_size = (flash_chunk.len / 32) * 32;
        fn_800589BC(&flash_chunk, transfer_size, &flash_chunk, &flash_remainder);
        handle->buffers[channel]->interface->unget_chunk(handle->buffers[channel], 0,
                                                         &flash_remainder);
        if (transfer_size == 0) {
            return;
        }
        handle->buffer_chunks[channel] = flash_chunk;
        handle->flash_samples = (unsigned int)transfer_size >> 1;
        DCFlushRange(lbl_80190C7C, 0x1000);
        handle->flash_pending[channel] = 1;
        ARQPostRequest(&handle->requests[channel], handle->request_owners[channel], 0, 1,
                       (unsigned long)lbl_80190C7C, (unsigned long)flash_chunk.data,
                       transfer_size, axrna_end_flash);
    }
}

void AXRNA_ExecHndl(AXRNAHandle *handle) {
    if (!handle) {
        return;
    }
    if (axrna_get_play_switch(handle) == 1) {
        axrna_update_play(handle);
    }
    if (axrna_get_transfer_switch(handle) == 1) {
        axrna_transfer(handle);
        return;
    }
    if (axrna_get_play_switch(handle) == 1 && handle->flash_position < handle->buffer_size) {
        axrna_flash(handle);
    }
}

void axrna_end_flash(unsigned long request_address) {
    u32 v;
    s32 a;
    AXRNAHandle *rec;
    s32 idx;
    s32 k;

    v = ((const ARQRequest *)request_address)->owner;
    a = v & 0x7FFFFFFF;
    k = a / 2;
    rec = &axrna_obj[k];
    idx = a % 2;
    if (rec->flash_pending[idx] == 1) {
        SJ *obj = rec->buffers[idx];
        obj->interface->put_chunk(obj, 1, &rec->buffer_chunks[idx]);
        rec->flash_pending[idx] = 0;
        if (idx == rec->num_channels - 1) {
            rec->flash_position += rec->flash_samples;
        }
    }
}


/* --- dol/axrna_end_trans.c --- */
/* --- dol/axrna_end_trans.c --- */
typedef void (*fn_8005ADBC_Fn)(void *obj, u32 slot, void *ptr);

struct fn_8005ADBC_ObjectVtable {
    u8 pad_0[0x20];
    fn_8005ADBC_Fn fn;
};

struct fn_8005ADBC_Object {
    struct fn_8005ADBC_ObjectVtable *vtable;
};

struct fn_8005ADBC_Entry {
    u8 pad_0[0x3];
    s8 unk_3;
    u8 pad_4[0x2C];
    struct fn_8005ADBC_Object *obj_30[2];
    struct fn_8005ADBC_Object *obj_38[2];
    u8 item_40[2][8];
    u8 item_50[2][8];
    s32 unk_60[2];
    u32 unk_68;
    u32 unk_6C;
    u8 pad_70[0x78];
};

struct fn_8005ADBC_Arg0 {
    u8 pad_0[0x4];
    u32 unk_4;
};


#pragma opt_propagation off
void axrna_end_trans(unsigned long request_address) {
    struct fn_8005ADBC_Arg0 *arg0 = (struct fn_8005ADBC_Arg0 *)request_address;
    u32 value;
    u32 index_bits;
    u32 sign;
    struct fn_8005ADBC_Entry *entry;
    s32 slot;
    u32 slot4;
    u8 *pair;
    s32 *state;

    value = arg0->unk_4;
    index_bits = value & 0x7FFFFFFF;
    sign = index_bits >> 31;
    entry = &((struct fn_8005ADBC_Entry *)(void *)axrna_obj)[(s32)(sign + index_bits) >> 1];
    slot = (((value & 1) ^ sign) - sign);
    slot4 = slot << 2;
    state = (s32 *)(slot4 + (u32)((u8 *)entry + 0x60));
    if (*state == 1) {
        pair = (u8 *)entry + (slot << 3);
        entry->obj_30[slot]->vtable->fn(entry->obj_30[slot], 0, pair + 0x40);
        entry->obj_38[slot]->vtable->fn(entry->obj_38[slot], 1, pair + 0x50);
        *state = 0;
        if (slot == entry->unk_3 - 1) {
            entry->unk_6C = entry->unk_6C + entry->unk_68;
        }
    }
}
#pragma opt_propagation reset

/* --- dol/axrna_update_play.c --- */
/* --- dol/axrna_update_play.c --- */



static inline u32 axrna_get_voice_address(const AXVPB *voice) {
    return *(const u32 *)&voice->pb.addr.currentAddressHi;
}

void axrna_update_play(AXRNAHandle *handle) {
    SJCK chunk;
    AXVPB *voice;
    int current_position;
    int previous_position;
    int channel;
    int release_bytes;
    int played;
    voice = handle->voices[handle->num_channels - 1];
    previous_position = handle->play_position;
    if (voice == 0) {
        return;
    }
    current_position =
        axrna_get_voice_address(voice) - handle->aram_addresses[handle->num_channels - 1];
    axrna_update_hist[axrna_update_pos++] = current_position;
    if (axrna_update_pos == 32) {
        axrna_update_pos = 0;
    }
    if (current_position < 0 || current_position > handle->buffer_size) {
        while (1) {
        }
    }
    if (previous_position == -1) {
        if (current_position == 0) {
            played = 0;
        } else {
            previous_position = 0;
            handle->play_position = 0;
        }
    }
    if (previous_position != -1) {
        if (current_position > previous_position) {
            played = current_position - previous_position;
        } else {
            played = 0x1000 - (previous_position - current_position);
        }
    }
    played = (played / 2048) * 2048;
    if (played > 0) {
        release_bytes = played * 2;
        for (channel = 0; channel < handle->num_channels; channel++) {
            handle->buffers[channel]->interface->get_chunk(handle->buffers[channel], 1,
                                                           release_bytes, &chunk);
            handle->buffers[channel]->interface->put_chunk(handle->buffers[channel], 0, &chunk);
        }
        handle->play_position += played;
        if (handle->play_position >= 0x1000) {
            handle->play_position -= 0x1000;
        }
    }
}

/* --- dol/AXRNA_GetNumRoom.c --- */
/* --- dol/AXRNA_GetNumRoom.c --- */
typedef u32 (*fn_8005B010_Fn0)(u32, u32);

u32 AXRNA_GetNumRoom(u32 arg0) {
    u32 v0;
    u32 t0;
    v0 = arg0;
    if (arg0 == 0) {
    v0 = -1;
    } else {
    v0 = (v0 + ((s8)*(u8 *)((u8 *)v0 + 3) << 2));
    v0 = *(u32 *)((u8 *)v0 + 52);
    t0 = ((fn_8005B010_Fn0)*(u32 *)((u8 *)*(u32 *)((u8 *)v0 + 0) + 36))(v0, 0);
    v0 = t0;
    v0 = ((u32)v0 >> 1);
    }
    return v0;
}

/* --- dol/AXRNA_GetNumData.c --- */
typedef u32 (*fn_8005B068_Fn0)(u32, u32);

s32 AXRNA_GetNumData(u32 arg0) {
    u32 v0;
    u32 t0;
    v0 = arg0;
    if (arg0 == 0) {
        v0 = -1;
    } else {
        v0 = (v0 + ((s8)*(u8 *)((u8 *)v0 + 3) << 2));
        v0 = *(u32 *)((u8 *)v0 + 52);
        t0 = ((fn_8005B068_Fn0)*(u32 *)((u8 *)*(u32 *)((u8 *)v0 + 0) + 36))(v0, 0);
        v0 = t0;
        v0 = (4096 - ((u32)v0 >> 1));
    }
    return v0;
}

/* --- dol/AXRNA_SetPlaySw.c --- */
typedef struct SJCK_u1 {
    unsigned char *data;
    long len;
} SJCK_u1;

typedef struct SJ_u1 SJ_u1;

typedef struct SJInterface_u1 SJInterface_u1;


struct SJInterface_u1 {
    void *reserved[3];
    void (*destroy)(SJ_u1 *sj);
    const void *(*get_uuid)(SJ_u1 *sj);
    void (*reset)(SJ_u1 *sj);
    void (*get_chunk)(SJ_u1 *sj, long channel, long max_size, SJCK_u1 *chunk);
    void (*unget_chunk)(SJ_u1 *sj, int channel, SJCK_u1 *chunk);
    void (*put_chunk)(SJ_u1 *sj, int channel, SJCK_u1 *chunk);
    int (*get_num_data)(SJ_u1 *sj, int channel);
    int (*is_get_chunk)(SJ_u1 *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ_u1 *sj, SJErrorCallback callback, void *object);
};

struct SJ_u1 {
    const SJInterface_u1 *interface;
};

















typedef struct AXRNAHandle_u1 {
    signed char used;
    unsigned char switches;
    signed char allocated_channels;
    signed char num_channels;
    int play_position;
    AXVPB *voices[2];
    RNAResource *resources[2];
    u32 aram_addresses[2];
    int buffer_size;
    int sample_rate;
    u32 request_owners[2];
    SJ_u1 *inputs[2];
    SJ_u1 *buffers[2];
    SJCK_u1 input_chunks[2];
    SJCK_u1 buffer_chunks[2];
// Hardware or OS state can change asynchronously.
    volatile int transfer_pending[2];
    int transfer_samples;
    int transfer_position;
// Hardware or OS state can change asynchronously.
    volatile int flash_pending[2];
    int flash_samples;
    int flash_position;
    int bits_per_sample;
    int output_volume;
    int output_pan[2];
    int surround_pan;
    int aux_a;
    int aux_b;
    int fader;
    short adjust_sample_rate;
    short sample_rate_state;
    int source_type;
    ARQRequest requests[2];
} AXRNAHandle_u1;

void AXRNA_SetPlaySw(AXRNAHandle_u1 *handle, int enabled);

void fn_80023168(AXVPB *voice, unsigned short state);

void fn_80023284(AXVPB *voice, AXPBADDR *address);

void fn_8005A648(void);

void fn_8005A628(void);

void fn_8005A5BC(const char *message);

static inline int axrna_get_play_switch_u2(const AXRNAHandle_u1 *handle) {
    if (handle == 0) {
        return -1;
    }
    return (handle->switches >> 1) & 1;
}

void AXRNA_SetPlaySw(AXRNAHandle_u1 *handle, int enabled) {
    AXPBADDR address;
    s32 last;
    s32 loop;
    s32 current;
    int channel;
    if (handle == 0) {
        return;
    }
    if (enabled == axrna_get_play_switch_u2(handle)) {
        return;
    }
    fn_8005A648();
    if (enabled == 1) {
        handle->play_position = -1;
        for (channel = 0; channel < handle->num_channels; channel++) {
            if (handle->voices[channel] != 0) {
                last = handle->buffer_size - 1;
                loop = handle->aram_addresses[channel];
                current = handle->aram_addresses[channel];
                address.loopFlag = 1;
                address.format = 10;
                address.loopAddressHi = loop >> 16;
                address.loopAddressLo = loop;
                address.endAddressHi = (loop + last) >> 16;
                address.endAddressLo = loop + last;
                address.currentAddressHi = current >> 16;
                address.currentAddressLo = current;
                fn_80023284(handle->voices[channel], &address);
                fn_80023168(handle->voices[channel], 1);
            }
        }
        handle->switches |= 2;
    } else if (enabled == 0) {
        for (channel = 0; channel < handle->num_channels; channel++) {
            if (handle->voices[channel] != 0) {
                fn_80023168(handle->voices[channel], 0);
            }
        }
        for (channel = 0; channel < handle->allocated_channels; channel++) {
            handle->buffers[channel]->interface->reset(handle->buffers[channel]);
        }
        handle->switches &= 1;
    } else {
        fn_8005A5BC("E1070309:Illigal parameter(sw).\n");
    }
    fn_8005A628();
}

/* --- dol/AXRNA_SetTransSw.c --- */
typedef struct SJCK_u2 {
    unsigned char *data;
    long len;
} SJCK_u2;

typedef struct SJ_u2 SJ_u2;

typedef struct SJInterface_u2 SJInterface_u2;


struct SJInterface_u2 {
    void *reserved[3];
    void (*destroy)(SJ_u2 *sj);
    const void *(*get_uuid)(SJ_u2 *sj);
    void (*reset)(SJ_u2 *sj);
    void (*get_chunk)(SJ_u2 *sj, long channel, long max_size, SJCK_u2 *chunk);
    void (*unget_chunk)(SJ_u2 *sj, int channel, SJCK_u2 *chunk);
    void (*put_chunk)(SJ_u2 *sj, int channel, SJCK_u2 *chunk);
    int (*get_num_data)(SJ_u2 *sj, int channel);
    int (*is_get_chunk)(SJ_u2 *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ_u2 *sj, SJErrorCallback callback, void *object);
};

struct SJ_u2 {
    const SJInterface_u2 *interface;
};

















typedef struct AXRNAHandle_u2 {
    signed char used;
    unsigned char switches;
    signed char allocated_channels;
    signed char num_channels;
    int play_position;
    AXVPB *voices[2];
    RNAResource *resources[2];
    u32 aram_addresses[2];
    int buffer_size;
    int sample_rate;
    u32 request_owners[2];
    SJ_u2 *inputs[2];
    SJ_u2 *buffers[2];
    SJCK_u2 input_chunks[2];
    SJCK_u2 buffer_chunks[2];
// Hardware or OS state can change asynchronously.
    volatile int transfer_pending[2];
    int transfer_samples;
    int transfer_position;
// Hardware or OS state can change asynchronously.
    volatile int flash_pending[2];
    int flash_samples;
    int flash_position;
    int bits_per_sample;
    int output_volume;
    int output_pan[2];
    int surround_pan;
    int aux_a;
    int aux_b;
    int fader;
    short adjust_sample_rate;
    short sample_rate_state;
    int source_type;
    ARQRequest requests[2];
} AXRNAHandle_u2;


// Hardware or OS state can change asynchronously.
const char *const volatile lbl_800927BC = "\nAXRNA Ver.1.02 Build:May  9 2003 17:10:58\n";
static const char *const lbl_800927C4__fzgx_offset_4[] = {
    "OFF",
    "ON ",
};

void *memset(void *dst, int c, unsigned long n);

#pragma section code_type ".fzgxpool"
static const void *fzgx_rodata_layout(int x) {
    if (x == 0) return lbl_800927BC;
    if (x == 1) return lbl_800927C4__fzgx_offset_4;
    if (x == 2) return "E1070309:Illigal parameter(sw).\n";
    return 0;
}
#pragma section code_type ".text"

static inline int axrna_get_transfer_switch_u2(AXRNAHandle_u2 *handle) {
    if (handle == 0) {
        return -1;
    }
    return handle->switches & 1;
}

void AXRNA_SetTransSw(AXRNAHandle_u2 *handle, int enabled) {
    long channel;
    long retry;
    long spin;

    if (handle == 0) {
        return;
    }
    if (enabled == axrna_get_transfer_switch_u2(handle)) {
        return;
    }
    if (enabled == 1) {
        fn_8005A648();
        for (channel = 0; channel < handle->num_channels; channel++) {
            handle->buffers[channel]->interface->reset(handle->buffers[channel]);
            memset(&handle->input_chunks[channel], 0, sizeof(SJCK_u2));
            memset(&handle->buffer_chunks[channel], 0, sizeof(SJCK_u2));
            memset(&handle->requests[channel], 0, sizeof(ARQRequest));
            handle->transfer_pending[channel] = 0;
        }
        handle->transfer_samples = 0;
        handle->transfer_position = 0;
        handle->flash_samples = 0;
        handle->flash_position = 0;
        handle->play_position = -1;
        handle->switches |= 1;
        fn_8005A628();
    } else if (enabled == 0) {
        for (channel = 0; channel < handle->num_channels; channel++) {
            for (retry = 0; retry < 200; retry++) {
                if (handle->transfer_pending[channel] == 0) {
                    break;
                }
                for (spin = 0; spin < 100000; spin++) {
                }
            }
            if (retry == 200) {
                fn_8005A5BC("E2071701:DMA transfer(data) to A-RAM did not finish.\n");
                return;
            }
            for (retry = 0; retry < 200; retry++) {
                if (handle->flash_pending[channel] == 0) {
                    break;
                }
                for (spin = 0; spin < 100000; spin++) {
                }
            }
            if (retry == 200) {
                fn_8005A5BC("E2071701:DMA transfer(flash) to A-RAM did not finish.\n");
                return;
            }
        }
        handle->switches &= 2;
    } else {
        fn_8005A5BC("E1070308:Illigal parameter(sw).\n");
    }
}


typedef void (*fn_8005B464_Fn0)(void *);

typedef struct fn_8005B464_Vtbl {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    fn_8005B464_Fn0 fn0;
} fn_8005B464_Vtbl;

typedef struct fn_8005B464_Node {
    fn_8005B464_Vtbl *vtable;
} fn_8005B464_Node;

typedef struct fn_8005B464_Obj {
    u8 unk0[2];
    s8 count;
    u8 unk3;
    u32 unk4;
    u32 field8;
    u32 unkC;
    u32 field10;
    u32 unk14[9];
    fn_8005B464_Node *field38;
} fn_8005B464_Obj;

void fn_8005BE98(void *);
void fn_80020ABC(void *);
extern void fn_80026D70(void *);
extern void fn_8005A628(void);
extern void fn_8005A648(void);

void AXRNA_Destroy(u32 arg0) {
    fn_8005B464_Obj *p;
    s32 i;

    if (arg0 != 0) {
        AXRNA_SetPlaySw((AXRNAHandle_u1 *)arg0, 0);
        AXRNA_SetTransSw((AXRNAHandle_u2 *)arg0, 0);
        p = (fn_8005B464_Obj *)arg0;
        i = 0;
        while (i < ((fn_8005B464_Obj *)arg0)->count) {
            if (p->field38 != 0) {
                p->field38->vtable->fn0(p->field38);
            }
            if (p->field10 != 0) {
                fn_8005BE98((void *)(p->field10));
            }
            fn_8005A648();
            if (p->field8 != 0) {
                fn_80026D70((void *)p->field8);
                fn_80020ABC((void *)(p->field8));
            }
            fn_8005A628();
            p = (fn_8005B464_Obj *)((u8 *)p + 4);
            i++;
        }
        memset((void *)arg0, 0, 232);
    }
}






extern int lbl_80132558;
extern int axrna_pan_tbl[31];

void fn_8005A648(void);
void fn_8005A628(void);
void fn_8005A5BC(const char *message);
RNAResource *RNARES_Create(void);
void fn_8005BE98(void *);
u32 fn_8005BE80(RNAResource *resource);
u32 fn_8005BE68(RNAResource *resource);
SJ *fn_80058498(void *buffer, long size, long extra);
AXVPB *fn_80020B3C(unsigned long priority, void (*callback)(void *), unsigned long user_context);
void fn_80020ABC(void *);
extern void fn_800230A4(void *, s32);
extern void fn_80023438(void *, void *);
void fn_80025EF4(AXVPB *voice, int mode, int input, int auxA, int auxB, int pan, int span, int fader);
void fn_80026D70(void *);
void fn_80026EE0(AXVPB *voice, int pan);
void axrna_voice_drop(void *voice);
void *memset(void *dst, int c, unsigned long n);


static inline void axrna_set_source_type(AXRNAHandle *handle, int source_type) {
    if (handle != 0) {
        handle->source_type = source_type;
        handle->sample_rate_state = 1;
    }
}

static inline void AXRNA_SetAdjsfreqFlg_inl(AXRNAHandle *handle, int enabled) {
    if (handle != 0) {
        handle->adjust_sample_rate = enabled;
    }
}

static inline void AXRNA_SetBitPerSmpl_inl(AXRNAHandle *handle, int bits) {
    if (handle != 0) {
        handle->bits_per_sample = bits;
    }
}

static inline void AXRNA_SetOutPan_inl(AXRNAHandle *handle, long channel, long pan) {
    AXVPB *voice;
    long clamped_pan;

    if (handle != 0) {
        if (channel < handle->allocated_channels) {
            clamped_pan = pan < 15 ? pan : 15;
            clamped_pan = clamped_pan > -15 ? clamped_pan : -15;
            if (clamped_pan != handle->output_pan[channel]) {
                handle->output_pan[channel] = clamped_pan;
                fn_8005A648();
                voice = handle->voices[channel];
                if (voice != 0) {
                    fn_80026EE0(voice, axrna_pan_tbl[clamped_pan + 15]);
                }
                fn_8005A628();
            }
        }
    }
}

static inline void AXRNA_SetSfreq_inl(AXRNAHandle *handle, int sample_rate) {
    AXPBSRC source;
    int channel;
    int adjusted_rate;

    if (handle == 0) {
        return;
    }
    handle->sample_rate = sample_rate;
    adjusted_rate = (sample_rate * 1124 + 1124) / 1125;
    for (channel = 0; channel < handle->allocated_channels; channel++) {
        fn_8005A648();
        if (handle->voices[channel] != 0) {
            if (handle->adjust_sample_rate == 1) {
                unsigned int rate = adjusted_rate;

                if (sample_rate == 32000 && handle->sample_rate_state == 0) {
                    axrna_set_source_type(handle, 0);
                }
                source.ratioHi = rate / 32000;
                source.ratioLo = (rate << 8) / 125;
            } else {
                source.ratioHi = sample_rate / 32000;
                source.ratioLo = ((sample_rate << 8) / 125) & 0xFFFF;
            }
            source.currentAddressFrac = 0;
            source.last_samples[0] = 0;
            source.last_samples[1] = 0;
            source.last_samples[2] = 0;
            source.last_samples[3] = 0;
            fn_800230A4(handle->voices[channel], handle->source_type);
            fn_80023438(handle->voices[channel], &source);
        }
        fn_8005A628();
    }
}

static inline void AXRNA_Destroy_inl(AXRNAHandle *handle) {
    int channel;

    if (handle == 0) {
        return;
    }
    AXRNA_SetPlaySw((AXRNAHandle_u1 *)handle, 0);
    AXRNA_SetTransSw((AXRNAHandle_u2 *)handle, 0);
    for (channel = 0; channel < handle->allocated_channels; channel++) {
        if (handle->buffers[channel] != 0) {
            handle->buffers[channel]->interface->destroy(handle->buffers[channel]);
        }
        if (handle->resources[channel] != 0) {
            fn_8005BE98((void *)(handle->resources[channel]));
        }
        fn_8005A648();
        if (handle->voices[channel] != 0) {
            fn_80026D70(handle->voices[channel]);
            fn_80020ABC((void *)(handle->voices[channel]));
        }
        fn_8005A628();
    }
    memset(handle, 0, sizeof(AXRNAHandle));
}

AXRNAHandle *AXRNA_Create(SJ **inputs, long max_channels) {
    AXRNAHandle *handle;
    unsigned int handle_index;
    unsigned int channel;

    if (max_channels <= 0) {
        fn_8005A5BC("E1070301:Illigal parameter(maxnch<=0).\n");
        return 0;
    }
    if (inputs == 0) {
        fn_8005A5BC("E1070302:Illigal parameter(sj=null).\n");
        return 0;
    }
    for (channel = 0; channel < max_channels; channel++) {
        if (inputs[channel] == 0) {
            fn_8005A5BC("E1070303:Illigal parameter(sj[]=null).\n");
            return 0;
        }
    }
    for (handle_index = 0; handle_index < 16; handle_index++) {
        if (axrna_obj[handle_index].used == 0) {
            break;
        }
    }
    if (handle_index == 16) {
        fn_8005A5BC("E1070304:Not enough RNA handle.\n");
        return 0;
    }

    handle = &axrna_obj[handle_index];
    handle->num_channels = max_channels;
    handle->allocated_channels = max_channels;
    for (channel = 0; channel < handle->allocated_channels; channel++) {
        handle->inputs[channel] = inputs[channel];
    }
    handle->output_volume = 0;
    handle->surround_pan = 127;
    handle->aux_a = -999;
    handle->aux_b = -999;
    handle->fader = 0;
    for (channel = 0; channel < handle->allocated_channels; channel++) {
        handle->request_owners[channel] =
            0x80000000 | (handle_index * 2 + channel);
        if ((handle->resources[channel] = RNARES_Create()) == 0) {
            fn_8005A5BC("E1070305:Can\x27t create RNARES.\n");
            AXRNA_Destroy_inl(handle);
            return 0;
        }
        handle->aram_addresses[channel] =
            fn_8005BE80(handle->resources[channel]);
        handle->buffer_size = fn_8005BE68(handle->resources[channel]);
        handle->buffers[channel] = fn_80058498(
            (void *)(handle->aram_addresses[channel] * 2),
            handle->buffer_size * 2, 0);
        if (handle->buffers[channel] == 0) {
            fn_8005A5BC("E1070306:Can\x27t create SJ.\n");
            AXRNA_Destroy_inl(handle);
            return 0;
        }
        if ((handle->voices[channel] = fn_80020B3C(31, axrna_voice_drop, 0)) == 0) {
            fn_8005A5BC("E1070307:Can\x27t acquire voice(AX).\n");
            AXRNA_Destroy_inl(handle);
            return 0;
        }
        fn_8005A648();
        if (handle->voices[channel] != 0) {
            fn_80025EF4(
                handle->voices[channel], 3, handle->output_volume,
                handle->aux_a, handle->aux_b, 64, handle->surround_pan,
                handle->fader);
        }
        fn_8005A628();
    }

    AXRNA_SetAdjsfreqFlg_inl(handle, lbl_80190C80);
    axrna_set_source_type(handle, lbl_80132558);
    handle->sample_rate_state = 0;
    AXRNA_SetSfreq_inl(handle, 48000);
    AXRNA_SetBitPerSmpl_inl(handle, 16);
    if (handle->allocated_channels == 2) {
        AXRNA_SetOutPan_inl(handle, 0, -15);
        AXRNA_SetOutPan_inl(handle, 1, 15);
    } else {
        AXRNA_SetOutPan_inl(handle, 0, 0);
    }
    handle->switches = 0;
    handle->used = 1;
    return handle;
}



/* --- dol/axrna_voice_drop.c --- */

void fn_80026D70(void *);


void axrna_voice_drop(void *voice_data) {
    AXVPB *voice = (AXVPB *)voice_data;
    int handle_index;
    int channel;
    for (handle_index = 0; handle_index < 16; handle_index++) {
        for (channel = 0; channel < 2; channel++) {
            if (voice == axrna_obj[handle_index].voices[channel]) {
                fn_80026D70(axrna_obj[handle_index].voices[channel]);
                axrna_obj[handle_index].voices[channel] = 0;
                return;
            }
        }
    }
}

/* --- dol/AXRNA_Finish.c --- */
void fn_80020ABC(void *);

void fn_80026D70(void *);

void *memset(void *destination, int value, unsigned long size);

void fn_8005A648(void);

void fn_8005A628(void);

void fn_8005BE98(void *);

void fn_8005BFB4(void);




extern u32 axrna_init_cnt;



void AXRNA_Finish(void) {
    int i;
    axrna_init_cnt--;
    if (axrna_init_cnt == 0) {
        for (i = 0; i < 16; i++) {
            if (axrna_obj[i].used == 1) {
                AXRNA_Destroy_inl(&axrna_obj[i]);
            }
        }
        memset(axrna_obj, 0, sizeof(axrna_obj));
        fn_8005BFB4();
    }
}


/* --- dol/AXRNA_Init.c --- */
// Hardware or OS state can change asynchronously.


void fn_8005C120(void);


void AXRNA_Init(void) {
    lbl_800927BC;
    if (axrna_init_cnt == 0) {
        fn_8005C120();
        memset(axrna_obj, 0, sizeof(axrna_obj));
        lbl_80190C7C = (u8 *)(((unsigned long)lbl_80190C8C__fzgx_offset_80 + 31) & ~31UL);
    }
    axrna_init_cnt++;
}

/* --- dol/AXRNA_EntryErrFunc.c --- */
/* --- dol/AXRNA_EntryErrFunc.c --- */
/* --- dol/AXRNA_EntryErrFunc.c --- */
extern u32 fn_8005A614(void);

void AXRNA_EntryErrFunc(void) {
    fn_8005A614();
}
