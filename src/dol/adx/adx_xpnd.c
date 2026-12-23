#include "types.h"
#include "msl/string.h"
#include "sofdec/adx_basic.h"

extern s32 ADX_DecodeMono4(const s8 *input, s32 num_blocks, s16 *output, s16 delay[2],
                       s16 coefficient0, s16 coefficient1, s16 *random_state,
                       s16 random_multiplier, s16 random_increment);
extern s32 ADX_DecodeSte4(const s8 *input, s32 num_blocks, s16 *output_left,
                       s16 delay_left[2], s16 *output_right, s16 delay_right[2],
                       s16 coefficient0, s16 coefficient1, s16 *random_state,
                       s16 random_multiplier, s16 random_increment);

s32 lbl_8017E5B8;
AdxXpnd lbl_8017E5BC[16];

void ADXPD_ExecHndl(AdxXpnd *decoder) {
    if (decoder->status == 1) {
        decoder->status = 2;
    }
    if (decoder->status == 2) {
        if (decoder->params.channel_count == 1) {
            decoder->num_decoded_blocks = ADX_DecodeMono4(
                decoder->params.input, decoder->params.num_blocks, decoder->params.output_left,
                decoder->delay[0], decoder->coefficients[0], decoder->coefficients[1],
                &decoder->random_state, decoder->random_multiplier, decoder->random_increment);
        } else {
            decoder->num_decoded_blocks = ADX_DecodeSte4(
                decoder->params.input, decoder->params.num_blocks, decoder->params.output_left,
                decoder->delay[0], decoder->params.output_right, decoder->delay[1],
                decoder->coefficients[0], decoder->coefficients[1], &decoder->random_state,
                decoder->random_multiplier, decoder->random_increment);
            if ((decoder->num_decoded_blocks % 2) == 1) {
                lbl_8017E5B8 = 1;
            }
        }
        decoder->status = 3;
    }
}

s32 ADXPD_GetNumBlk(AdxXpnd *expander) {
    return expander->num_decoded_blocks;
}

void ADXPD_Reset(AdxXpnd *expander) {
    if (expander->status == 3) {
        expander->status = 0;
    }
}

void ADXPD_Stop(AdxXpnd *expander) {
    expander->status = 0;
    memset(expander->delay, 0, sizeof(expander->delay));
}

void ADXPD_Start(AdxXpnd *expander) {
    if (expander->status == 0) {
        expander->num_decoded_blocks = 0;
        expander->status = 1;
    }
}

s32 ADXPD_EntrySte(AdxXpnd *expander, const s8 *input, s32 num_blocks, s16 *output_left, s16 *output_right) {
    if (expander->status == 0) {
        expander->params.channel_count = 2;
        expander->params.input = input;
        expander->params.num_blocks = num_blocks;
        expander->params.output_left = output_left;
        expander->params.output_right = output_right;
        return 1;
    }
    return 0;
}

s32 ADXPD_EntryMono(AdxXpnd *expander, const s8 *input, s32 num_blocks, s16 *output) {
    if (expander->status == 0) {
        expander->params.channel_count = 1;
        expander->params.input = input;
        expander->params.num_blocks = num_blocks;
        expander->params.output_left = output;
        expander->params.output_right = 0;
        return 1;
    }
    return 0;
}

s32 ADXPD_GetStat(AdxXpnd *expander) {
    return expander->status;
}

void ADXPD_Destroy(AdxXpnd *expander) {
    if (expander != 0) {
        expander->used = 0;
        memset(expander, 0, sizeof(*expander));
    }
}

void ADXPD_GetExtPrm(AdxXpnd *expander, s16 *state, s16 *multiplier, s16 *increment) {
    *state = expander->random_state;
    *multiplier = expander->random_multiplier;
    *increment = expander->random_increment;
}

void ADXPD_SetExtPrm(AdxXpnd *expander, s16 state, s16 multiplier, s16 increment) {
    expander->random_state = state;
    expander->random_multiplier = multiplier;
    expander->random_increment = increment;
}

void ADXPD_GetDly(AdxXpnd *expander, s16 *delay_left, s16 *delay_right) {
    delay_left[0] = expander->delay[0][0];
    delay_right[0] = expander->delay[0][1];
    delay_left[1] = expander->delay[1][0];
    delay_right[1] = expander->delay[1][1];
}

void ADXPD_SetDly(AdxXpnd *expander, s16 *delay_left, s16 *delay_right) {
    expander->delay[0][0] = delay_left[0];
    expander->delay[0][1] = delay_right[0];
    expander->delay[1][0] = delay_left[1];
    expander->delay[1][1] = delay_right[1];
}

void ADXPD_SetCoef(AdxXpnd *expander, s32 sample_rate, s32 cutoff) {
    ADX_GetCoefficient(cutoff, sample_rate, &expander->coefficients[0], &expander->coefficients[1]);
}

AdxXpnd *ADXPD_Create(void) {
    s32 index;
    AdxXpnd *candidate;
    AdxXpnd *decoder;
    candidate = lbl_8017E5BC;
    for (index = 0; index < 16; candidate++, index++) {
        if (candidate->used == 0) {
            break;
        }
    }
    if (index == 16) {
        return 0;
    }
    decoder = &lbl_8017E5BC[index];
    memset(decoder, 0, sizeof(*decoder));
    decoder->used = 1;
    decoder->index = index;
    decoder->mode = 0;
    decoder->status = 0;
    ADX_GetCoefficient(500, 44100, &decoder->coefficients[0], &decoder->coefficients[1]);
    memset(decoder->delay, 0, sizeof(decoder->delay));
    return decoder;
}

void ADXPD_Init(void) {
    memset(lbl_8017E5BC, 0, sizeof(lbl_8017E5BC));
}
