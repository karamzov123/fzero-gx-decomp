/* dol/ahx is built with the same library flags as dol/adx: -sdata 0 -sdata2 0 -str reuse,readonly -use_lmw_stmw on -inline on,noauto (units.json extra_cflags, identical on every ahx unit). */
#include "types.h"
#include "sofdec/adxt.h"
#include "sofdec/adx_basic.h"

extern void (*adxt_destroy_cbf)(ADXTHandle *adxt);

extern void ADXT_Stop(ADXTHandle *adxt);
extern void ADXERR_CallErrFunc2(const char *, const char *);
extern void fn_8004EBB4(void);
extern void fn_8004EBD4(void);
extern u32 fn_80053EA0(AhxPlayer *);
extern u32 fn_80053EA8(AhxPlayer *);
extern void fn_80053EB0(AhxPlayer *);
extern void fn_800541EC(AhxPlayer *);
extern void fn_80054224(AhxPlayer *);
extern void fn_800542B4(AhxPlayer *, SJ *);
extern int fn_800542BC(AhxPlayer *);
extern void fn_800542C8(AhxPlayer *);
extern AhxPlayer *fn_80054354(SJ *, s32, SJ **, void *, u32);
extern s32 fn_800545B0(void);
extern s32 fn_80054608(void);

void fn_80051CC0(AdxBasicDecoder *decoder) {
    s32 i;
    AhxPlayer *player;

    fn_8004EBD4();
    player = decoder->ahx_decoder;
    if (fn_800542BC(player) == 0) {
        decoder->total_decoded_samples = 0;
        fn_800541EC(player);
    }
    if (decoder->status == 1) {
        decoder->total_decoded_samples = 0;
        fn_80054224(player);
        decoder->status = 2;
    } else if (decoder->status == 2) {
        for (i = 0; i < decoder->ahx_max_decoded_blocks; i++) {
            fn_80053EB0(player);
        }
        decoder->decoded_samples = fn_80053EA0(player) - decoder->total_decoded_samples;
        decoder->total_decoded_samples += decoder->decoded_samples;
        decoder->decoded_data_length = fn_80053EA8(player);
        if (fn_800542BC(player) == 3) {
            fn_800541EC(player);
            decoder->status = 0;
        }
    }
    fn_8004EBB4();
}

void fn_80051DC4(ADXTHandle *adxt) {
    AdxBasicDecoder *decoder;
    AhxPlayer *player;

    ADXT_Stop(adxt);
    decoder = adxt->decoder->decoder;
    player = decoder->ahx_decoder;
    if (player != 0) {
        fn_8004EBD4();
        fn_800541EC(player);
        fn_800542C8(player);
        decoder->ahx_decoder = 0;
        fn_8004EBB4();
        fn_800545B0();
    }
}

void fn_80051E30(ADXTHandle *adxt) {
    if (adxt_destroy_cbf != 0) {
        adxt_destroy_cbf(adxt);
    }
}

void fn_80051E64(ADXTHandle *adxt, void *work, u32 size) {
    AdxSjdHandle *sjd;
    AdxBasicDecoder *decoder;
    SJ *input;
    AhxPlayer *player;

    ADXT_Stop(adxt);
    if (adxt_destroy_cbf != 0) {
        adxt_destroy_cbf(adxt);
    }
    fn_80054608();
    sjd = adxt->decoder;
    input = adxt->stream_sj;
    decoder = sjd->decoder;
    fn_8004EBD4();
    player = fn_80054354(input, 1, adxt->output_sj, work, size);
    if (player == 0) {
        ADXERR_CallErrFunc2("E1052501 ADXT_AttachAHX", "can not attach AHX.");
    } else {
        decoder->ahx_decoder = player;
        adxt_destroy_cbf = fn_80051DC4;
        lbl_8017A280 = fn_80051CC0;
        lbl_8017A284 = fn_800542B4;
        fn_8004EBB4();
    }
}
