#include "types.h"
#include "sofdec/adx_basic.h"

/* AHX playback hooks, installed by the AHX library (ahx_adxt.c). */
void (*lbl_8017A280)(AdxBasicDecoder *decoder);

void ADXB_ExecOneAhx(AdxBasicDecoder *decoder) {
    lbl_8017A280(decoder);
}

void ADXB_SetAhxDecSmpl(AdxBasicDecoder *decoder, s32 samples) {
    decoder->ahx_max_decoded_samples = samples;
    decoder->ahx_max_decoded_blocks = samples / 96;
}

void (*lbl_8017A284)(AhxPlayer *player, SJ *input);

void ADXB_SetAhxInSj(AdxBasicDecoder *decoder, SJ *input) {
    AhxPlayer *player;

    player = decoder->ahx_decoder;
    if (player != 0) {
        lbl_8017A284(player, input);
    }
}
