#include "types.h"
#include "sofdec/adx_basic.h"

/* AHX playback hooks, installed by the AHX library (ahx_adxt.c). */
void (*ahxExecFunc)(AdxBasicDecoder *decoder);

void ADXB_ExecOneAhx(AdxBasicDecoder *decoder) {
    ahxExecFunc(decoder);
}

void ADXB_SetAhxDecSmpl(AdxBasicDecoder *decoder, s32 samples) {
    decoder->ahx_max_decoded_samples = samples;
    decoder->ahx_max_decoded_blocks = samples / 96;
}

void (*ahxSetInputFunc)(AhxPlayer *player, SJ *input);

void ADXB_SetAhxInSj(AdxBasicDecoder *decoder, SJ *input) {
    AhxPlayer *player;

    player = decoder->ahx_decoder;
    if (player != 0) {
        ahxSetInputFunc(player, input);
    }
}
