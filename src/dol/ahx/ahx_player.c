#include "types.h"
#include "msl/string.h"
#include "sofdec/sj.h"

typedef struct AhxPlayer {
    uintptr_t decoder;
    u8 used;
    s8 state;
    u8 channels;
    s8 flushing;
    uintptr_t bitstream;
    SJ *input;
    SJ *output[2];
    u32 unk_18;
    u32 decoded;
    u32 consumed;
    u32 total;
    s32 max;
    s32 limit;
    s32 since_callback;
    u32 unk_34;
    u32 index;
    void (*callback)(u32);
    u32 callback_arg;
    u32 unk_44;
    u32 unk_48;
    u32 work;
} AhxPlayer;

extern s32 lbl_801873D8;
extern u32 lbl_801873DC[4];
extern AhxPlayer *lbl_801873EC[16];

extern s32 fn_80050180(void *bits);
#ifdef __MWERKS__
extern s32 fn_800501EC(void *bits);
#else
extern s32 fn_800501EC(void *bits);
#endif
extern void fn_800504BC(void *bits);
extern void *fn_800504EC(SJ *);
#ifdef __MWERKS__
extern int fn_80050F64(uintptr_t);
extern int fn_80050F6C(uintptr_t);
#else
extern int fn_80050F64(void);
extern int fn_80050F6C(void);
#define fn_80050F64(decoder) (fn_80050F64)()
#define fn_80050F6C(decoder) (fn_80050F6C)()
#endif
extern s32 fn_80050F74(void *decoder);
extern s32 fn_80050F90(uintptr_t, uintptr_t, uintptr_t, s32);
#ifdef __MWERKS__
extern s32 fn_800510C4(uintptr_t);
#else
extern u32 fn_800510C4(uintptr_t);
#endif
extern s32 fn_800510D8(void *obj);
extern void fn_80051448(void *dec);
extern void fn_80051594(void *decoder, void *bits);
extern void fn_80051678(void *decoder);
extern void fn_8005174C(void *arg0);
extern void *fn_800517C0(u32 *, u32);
extern void fn_8005190C(void);
extern u32 fn_80051958(const char *);
extern int fn_80053A30(void);
extern void SJ_SplitChunk(const SJCK *source, int nbyte, SJCK *first, SJCK *remainder);

void fn_80053F38(AhxPlayer *player);

u32 fn_80053EA0(AhxPlayer *player) {
    return player->decoded;
}

u32 fn_80053EA8(AhxPlayer *player) {
    return player->consumed;
}

void fn_80053EB0(AhxPlayer *player) {
    if (player->state == 2) {
        fn_80053F38(player);
    } else if (player->state == 1) {
        SJ *input = player->input;

        if (input->interface->get_num_data(input, 1) >= 36) {
            fn_80051448((void *)player->decoder);
            fn_800510D8((void *)player->decoder);
            player->flushing = 1;
            player->state = 2;
        }
    }
}

/* Decoder queries through the player. Retail keeps the first result in its saved register without the copy a
 * named local assigned straight from the call would get, as for an inlined function's value. */
static inline s32 ahxply_samples_per_frame(AhxPlayer *player) {
    return fn_80050F64(player->decoder);
}

static inline s32 ahxply_bits_per_sample(AhxPlayer *player) {
    return fn_80050F6C(player->decoder);
}

static inline s32 ahxply_channels(AhxPlayer *player) {
    return fn_80050F74((void *)player->decoder);
}

void fn_80053F38(AhxPlayer *player) {
    s32 count;
    s32 j;
    SJCK items[2];
    SJCK temps[2];
    s32 total_2;
    uintptr_t stream;
    SJ **list;
    s32 size;
    s32 n;
    uintptr_t second;
    SJ *obj;
    SJ *obj2;
    s32 i;
    s32 total;
    uintptr_t lo;
    s32 t;
    s32 lim;

    second = 0;
    list = player->output;
    stream = player->decoder;
    obj2 = player->input;
    if (player->flushing == 1) {
        t = obj2->interface->get_num_data(obj2, 1);
        if (!t) {
            t = fn_80050180((void *)player->bitstream);
            if (t == 1) {
                player->state = 3;
                return;
            }
        }
    }
    count = ahxply_samples_per_frame(player);
    size = ahxply_bits_per_sample(player) / 8;
    obj = player->output[0];
    t = obj->interface->get_num_data(obj, 0);
    if (t / size < count) {
        return;
    }
    if (fn_800510C4(stream) != 0) {
        lbl_801873DC[2] = fn_80053A30();
        t = fn_800510D8((void *)stream);
        if (t == 1) {
            player->state = 3;
            return;
        }
        lbl_801873DC[3] = fn_80053A30();
    }
    n = ahxply_channels(player);
    memset(items, 0, 0x10);
    total = count * size;
    for (i = 0; i < n; i++) {
        list[i]->interface->get_chunk(list[i], 0, total, &items[i]);
    }
    lo = (uintptr_t)items[0].data;
    if (n == 2) {
        second = (uintptr_t)items[1].data;
    }
    if ((s32)((u32)items[0].len >> 1) != count) {
        while (1) {
        }
    }
    lbl_801873DC[0] = fn_80053A30();
    count = fn_80050F90(stream, lo, second, count);
    lbl_801873DC[1] = fn_80053A30();
    total = count * size;
    for (j = 0; j < n; j++) {
        SJ_SplitChunk(&items[j], total, &items[j], &temps[j]);
        list[j]->interface->put_chunk(list[j], 1, &items[j]);
        list[j]->interface->unget_chunk(list[j], 0, &temps[j]);
    }
    player->decoded += count;
    player->consumed = ((s32)fn_800501EC((void *)player->bitstream) + 7) / 8;
    player->total += count;
    player->since_callback += count;
    total_2 = player->limit;
    lim = total_2;
    if (lim < 0) {
        return;
    }
    if (player->since_callback < lim) {
        return;
    }
    if (player->callback == 0) {
        return;
    }
    player->callback(player->callback_arg);
}

