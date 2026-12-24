#include "types.h"
#include "msl/string.h"
#include "sofdec/sj.h"

typedef struct AhxDecoder AhxDecoder;

typedef struct AhxPlayer {
    AhxDecoder *decoder;
    u8 used;
    s8 state;
    u8 channels;
    s8 end_on_empty_input;
    void *bitstream;
    SJ *input;
    SJ *output[2];
    u32 cleared_before_decoded;
    u32 decoded;
    u32 consumed;
    u32 total;
    s32 max;
    s32 callback_interval;
    s32 since_callback;
    u32 cleared_before_index;
    u32 index;
    void (*callback)(u32);
    u32 callback_arg;
    u32 cleared_after_callback;
    u32 cleared_before_work;
    u32 work;
} AhxPlayer;

extern s32 ahxPlayerRefs;
extern u32 ahxPlayerTimes[4];
extern AhxPlayer *ahxPlayerSlots[16];

extern s32 AhxBitsIsEnd(void *bits);
extern s32 AhxBitsGetBitPos(void *bits);
extern void AhxBitsDestroy(void *bits);
extern void *AhxBitsCreate(SJ *);
extern int AhxDecoderGetSamplesPerGranule(AhxDecoder *);
extern int AhxDecoderGetBitsPerSample(AhxDecoder *);
extern s32 AhxDecoderGetChannelCount(AhxDecoder *decoder);
extern s32 AhxDecoderDecodeGranule(AhxDecoder *, char *, char *, int);
extern s32 AhxDecoderIsFrameEnd(AhxDecoder *);
extern s32 AhxDecoderReadFrameHeader(void *obj);
extern void AhxDecoderReadStreamHeader(void *dec);
extern void AhxDecoderStart(void *decoder, void *bits);
extern void AhxDecoderStop(void *decoder);
extern void AhxDecoderDestroy(void *decoder);
extern void *AhxDecoderCreate(u32 *, u32);
extern void AhxDecoderFinish(void);
extern u32 AhxDecoderInit(const char *);
extern int AhxGetTimeStub(void);
extern void SJ_SplitChunk(const SJCK *source, int nbyte, SJCK *first, SJCK *remainder);

void AhxPlayerDecodeGranule(AhxPlayer *player);

u32 AhxPlayerGetDecodedSamples(AhxPlayer *player) {
    return player->decoded;
}

u32 AhxPlayerGetConsumedBytes(AhxPlayer *player) {
    return player->consumed;
}

void AhxPlayerExec(AhxPlayer *player) {
    if (player->state == 2) {
        AhxPlayerDecodeGranule(player);
    } else if (player->state == 1) {
        SJ *input = player->input;

        if (input->interface->get_num_data(input, 1) >= 36) {
            AhxDecoderReadStreamHeader(player->decoder);
            AhxDecoderReadFrameHeader(player->decoder);
            player->end_on_empty_input = 1;
            player->state = 2;
        }
    }
}

/* Decoder queries through the player. Retail keeps the first result in its saved register without the copy a
 * named local assigned straight from the call would get, as for an inlined function's value. */
static inline s32 AhxPlayerGetSamplesPerGranule(AhxPlayer *player) {
    return AhxDecoderGetSamplesPerGranule(player->decoder);
}

static inline s32 AhxPlayerGetBitsPerSample(AhxPlayer *player) {
    return AhxDecoderGetBitsPerSample(player->decoder);
}

static inline s32 AhxPlayerGetChannelCount(AhxPlayer *player) {
    return AhxDecoderGetChannelCount(player->decoder);
}

