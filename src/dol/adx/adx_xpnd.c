#include "sofdec/adx_status.h"
#include "sofdec/adx_lib.h"
#include "types.h"
#include "msl/string.h"
#include "sofdec/adx_basic.h"


s32 adxpd_odd_block;
AdxXpnd adxpd_obj[16];

void ADXPD_ExecHndl(AdxXpnd *decoder) {
    if (decoder->status == ADXPD_STATUS_START) {
        decoder->status = ADXPD_STATUS_DECODING;
    }
    if (decoder->status == ADXPD_STATUS_DECODING) {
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
                adxpd_odd_block = 1;
            }
        }
        decoder->status = ADXPD_STATUS_DONE;
    }
}

s32 ADXPD_GetNumBlk(AdxXpnd *expander) {
    return expander->num_decoded_blocks;
}

void ADXPD_Reset(AdxXpnd *expander) {
    if (expander->status == ADXPD_STATUS_DONE) {
        expander->status = ADXPD_STATUS_STOP;
    }
}

void ADXPD_Stop(AdxXpnd *expander) {
    expander->status = ADXPD_STATUS_STOP;
    memset(expander->delay, 0, sizeof(expander->delay));
}

void ADXPD_Start(AdxXpnd *expander) {
    if (expander->status == ADXPD_STATUS_STOP) {
        expander->num_decoded_blocks = 0;
        expander->status = ADXPD_STATUS_START;
    }
}

s32 ADXPD_EntrySte(AdxXpnd *expander, const s8 *input, s32 num_blocks, s16 *output_left, s16 *output_right) {
    if (expander->status == ADXPD_STATUS_STOP) {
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
    if (expander->status == ADXPD_STATUS_STOP) {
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
    candidate = adxpd_obj;
    for (index = 0; index < 16; candidate++, index++) {
        if (candidate->used == 0) {
            break;
        }
    }
    if (index == 16) {
        return 0;
    }
    decoder = &adxpd_obj[index];
    memset(decoder, 0, sizeof(*decoder));
    decoder->used = 1;
    decoder->index = index;
    decoder->mode = 0;
    decoder->status = ADXPD_STATUS_STOP;
    ADX_GetCoefficient(500, 44100, &decoder->coefficients[0], &decoder->coefficients[1]);
    memset(decoder->delay, 0, sizeof(decoder->delay));
    return decoder;
}

void ADXPD_Init(void) {
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}