void fn_800541EC(AhxPlayer *player) {
    fn_80051678((void *)player->decoder);
    player->state = 0;
}

void fn_80054224(AhxPlayer *player) {
    uintptr_t bitstream;

    player->unk_18 = 0;
    player->decoded = 0;
    player->consumed = 0;
    player->total = 0;
    player->max = 0x7FFFFFFF;
    player->limit = -1;
    player->since_callback = 0;
    player->unk_34 = 0;
    player->flushing = 0;
    bitstream = player->bitstream;
    if (bitstream != 0) {
        player->bitstream = 0;
        fn_800504BC((void *)bitstream);
    }
    player->bitstream = (uintptr_t)fn_800504EC(player->input);
    fn_80051594((void *)player->decoder, (void *)player->bitstream);
    player->state = 1;
}

void fn_800542B4(AhxPlayer *player, SJ *input) {
    player->input = input;
}

int fn_800542BC(AhxPlayer *player) {
    return player->state;
}

void fn_800542C8(AhxPlayer *player) {
    u32 index;
    uintptr_t value;

    if (player != 0) {
        value = player->bitstream;
        index = player->index;
        if (value != 0) {
            player->bitstream = 0;
            fn_800504BC((void *)value);
        }
        value = player->decoder;
        if (value != 0) {
            player->decoder = 0;
            fn_8005174C((void *)value);
        }
        memset(player, 0, 0x4C);
        lbl_801873EC[index] = 0;
    }
}

AhxPlayer *fn_80054354(SJ *input, s32 channels, SJ **output, AhxPlayer *work, u32 size) {
    s32 index;
    AhxPlayer *player;
    s32 i;

    for (index = 0; index < 16; index++) {
        if (lbl_801873EC[index] == 0) {
            break;
        }
    }
    if (index == 16) {
        return 0;
    }

    memset(work, 0, size);
    {
        AhxPlayer **table = lbl_801873EC;

        table[index] = work;
        player = table[index];
    }
    player->index = index;
    player->bitstream = (uintptr_t)fn_800504EC(input);
    if (player->bitstream == 0) {
        return 0;
    }
    player->decoder = (uintptr_t)fn_800517C0(&player->work, 0x2BCC);
    if (player->decoder == 0) {
        return 0;
    }

    player->channels = channels;
    player->input = input;
    for (i = 0; i < channels; i++) {
        player->output[i] = output[i];
    }
    player->state = 0;
    player->unk_18 = 0;
    player->decoded = 0;
    player->consumed = 0;
    player->total = 0;
    player->max = 0x7FFFFFFF;
    player->limit = -1;
    player->since_callback = 0;
    player->unk_34 = 0;
    player->flushing = 0;
    player->callback = 0;
    player->callback_arg = 0;
    player->unk_44 = 0;
    player->unk_48 = 0;
    player->used = 1;
    return player;
}

s32 fn_800545B0(void) {
    if (lbl_801873D8 == 1) {
        memset(lbl_801873EC, 0, sizeof(lbl_801873EC));
        fn_8005190C();
    }
    return lbl_801873D8--;
}

const char *const lbl_80091388 = "\nAHX/GC Ver.1.24 Build:May  9 2003 17:10:03\n";

s32 fn_80054608(void) {
    const char *version = lbl_80091388;

    if (lbl_801873D8 == 0) {
        fn_80051958(version);
        memset(lbl_801873EC, 0, sizeof(lbl_801873EC));
    }
    return lbl_801873D8++;
}

AhxPlayer *lbl_801873EC[16];
u32 lbl_801873DC[4];
s32 lbl_801873D8;