void AhxPlayerDecodeGranule(AhxPlayer *player) {
    s32 count;
    s32 j;
    SJCK items[2];
    SJCK temps[2];
    s32 interval;
    AhxDecoder *decoder;
    SJ **list;
    s32 size;
    s32 n;
    char *second;
    SJ *obj;
    SJ *input;
    s32 i;
    s32 byte_count;
    char *lo;
    s32 t;
    s32 lim;

    second = 0;
    list = player->output;
    decoder = player->decoder;
    input = player->input;
    if (player->end_on_empty_input == 1) {
        t = input->interface->get_num_data(input, 1);
        if (!t) {
            t = AhxBitsIsEnd(player->bitstream);
            if (t == 1) {
                player->state = 3;
                return;
            }
        }
    }
    count = AhxPlayerGetSamplesPerGranule(player);
    size = AhxPlayerGetBitsPerSample(player) / 8;
    obj = player->output[0];
    t = obj->interface->get_num_data(obj, 0);
    if (t / size < count) {
        return;
    }
    if (AhxDecoderIsFrameEnd(decoder) != 0) {
        ahxPlayerTimes[2] = AhxGetTimeStub();
        t = AhxDecoderReadFrameHeader(decoder);
        if (t == 1) {
            player->state = 3;
            return;
        }
        ahxPlayerTimes[3] = AhxGetTimeStub();
    }
    n = AhxPlayerGetChannelCount(player);
    memset(items, 0, sizeof(items));
    byte_count = count * size;
    for (i = 0; i < n; i++) {
        list[i]->interface->get_chunk(list[i], 0, byte_count, &items[i]);
    }
    lo = (char *)items[0].data;
    if (n == 2) {
        second = (char *)items[1].data;
    }
    if ((s32)((u32)items[0].len >> 1) != count) {
        while (1) {
        }
    }
    ahxPlayerTimes[0] = AhxGetTimeStub();
    count = AhxDecoderDecodeGranule(decoder, lo, second, count);
    ahxPlayerTimes[1] = AhxGetTimeStub();
    byte_count = count * size;
    for (j = 0; j < n; j++) {
        SJ_SplitChunk(&items[j], byte_count, &items[j], &temps[j]);
        list[j]->interface->put_chunk(list[j], 1, &items[j]);
        list[j]->interface->unget_chunk(list[j], 0, &temps[j]);
    }
    player->decoded += count;
    player->consumed = ((s32)AhxBitsGetBitPos(player->bitstream) + 7) / 8;
    player->total += count;
    player->since_callback += count;
    interval = player->callback_interval;
    lim = interval;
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

void AhxPlayerStop(AhxPlayer *player) {
    AhxDecoderStop(player->decoder);
    player->state = 0;
}

void AhxPlayerStart(AhxPlayer *player) {
    void *bitstream;

    player->cleared_before_decoded = 0;
    player->decoded = 0;
    player->consumed = 0;
    player->total = 0;
    player->max = 0x7FFFFFFF;
    player->callback_interval = -1;
    player->since_callback = 0;
    player->cleared_before_index = 0;
    player->end_on_empty_input = 0;
    bitstream = player->bitstream;
    if (bitstream != 0) {
        player->bitstream = 0;
        AhxBitsDestroy(bitstream);
    }
    player->bitstream = AhxBitsCreate(player->input);
    AhxDecoderStart(player->decoder, player->bitstream);
    player->state = 1;
}

void AhxPlayerSetInput(AhxPlayer *player, SJ *input) {
    player->input = input;
}

int AhxPlayerGetState(AhxPlayer *player) {
    return player->state;
}

void AhxPlayerDestroy(AhxPlayer *player) {
    u32 index;
    void *value;

    if (player != 0) {
        value = player->bitstream;
        index = player->index;
        if (value != 0) {
            player->bitstream = 0;
            AhxBitsDestroy(value);
        }
        value = player->decoder;
        if (value != 0) {
            player->decoder = 0;
            AhxDecoderDestroy(value);
        }
        memset(player, 0, 0x4C);
        ahxPlayerSlots[index] = 0;
    }
}

AhxPlayer *AhxPlayerCreate(SJ *input, s32 channels, SJ **output, AhxPlayer *work, u32 size) {
    s32 index;
    AhxPlayer *player;
    s32 i;

    for (index = 0; index < 16; index++) {
        if (ahxPlayerSlots[index] == 0) {
            break;
        }
    }
    if (index == 16) {
        return 0;
    }

    memset(work, 0, size);
    {
        AhxPlayer **table = ahxPlayerSlots;

        table[index] = work;
        player = table[index];
    }
    player->index = index;
    player->bitstream = AhxBitsCreate(input);
    if (player->bitstream == 0) {
        return 0;
    }
    player->decoder = AhxDecoderCreate(&player->work, 0x2BCC);
    if (player->decoder == 0) {
        return 0;
    }

    player->channels = channels;
    player->input = input;
    for (i = 0; i < channels; i++) {
        player->output[i] = output[i];
    }
    player->state = 0;
    player->cleared_before_decoded = 0;
    player->decoded = 0;
    player->consumed = 0;
    player->total = 0;
    player->max = 0x7FFFFFFF;
    player->callback_interval = -1;
    player->since_callback = 0;
    player->cleared_before_index = 0;
    player->end_on_empty_input = 0;
    player->callback = 0;
    player->callback_arg = 0;
    player->cleared_after_callback = 0;
    player->cleared_before_work = 0;
    player->used = 1;
    return player;
}

s32 AhxPlayerFinish(void) {
    if (ahxPlayerRefs == 1) {
        memset(ahxPlayerSlots, 0, sizeof(ahxPlayerSlots));
        AhxDecoderFinish();
    }
    return ahxPlayerRefs--;
}

const char *const ahxBuildString = "\nAHX/GC Ver.1.24 Build:May  9 2003 17:10:03\n";

s32 AhxPlayerInit(void) {
    const char *version = ahxBuildString;

    if (ahxPlayerRefs == 0) {
        AhxDecoderInit(version);
        memset(ahxPlayerSlots, 0, sizeof(ahxPlayerSlots));
    }
    return ahxPlayerRefs++;
}

AhxPlayer *ahxPlayerSlots[16];
u32 ahxPlayerTimes[4];
s32 ahxPlayerRefs;
