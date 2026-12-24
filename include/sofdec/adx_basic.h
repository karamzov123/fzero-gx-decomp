#ifndef SOFDEC_ADX_BASIC_H
#define SOFDEC_ADX_BASIC_H

#include "types.h"
#include "sofdec/adxt.h"
#include "sofdec/sj.h"

/* CRI ADX basic decoder: ADPCM expander (ADXPD, adx_xpnd.c), header decoding (adx_dcd.c) and the decoder object
 * (ADXB, adx_bsc.c) that also plays WAV, AIFF, AU, SPSD and, through hooks, AHX. */

typedef struct AdxXpndParams {
    /* 0x00 */ s32 channel_count;
    /* 0x04 */ const s8 *input;
    /* 0x08 */ s32 num_blocks;
    /* 0x0C */ s16 *output_left;
    /* 0x10 */ s16 *output_right;
} AdxXpndParams;

typedef struct AdxXpnd {
    /* 0x00 */ s32 used;
    /* 0x04 */ s32 index;
    /* 0x08 */ s32 mode;
    /* 0x0C */ s32 status;
    /* 0x10 */ s32 num_decoded_blocks;
    /* 0x14 */ AdxXpndParams params;
    /* 0x28 */ s16 delay[2][2]; /* [sample][channel] */
    /* 0x30 */ s16 coefficients[2];
    /* 0x34 */ s16 random_state;
    /* 0x36 */ s16 random_multiplier;
    /* 0x38 */ s16 random_increment;
    /* 0x3A */ s16 reserved;
} AdxXpnd; /* 0x3C */

typedef void (*AdxGetWriteInfo)(void *object, s32 *write_position, s32 *room, s32 *loop_samples);
typedef void (*AdxAddWriteInfo)(void *object, s32 data_length, s32 samples);

typedef struct AdxDecodeParams {
    /* 0x00 */ const u16 *input;
    /* 0x04 */ s32 input_blocks;
    /* 0x08 */ s32 channel_count;
    /* 0x0C */ s32 block_size;
    /* 0x10 */ s32 samples_per_block;
    /* 0x14 */ s16 *pcm_buffer;
    /* 0x18 */ s32 pcm_size;
    /* 0x1C */ s32 pcm_distance;
    /* 0x20 */ s32 write_position;
    /* 0x24 */ s32 room;
    /* 0x28 */ s32 loop_samples;
} AdxDecodeParams;

typedef struct AhxPlayer AhxPlayer;

typedef struct AdxBasicDecoder {
    /* 0x00 */ s16 used;
    /* 0x02 */ s16 header_decoded;
    /* 0x04 */ s32 status;
    /* 0x08 */ AdxXpnd *expander;
    /* 0x0C */ s8 encoding;
    /* 0x0D */ s8 bits_per_sample;
    /* 0x0E */ s8 channel_count;
    /* 0x0F */ s8 block_length;
    /* 0x10 */ s32 samples_per_block;
    /* 0x14 */ s32 sample_rate;
    /* 0x18 */ s32 total_samples;
    /* 0x1C */ s16 coefficient;
    /* 0x20 */ s32 loop_insert_samples;
    /* 0x24 */ s16 loop_count;
    /* 0x26 */ s16 loop_type;
    /* 0x28 */ s32 loop_start_sample;
    /* 0x2C */ s32 loop_start_offset;
    /* 0x30 */ s32 loop_end_sample;
    /* 0x34 */ s32 loop_end_offset;
    /* 0x38 */ s32 max_channels;
    /* 0x3C */ s16 *pcm_buffer;
    /* 0x40 */ s32 pcm_size;
    /* 0x44 */ s32 pcm_distance;
    /* 0x48 */ AdxDecodeParams decode;
    /* 0x74 */ s32 cleared_74;
    /* 0x78 */ AdxGetWriteInfo get_write_info;
    /* 0x7C */ void *get_write_object;
    /* 0x80 */ AdxAddWriteInfo add_write_info;
    /* 0x84 */ void *add_write_object;
    /* 0x88 */ s32 total_decoded_samples;
    /* 0x8C */ s32 current_write_position;
    /* 0x90 */ s32 decoded_samples;
    /* 0x94 */ s32 decoded_data_length;
    /* 0x98 */ s16 format_type; /* 0: ADX, 1: WAV, 2: SPSD, 3: AIFF, 4: AU, 10: AHX */
    /* 0x9A */ s16 codec_type;  /* of WAV, AIFF, AU and SPSD: 0: 16 bits, 1: 8 bits, 2: 4 bits (AU: A-law/mu-law) */
    /* 0x9C */ s16 default_key[3];
    /* 0xA2 */ s16 snapshot_key[3];
    /* 0xA8 */ s16 delay_left[2];
    /* 0xAC */ s16 delay_right[2];
    /* 0xB0 */ AhxPlayer *ahx_decoder;
    /* 0xB4 */ s32 ahx_max_decoded_samples;
    /* 0xB8 */ s32 ahx_max_decoded_blocks;
    /* 0xBC */ s32 ainf_length;
    /* 0xC0 */ u8 ainf[16];
    /* 0xD0 */ s16 default_out_volume;
    /* 0xD2 */ s16 default_pan[2];
} AdxBasicDecoder; /* 0xD8 */

