/* Built with the dol/ahx library flags (LIBRARIES in tools/fzgx/project.py). */
#include "sofdec/adx_status.h"
#include "sofdec/adx_lib.h"
#include "dol/ahx.h"
#include "types.h"
#include "sofdec/adxt.h"
#include "sofdec/adx_basic.h"

extern void (*adxt_destroy_cbf)(ADXTHandle *adxt);


void AhxAdxtExecPlayer(AdxBasicDecoder *decoder) {
    s32 i;
    AhxPlayer *player;

    ADXM_Lock();
    player = decoder->ahx_decoder;
    if (AhxPlayerGetState(player) == 0) {
        decoder->total_decoded_samples = 0;
        AhxPlayerStop(player);
    }
    if (decoder->status == ADXB_STATUS_START) {
        decoder->total_decoded_samples = 0;
        AhxPlayerStart(player);
        decoder->status = ADXB_STATUS_DECODING;
    } else if (decoder->status == ADXB_STATUS_DECODING) {
        for (i = 0; i < decoder->ahx_max_decoded_blocks; i++) {
            AhxPlayerExec(player);
        }
        decoder->decoded_samples = AhxPlayerGetDecodedSamples(player) - decoder->total_decoded_samples;
        decoder->total_decoded_samples += decoder->decoded_samples;
        decoder->decoded_data_length = AhxPlayerGetConsumedBytes(player);
        if (AhxPlayerGetState(player) == 3) {
            AhxPlayerStop(player);
            decoder->status = 0;
        }
    }
    ADXM_Unlock();
}

void AhxAdxtDestroyPlayer(ADXTHandle *adxt) {
    AdxBasicDecoder *decoder;
    AhxPlayer *player;

    ADXT_Stop(adxt);
    decoder = adxt->decoder->decoder;
    player = decoder->ahx_decoder;
    if (player != 0) {
        ADXM_Lock();
        AhxPlayerStop(player);
        AhxPlayerDestroy(player);
        decoder->ahx_decoder = 0;
        ADXM_Unlock();
        AhxPlayerFinish();
    }
}

void ADXT_DetachAHX(ADXTHandle *adxt) {
    if (adxt_destroy_cbf != 0) {
        adxt_destroy_cbf(adxt);
    }
}

void ADXT_AttachAHX(ADXTHandle *adxt, void *work, u32 size) {
    AdxSjdHandle *sjd;
    AdxBasicDecoder *decoder;
    SJ *input;
    AhxPlayer *player;

    ADXT_Stop(adxt);
    if (adxt_destroy_cbf != 0) {
        adxt_destroy_cbf(adxt);
    }
    AhxPlayerInit();
    sjd = adxt->decoder;
    input = adxt->stream_sj;
    decoder = sjd->decoder;
    ADXM_Lock();
    player = AhxPlayerCreate(input, 1, adxt->output_sj, work, size);
    if (player == 0) {
        ADXERR_CallErrFunc2("E1052501 ADXT_AttachAHX", "can not attach AHX.");
    } else {
        decoder->ahx_decoder = player;
        adxt_destroy_cbf = AhxAdxtDestroyPlayer;
        ahxExecFunc = AhxAdxtExecPlayer;
        ahxSetInputFunc = AhxPlayerSetInput;
        ADXM_Unlock();
    }
}
