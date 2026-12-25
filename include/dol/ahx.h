#ifndef DOL_AHX_H
#define DOL_AHX_H

#include "sofdec/adxt.h"
#include "types.h"
#include "dol/mpeg_audio.h"
#include "sofdec/sj.h"

/* CRI AHX decoder (dol/ahx): bit reader, frame decoder, synthesis filter and the player on top of them. */

/* A bit reader over an SJ stream. The buffer holds up to 32 bits and refills from the current chunk. */
typedef struct AhxBits {
    s32 used;
    SJ *sj;
    s32 buffer;
    s32 bits_left;
    s32 bit_pos;
    s32 sj_size;
    s32 chunk_size;
    SJCK chunk;
    s32 remaining;
    u8 *cursor;
} AhxBits;

/* One synthesis object: a 1024-float ring per channel, addressed from a shared window and transform table. */
typedef struct AhxSynth {
    u8 active;
    s8 index;
    u8 pad_2[2];
    u32 offset[2];
    f32 *matrix;
    f32 *window;
    f32 ring[2][0x400];
} AhxSynth;

typedef void (*AhxSynthFn)(f32 *ring, f32 *window, s16 *out);

typedef struct AhxPair {
    u32 a;
    u32 b;
} AhxPair;

typedef struct AhxStreamInfo {
    /* 0x00 */ s32 header_read;
    /* 0x04 */ s32 channels;
    /* 0x08 */ s32 sample_rate;
    /* 0x0C */ s32 total_samples;
    /* 0x10 */ s32 subbands;
    /* 0x14 */ s32 joint_bound;
    /* 0x18 */ MpaAllocEntry (*alloc)[16];
    /* 0x1C */ AhxPair channel0_info_head;
    /* 0x24 */ s32 channel0_info_tail;
    /* 0x28 */ AhxPair channel1_info_head;
    /* 0x30 */ s32 channel1_info_tail;
} AhxStreamInfo;

/* Decoder state: the frame header fields at 0x354, the stream info at 0x384 and the per-channel tables at 0x3B8. */
typedef struct AhxDecoder {
    f32 *samples;
    u8 sample_buffer[0x340]; /* samples points at its first 32-byte boundary */
    u8 used;
    u8 frame_ready;
    s8 index;
    u8 pad_347;
    s32 granule;
    AhxBits *bits;
    AhxSynth *synth;
    s32 mpeg_id;
    s32 layer;
    s32 has_crc;
    s32 bitrate_index;
    s32 sample_rate_index;
    s32 padding;
    s32 private_bit;
    s32 mode;
    s32 mode_extension;
    s32 copyright;
    s32 original;
    s32 emphasis;
    AhxStreamInfo info;
    s32 subband_tables[16][32];
} AhxDecoder;

typedef struct AhxPlayer {
    AhxDecoder *decoder;
    u8 used;
    s8 state;
    u8 channels;
    s8 end_on_empty_input;
    AhxBits *bitstream;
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
    void (*callback)(void *);
    void *callback_arg;
    u32 cleared_after_callback;
    u32 cleared_before_work;
} AhxPlayer;

/* The work area behind a player: the decoder and its synthesis object. */
typedef struct AhxPlayerWork {
    AhxDecoder decoder;
    AhxSynth synth;
} AhxPlayerWork;

/* ahx_bits.c */
s32 AhxBitsSearchSync(AhxBits *bits);
s32 AhxBitsIsEnd(AhxBits *bits);
s32 AhxBitsGetBitPos(AhxBits *bits);
s32 AhxBitsRead(AhxBits *bits, s32 count);
void AhxBitsDestroy(AhxBits *bits);
AhxBits *AhxBitsCreate(SJ *sj);

/* ahx_decode.c */
int AhxDecoderGetSamplesPerGranule(AhxDecoder *decoder);
int AhxDecoderGetBitsPerSample(AhxDecoder *decoder);
s32 AhxDecoderGetChannelCount(AhxDecoder *decoder);
s32 AhxDecoderDecodeGranule(AhxDecoder *decoder, s16 *left, s16 *right, s32 count);
s32 AhxDecoderIsFrameEnd(AhxDecoder *decoder);
s32 AhxDecoderReadFrameHeader(AhxDecoder *decoder);
void AhxDecoderReadStreamHeader(AhxDecoder *decoder);
void AhxDecoderStart(AhxDecoder *decoder, AhxBits *bits);
void AhxDecoderStop(AhxDecoder *decoder);
void AhxDecoderDestroy(AhxDecoder *decoder);
AhxDecoder *AhxDecoderCreate(AhxDecoder *decoder, u32 size);
void AhxDecoderFinish(void);
u32 AhxDecoderInit(const char *version);

/* ahx_synth.c, ahx_synthobj.c, ahx_transform.c */
void AhxSynthApplyMatrix(f32 *in, f32 *matrix, f32 *out);
int AhxGetTimeStub(void);
void AhxSynthDestroy(AhxSynth *synth);
AhxSynth *AhxSynthCreate(AhxSynth *synth, u32 size);
void AhxSynthFinish(void);
void AhxSynthInit(void);
void AhxSynthFilter(AhxSynth *synth, f32 *input, s32 channel, s16 *out);
/* dol/ahx/ahx_adxt.c */
void ADXT_DetachAHX(ADXTHandle *adxt);
void ADXT_AttachAHX(ADXTHandle *adxt, void *work, u32 size);
/* dol/ahx/ahx_player.c */
u32 AhxPlayerGetDecodedSamples(AhxPlayer *player);
u32 AhxPlayerGetConsumedBytes(AhxPlayer *player);
void AhxPlayerExec(AhxPlayer *player);
void AhxPlayerStop(AhxPlayer *player);
void AhxPlayerStart(AhxPlayer *player);
void AhxPlayerSetInput(AhxPlayer *player, SJ *input);
int AhxPlayerGetState(AhxPlayer *player);
void AhxPlayerDestroy(AhxPlayer *player);
AhxPlayer *AhxPlayerCreate(SJ *input, s32 channels, SJ **output, AhxPlayer *work, u32 size);
s32 AhxPlayerFinish(void);
s32 AhxPlayerInit(void);
/* dol/ahx/ahx_synth.c */
void AhxSynthWindowPos15(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos14(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos13(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos12(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos11(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos10(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos9(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos8(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos7(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos6(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos5(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos4(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos3(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos2(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos1(f32 *ring, f32 *window, s16 *out);
void AhxSynthWindowPos0(f32 *ring, f32 *window, s16 *out);

/* dol/ahx/ahx_bits.c */
extern u32 ahxBitsReadCount;
u32 AhxGetBitAllocTable(u32 index, MpaAllocEntry (**table)[16]);
/* dol/ahx/ahx_table.c */
extern u32 ahxBitMasks[];
extern s32 ahxStereoBounds[3][4];
extern s32 ahxSampleRates[2][4];
extern s8 ahxUngroup3[];
extern s8 ahxUngroup5[];
extern s8 ahxUngroup9[];
extern f32 ahxSynthWindowTable[512 + 32];
extern AhxSynthFn ahxSynthWindowFuncs[16];

#endif