/* Stream-joint decoder (ADXSJD, adx_sjd.c): feeds an ADXB decoder from one stream joint and fills one per channel. */
enum { ADXSJD_MAX_CHANNELS = 2 };

typedef void (*AdxSjdTrapCallback)(void *object);
typedef void (*AdxSjdOutputCallback)(void *object, s32 channel, u8 *data, s32 length);

struct AdxSjdHandle {
    s8 used;
    s8 status;
    s8 channel_count;
    s8 wait_for_input;
    AdxBasicDecoder *decoder;
    SJ *input;
    SJ *output[ADXSJD_MAX_CHANNELS];
    SJCK input_chunk;
    SJCK output_chunk[ADXSJD_MAX_CHANNELS];
    s32 decoded_samples;
    s32 decoded_data_length;
    s32 decode_position;
    s32 max_decode_samples;
    s32 trap_num_samples;
    s32 trap_count;
    s32 trap_data_length;
    AdxSjdTrapCallback trap_callback;
    void *trap_object;
    AdxSjdOutputCallback output_callback;
    void *output_object;
    u8 spsd_info[0x40];
    s32 header_length;
};

/* adx_dcd.c */
s32 ADX_CalcHdrInfoLen(s32 flag, s32 subtrahend, s32 value, s32 divisor);
s32 ADX_DecodeFooter(const u8 *buffer, s32 length, s16 *data_length);
s32 ADX_DecodeInfoAinf(const u8 *buffer, s32 length, s32 *ainf_length, u8 *ainf, s16 *default_out_volume,
                       s16 *default_pan);
s32 ADX_DecodeInfoExLoop(const u8 *buffer, s32 length, s32 *insert_samples, s16 *loop_count, s16 *loop_type,
                         s32 *start_sample, s32 *start_offset, s32 *end_sample, s32 *end_offset);
s32 ADX_DecodeInfoExIdly(const u8 *buffer, s32 length, s16 *delay_left, s16 *delay_right);
s32 ADX_DecodeInfoExVer(const u8 *buffer, s32 length, u8 *version, u8 *revision);
s32 ADX_DecodeInfoExADPCM2(const u8 *buffer, s32 length, s16 *coefficient);
s32 ADX_DecodeInfo(const u8 *buffer, s32 length, s16 *data_length, s8 *encoding, s8 *bits_per_sample,
                   s8 *block_length, s8 *channel_count, s32 *sample_rate, s32 *total_samples,
                   s32 *samples_per_block);
s32 ADX_ScanInfoCode(const u8 *buffer, s32 length, s16 *data_length);
void ADX_GetCoefficient(s32 cutoff, s32 sample_rate, s16 *coefficient0, s16 *coefficient1);

/* adx_xpnd.c */
void ADXPD_ExecHndl(AdxXpnd *expander);
s32 ADXPD_GetNumBlk(AdxXpnd *expander);
void ADXPD_Reset(AdxXpnd *expander);
void ADXPD_Stop(AdxXpnd *expander);
void ADXPD_Start(AdxXpnd *expander);
s32 ADXPD_EntrySte(AdxXpnd *expander, const s8 *input, s32 num_blocks, s16 *output_left, s16 *output_right);
s32 ADXPD_EntryMono(AdxXpnd *expander, const s8 *input, s32 num_blocks, s16 *output);
s32 ADXPD_GetStat(AdxXpnd *expander);
void ADXPD_Destroy(AdxXpnd *expander);
void ADXPD_GetExtPrm(AdxXpnd *expander, s16 *state, s16 *multiplier, s16 *increment);
void ADXPD_SetExtPrm(AdxXpnd *expander, s16 state, s16 multiplier, s16 increment);
void ADXPD_GetDly(AdxXpnd *expander, s16 *delay_left, s16 *delay_right);
void ADXPD_SetDly(AdxXpnd *expander, s16 *delay_left, s16 *delay_right);
void ADXPD_SetCoef(AdxXpnd *expander, s32 sample_rate, s32 cutoff);
AdxXpnd *ADXPD_Create(void);
void ADXPD_Init(void);

/* The per-format decoders behind ADXB_ExecHndl and ADXB_DecodeHeader. */
void ADXB_ExecOneWav(AdxBasicDecoder *decoder);
s32 ADXB_CheckWav(const u8 *input);
s32 ADXB_DecodeHeaderWav(AdxBasicDecoder *decoder, u8 *input, s32 length);
void ADXB_ExecOneAiff(AdxBasicDecoder *decoder);
s32 ADXB_CheckAiff(const u8 *input);
s32 ADXB_DecodeHeaderAiff(AdxBasicDecoder *decoder, u8 *input, s32 length);
void ADXB_ExecOneAu(AdxBasicDecoder *decoder);
s32 ADXB_CheckAu(const u8 *input);
s32 ADXB_DecodeHeaderAu(AdxBasicDecoder *decoder, u8 *input, s32 length);
void ADXB_ExecOneSpsd(AdxBasicDecoder *decoder);
s32 ADXB_CheckSpsd(const u8 *input);
s32 ADXB_DecodeHeaderSpsd(AdxBasicDecoder *decoder, u8 *input, s32 length);
void ADXB_ExecOneAhx(AdxBasicDecoder *decoder);

/* adx_bahx.c: the AHX library installs its two hooks here. */
extern void (*ahxExecFunc)(AdxBasicDecoder *decoder);
extern void (*ahxSetInputFunc)(AhxPlayer *player, SJ *input);
void ADXB_SetAhxDecSmpl(AdxBasicDecoder *decoder, s32 samples);
void ADXB_SetAhxInSj(AdxBasicDecoder *decoder, SJ *input);

/* adx_bsc.c */
AdxBasicDecoder *ADXB_Create(s32 max_channels, s16 *pcm_buffer, s32 pcm_size, s32 pcm_distance);
void ADXB_Destroy(AdxBasicDecoder *decoder); /* ADXB_Destroy */
void ADXB_Init(void);
s32 ADXB_DecodeHeader(AdxBasicDecoder *decoder, u8 *input, s32 length);
void ADXB_EntryGetWrFunc(AdxBasicDecoder *decoder, AdxGetWriteInfo function, void *object);
s16 *ADXB_GetPcmBuf(AdxBasicDecoder *decoder);
s32 ADXB_GetFormat(AdxBasicDecoder *decoder);
s32 ADXB_GetSfreq(AdxBasicDecoder *decoder);
s32 ADXB_GetNumChan(AdxBasicDecoder *decoder);
s32 ADXB_GetOutBps(AdxBasicDecoder *decoder);
s32 ADXB_GetBlkSmpl(AdxBasicDecoder *decoder);
s32 ADXB_GetTotalNumSmpl(AdxBasicDecoder *decoder);
s32 ADXB_GetNumLoop(AdxBasicDecoder *decoder);
s32 ADXB_GetLpStartPos(AdxBasicDecoder *decoder);
s32 ADXB_GetLpStartOfst(AdxBasicDecoder *decoder);
s32 ADXB_GetLpEndPos(AdxBasicDecoder *decoder);
s32 ADXB_GetLpEndOfst(AdxBasicDecoder *decoder);
s32 ADXB_GetAinfLen(AdxBasicDecoder *decoder);
s32 ADXB_GetDefOutVol(AdxBasicDecoder *decoder);
s32 ADXB_GetDefPan(AdxBasicDecoder *decoder, s32 channel);
void ADXB_TakeSnapshot(AdxBasicDecoder *decoder);
void ADXB_RestoreSnapshot(AdxBasicDecoder *decoder);
s32 ADXB_GetStat(AdxBasicDecoder *decoder);
void ADXB_EntryData(AdxBasicDecoder *decoder, const u8 *input, s32 length);
void ADXB_Start(AdxBasicDecoder *decoder);
void ADXB_Stop(AdxBasicDecoder *decoder);
void ADXB_Reset(AdxBasicDecoder *decoder);
s32 ADXB_GetDecDtLen(AdxBasicDecoder *decoder);
s32 ADXB_GetDecNumSmpl(AdxBasicDecoder *decoder);
void ADXB_ExecHndl(AdxBasicDecoder *decoder);

#endif
