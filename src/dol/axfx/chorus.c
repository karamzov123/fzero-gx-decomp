#include "types.h"
#include "dolphin/axfx.h"
#include "dolphin/os/OSInterrupt.h"
#include "version.h"
#ifndef __MWERKS__
#include <stddef.h>
#endif

extern void *(*__AXFXAlloc)(u32);
extern u32 (*__AXFXFree)(void *);
const f64 i2fMagic_chorus = 4503601774854144.0;
static f32 rsmpTab12khz[512] = {
    0.0975036621f, 0.802215576f, 0.101593018f, -0.0009765625f, 0.0935058594f, 0.802032471f, 0.105804443f,
    -0.00103759766f, 0.0895996094f, 0.801696777f, 0.110107422f, -0.00115966797f, 0.0857849121f, 0.801177979f,
    0.114471436f, -0.00128173828f, 0.08203125f, 0.800476074f, 0.118927002f, -0.00140380859f, 0.0783691406f,
    0.799621582f, 0.123474121f, -0.00152587891f, 0.074798584f, 0.798614502f, 0.128143311f, -0.00164794922f,
    0.0713500977f, 0.797424316f, 0.132873535f, -0.00177001953f, 0.0679626465f, 0.796051025f, 0.137695312f,
    -0.00192260742f, 0.0646972656f, 0.794525146f, 0.142608643f, -0.00204467773f, 0.0614929199f, 0.79284668f,
    0.147613525f, -0.00219726562f, 0.0583496094f, 0.790985107f, 0.152709961f, -0.00231933594f, 0.0553283691f,
    0.78894043f, 0.157897949f, -0.00247192383f, 0.0523681641f, 0.786743164f, 0.16317749f, -0.0026550293f, 0.0494995117f,
    0.784423828f, 0.168518066f, -0.00280761719f, 0.0467224121f, 0.781890869f, 0.173980713f, -0.00299072266f,
    0.0440063477f, 0.779205322f, 0.179504395f, -0.00314331055f, 0.0414123535f, 0.776367188f, 0.185119629f,
    -0.00332641602f, 0.0388793945f, 0.773376465f, 0.190826416f, -0.00350952148f, 0.0364074707f, 0.770233154f,
    0.196594238f, -0.00369262695f, 0.0340270996f, 0.766937256f, 0.202484131f, -0.00387573242f, 0.0317382812f,
    0.76348877f, 0.208435059f, -0.00405883789f, 0.029510498f, 0.759857178f, 0.214447021f, -0.00427246094f,
    0.0273742676f, 0.756103516f, 0.220550537f, -0.00445556641f, 0.0252990723f, 0.752197266f, 0.226745605f,
    -0.00466918945f, 0.0233154297f, 0.748168945f, 0.233001709f, -0.00485229492f, 0.0213928223f, 0.743988037f,
    0.239318848f, -0.00506591797f, 0.0195617676f, 0.739654541f, 0.245727539f, -0.00531005859f, 0.017791748f,
    0.735198975f, 0.252197266f, -0.00552368164f, 0.0160522461f, 0.73059082f, 0.258728027f, -0.00570678711f,
    0.0144042969f, 0.725860596f, 0.265350342f, -0.00592041016f, 0.0128173828f, 0.721008301f, 0.272033691f,
    -0.00616455078f, 0.0113220215f, 0.716003418f, 0.278778076f, -0.00637817383f, 0.00988769531f, 0.710906982f,
    0.285583496f, -0.0065612793f, 0.0085144043f, 0.705657959f, 0.292449951f, -0.00677490234f, 0.00720214844f,
    0.700317383f, 0.299346924f, -0.00701904297f, 0.00592041016f, 0.694854736f, 0.306335449f, -0.00723266602f,
    0.00469970703f, 0.68927002f, 0.31338501f, -0.00741577148f, 0.00357055664f, 0.683563232f, 0.320465088f,
    -0.00762939453f, 0.00247192383f, 0.677734375f, 0.327606201f, -0.00787353516f, 0.00143432617f, 0.671844482f,
    0.334777832f, -0.0080871582f, 0.000457763672f, 0.66583252f, 0.34197998f, -0.00827026367f, -0.00048828125f,
    0.659729004f, 0.349243164f, -0.00845336914f, -0.00134277344f, 0.653533936f, 0.356567383f, -0.00863647461f,
    -0.00216674805f, 0.647216797f, 0.363891602f, -0.00885009766f, -0.00296020508f, 0.640838623f, 0.371276855f,
    -0.00903320312f, -0.00369262695f, 0.634338379f, 0.378692627f, -0.00921630859f, -0.00436401367f, 0.6277771f,
    0.386138916f, -0.00933837891f, -0.00497436523f, 0.621154785f, 0.393615723f, -0.0094909668f, -0.0055847168f,
    0.614440918f, 0.401092529f, -0.00964355469f, -0.0061340332f, 0.607635498f, 0.408599854f, -0.00979614258f,
    -0.00665283203f, 0.600769043f, 0.416107178f, -0.00991821289f, -0.00714111328f, 0.593841553f, 0.42364502f,
    -0.0100097656f, -0.00756835938f, 0.586853027f, 0.431213379f, -0.0101318359f, -0.00796508789f, 0.579772949f,
    0.438751221f, -0.0102233887f, -0.00833129883f, 0.572662354f, 0.44631958f, -0.0102844238f, -0.00866699219f,
    0.56552124f, 0.453887939f, -0.010345459f, -0.00897216797f, 0.558319092f, 0.461456299f, -0.0104064941f,
    -0.00921630859f, 0.551055908f, 0.469024658f, -0.0104064941f, -0.00946044922f, 0.543731689f, 0.476593018f,
    -0.0104064941f, -0.00967407227f, 0.536407471f, 0.484130859f, -0.0103759766f, -0.00985717773f, 0.529022217f,
    0.491668701f, -0.0103759766f, -0.0100097656f, 0.521606445f, 0.499176025f, -0.0103149414f, -0.0101318359f,
    0.514160156f, 0.50668335f, -0.0102539062f, -0.0102539062f, 0.50668335f, 0.514160156f, -0.0101318359f,
    -0.0103149414f, 0.499176025f, 0.521606445f, -0.0100097656f, -0.0103759766f, 0.491668701f, 0.529022217f,
    -0.00985717773f, -0.0103759766f, 0.484130859f, 0.536407471f, -0.00967407227f, -0.0104064941f, 0.476593018f,
    0.543731689f, -0.00946044922f, -0.0104064941f, 0.469024658f, 0.551055908f, -0.00921630859f, -0.0104064941f,
    0.461456299f, 0.558319092f, -0.00897216797f, -0.010345459f, 0.453887939f, 0.56552124f, -0.00866699219f,
    -0.0102844238f, 0.44631958f, 0.572662354f, -0.00833129883f, -0.0102233887f, 0.438751221f, 0.579772949f,
    -0.00796508789f, -0.0101318359f, 0.431213379f, 0.586853027f, -0.00756835938f, -0.0100097656f, 0.42364502f,
    0.593841553f, -0.00714111328f, -0.00991821289f, 0.416107178f, 0.600769043f, -0.00665283203f, -0.00979614258f,
    0.408599854f, 0.607635498f, -0.0061340332f, -0.00964355469f, 0.401092529f, 0.614440918f, -0.0055847168f,
    -0.0094909668f, 0.393615723f, 0.621154785f, -0.00497436523f, -0.00933837891f, 0.386138916f, 0.6277771f,
    -0.00436401367f, -0.00921630859f, 0.378692627f, 0.634338379f, -0.00369262695f, -0.00903320312f, 0.371276855f,
    0.640838623f, -0.00296020508f, -0.00885009766f, 0.363891602f, 0.647216797f, -0.00216674805f, -0.00863647461f,
    0.356567383f, 0.653533936f, -0.00134277344f, -0.00845336914f, 0.349243164f, 0.659729004f, -0.00048828125f,
    -0.00827026367f, 0.34197998f, 0.66583252f, 0.000457763672f, -0.0080871582f, 0.334777832f, 0.671844482f,
    0.00143432617f, -0.00787353516f, 0.327606201f, 0.677734375f, 0.00247192383f, -0.00762939453f, 0.320465088f,
    0.683563232f, 0.00357055664f, -0.00741577148f, 0.31338501f, 0.68927002f, 0.00469970703f, -0.00723266602f,
    0.306335449f, 0.694854736f, 0.00592041016f, -0.00701904297f, 0.299346924f, 0.700317383f, 0.00720214844f,
    -0.00677490234f, 0.292449951f, 0.705657959f, 0.0085144043f, -0.0065612793f, 0.285583496f, 0.710906982f,
    0.00988769531f, -0.00637817383f, 0.278778076f, 0.716003418f, 0.0113220215f, -0.00616455078f, 0.272033691f,
    0.721008301f, 0.0128173828f, -0.00592041016f, 0.265350342f, 0.725860596f, 0.0144042969f, -0.00570678711f,
    0.258728027f, 0.73059082f, 0.0160522461f, -0.00552368164f, 0.252197266f, 0.735198975f, 0.017791748f,
    -0.00531005859f, 0.245727539f, 0.739654541f, 0.0195617676f, -0.00506591797f, 0.239318848f, 0.743988037f,
    0.0213928223f, -0.00485229492f, 0.233001709f, 0.748168945f, 0.0233154297f, -0.00466918945f, 0.226745605f,
    0.752197266f, 0.0252990723f, -0.00445556641f, 0.220550537f, 0.756103516f, 0.0273742676f, -0.00427246094f,
    0.214447021f, 0.759857178f, 0.029510498f, -0.00405883789f, 0.208435059f, 0.76348877f, 0.0317382812f,
    -0.00387573242f, 0.202484131f, 0.766937256f, 0.0340270996f, -0.00369262695f, 0.196594238f, 0.770233154f,
    0.0364074707f, -0.00350952148f, 0.190826416f, 0.773376465f, 0.0388793945f, -0.00332641602f, 0.185119629f,
    0.776367188f, 0.0414123535f, -0.00314331055f, 0.179504395f, 0.779205322f, 0.0440063477f, -0.00299072266f,
    0.173980713f, 0.781890869f, 0.0467224121f, -0.00280761719f, 0.168518066f, 0.784423828f, 0.0494995117f,
    -0.0026550293f, 0.16317749f, 0.786743164f, 0.0523681641f, -0.00247192383f, 0.157897949f, 0.78894043f, 0.0553283691f,
    -0.00231933594f, 0.152709961f, 0.790985107f, 0.0583496094f, -0.00219726562f, 0.147613525f, 0.79284668f,
    0.0614929199f, -0.00204467773f, 0.142608643f, 0.794525146f, 0.0646972656f, -0.00192260742f, 0.137695312f,
    0.796051025f, 0.0679626465f, -0.00177001953f, 0.132873535f, 0.797424316f, 0.0713500977f, -0.00164794922f,
    0.128143311f, 0.798614502f, 0.074798584f, -0.00152587891f, 0.123474121f, 0.799621582f, 0.0783691406f,
    -0.00140380859f, 0.118927002f, 0.800476074f, 0.08203125f, -0.00128173828f, 0.114471436f, 0.801177979f,
    0.0857849121f, -0.00115966797f, 0.110107422f, 0.801696777f, 0.0895996094f, -0.00103759766f, 0.105804443f,
    0.802032471f, 0.0935058594f, -0.0009765625f, 0.101593018f, 0.802215576f, 0.0975036621f
};

/* Dolphin SDK axfx/chorus.c: the two delay-line resampling kernels are CodeWarrior asm
 * functions in the original (hand-scheduled FPR code with their own frames and the 2^52
 * int-to-float bias); the rest is C. */
#ifdef __MWERKS__
asm void do_src1(register void *info) {
    nofralloc
    stwu r1, -0x40(r1)
    stmw r26, 0x28(r1)
    lwz r4, 0xc(r3)
    lwz r5, 0x10(r3)
    lwz r6, 0x14(r3)
    lwz r8, 0x1c(r3)
    lwz r7, 0x20(r3)
    lwz r31, 0x4(r3)
    lwz r30, 0x0(r3)
    lwz r9, 0x8(r3)
    lis r10, 0x4330
    stw r10, 0x8(r1)
    stw r10, 0x10(r1)
    stw r10, 0x18(r1)
    stw r10, 0x20(r1)
    lis r10, i2fMagic_chorus@ha
    lfd f9, i2fMagic_chorus@l(r10)
    slwi r10, r5, 2
    lwz r11, 0x0(r9)
    lwz r29, 0x4(r9)
    lwz r28, 0x8(r9)
    lwzx r27, r31, r10
    xoris r11, r11, 0x8000
    xoris r29, r29, 0x8000
    stw r11, 0xc(r1)
    xoris r28, r28, 0x8000
    stw r29, 0x14(r1)
    xoris r27, r27, 0x8000
    stw r28, 0x1c(r1)
    lfd f1, 0x8(r1)
    stw r27, 0x24(r1)
    lfd f2, 0x10(r1)
    fsubs f1, f1, f9
    lfd f3, 0x18(r1)
    fsubs f2, f2, f9
    lfd f4, 0x20(r1)
    fsubs f3, f3, f9
    fsubs f4, f4, f9
    li r26, -0x4
    lis r12, rsmpTab12khz@ha
    addi r12, r12, rsmpTab12khz@l
    li r9, 0xa0
    mtctr r9
sample_loop:
    rlwinm r10, r4, 7, 21, 27
    addc r4, r4, r6
    add r10, r10, r12
    mcrxr cr0
    lfs f5, 0x0(r10)
    beq advance_input
    lfs f6, 0x4(r10)
    fmuls f10, f1, f5
    lfs f7, 0x8(r10)
    fmadds f10, f2, f6, f10
    lfs f8, 0xc(r10)
    fmadds f10, f3, f7, f10
    addi r30, r30, 0x4
    fmadds f10, f4, f8, f10
    fctiwz f10, f10
    stfiwx f10, r26, r30
    bdnz sample_loop
    b save_state
advance_input:
    addi r5, r5, 0x1
    lfs f6, 0x4(r10)
    fmuls f10, f1, f5
    cmpw r5, r8
    fmr f1, f2
    lfs f7, 0x8(r10)
    fmadds f10, f2, f6, f10
    fmr f2, f3
    lfs f8, 0xc(r10)
    fmadds f10, f3, f7, f10
    addi r30, r30, 0x4
    fmr f3, f4
    bne+ input_pos_checked
    mr r5, r7
input_pos_checked:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz last_output
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b sample_loop
last_output:
    fctiwz f10, f10
    stfiwx f10, r26, r30
save_state:
    lwz r9, 0x8(r3)
    fctiwz f1, f1
    fctiwz f2, f2
    fctiwz f3, f3
    stfiwx f1, r0, r9
    addi r10, r9, 0x4
    stfiwx f2, r0, r10
    addi r10, r9, 0x8
    stfiwx f3, r0, r10
    stw r4, 0xc(r3)
    stw r5, 0x10(r3)
    lmw r26, 0x28(r1)
    addi r1, r1, 0x40
    blr
}
#else
/* Resamples 160 samples with a 4-tap filter of 128 phases. Retail does not pick the phase by the
   top seven bits of the 32-bit position but by its top three below its low four (rlwinm by 7, where
   11 would give the seven); this keeps that. A carry out of the position moves the source ring on by one sample; do_src2 moves it
   by one more for every output (pitch 1.0 to 2.0). */
static void host_resample(void *info, s32 whole) {
    AXFX_CHORUS *c = (info - offsetof(AXFX_CHORUS, srcDest));
    const s32 *ring = c->srcSmpBase;
    s32 *out = c->srcDest;
    s32 *last = c->srcOld;
    f32 oldest_sample = last[0], older_sample = last[1], newer_sample = last[2], newest_sample = ring[c->srcPosHi];
    s32 i;

    for (i = 0; i < 160; i++) {
        const f32 *h = &rsmpTab12khz[((c->srcPosLo & 0xF) << 3 | c->srcPosLo >> 29) * 4];
        u32 position = c->srcPosLo + c->srcPitchLo;
        s32 steps = whole + (position < c->srcPosLo);

        c->srcPosLo = position;
        out[i] = (s32)(h[0] * oldest_sample + h[1] * older_sample + h[2] * newer_sample + h[3] * newest_sample);
        while (steps-- > 0) {
            if (++c->srcPosHi == c->trigger) c->srcPosHi = c->target;
            oldest_sample = older_sample;
            older_sample = newer_sample;
            newer_sample = newest_sample;
            newest_sample = ring[c->srcPosHi];
        }
    }
    last[0] = oldest_sample;
    last[1] = older_sample;
    last[2] = newer_sample;
}

void do_src1(void *info) { host_resample(info, 0); }
#endif

#ifdef __MWERKS__
asm void do_src2(register void *info) {
    nofralloc
    stwu r1, -0x40(r1)
    stmw r26, 0x28(r1)
    lwz r4, 0xc(r3)
    lwz r5, 0x10(r3)
    lwz r6, 0x14(r3)
    lwz r8, 0x1c(r3)
    lwz r7, 0x20(r3)
    lwz r31, 0x4(r3)
    lwz r30, 0x0(r3)
    lwz r9, 0x8(r3)
    lis r10, 0x4330
    stw r10, 0x8(r1)
    stw r10, 0x10(r1)
    stw r10, 0x18(r1)
    stw r10, 0x20(r1)
    lis r10, i2fMagic_chorus@ha
    lfd f9, i2fMagic_chorus@l(r10)
    slwi r10, r5, 2
    lwz r11, 0x0(r9)
    lwz r29, 0x4(r9)
    lwz r28, 0x8(r9)
    lwzx r27, r31, r10
    xoris r11, r11, 0x8000
    xoris r29, r29, 0x8000
    stw r11, 0xc(r1)
    xoris r28, r28, 0x8000
    stw r29, 0x14(r1)
    xoris r27, r27, 0x8000
    stw r28, 0x1c(r1)
    lfd f1, 0x8(r1)
    stw r27, 0x24(r1)
    lfd f2, 0x10(r1)
    fsubs f1, f1, f9
    lfd f3, 0x18(r1)
    fsubs f2, f2, f9
    lfd f4, 0x20(r1)
    fsubs f3, f3, f9
    fsubs f4, f4, f9
    li r26, -0x4
    lis r12, rsmpTab12khz@ha
    addi r12, r12, rsmpTab12khz@l
    li r9, 0xa0
    mtctr r9
sample_loop:
    rlwinm r10, r4, 7, 21, 27
    addc r4, r4, r6
    add r10, r10, r12
    mcrxr cr0
    addi r5, r5, 0x1
    lfs f5, 0x0(r10)
    beq advance_two_inputs
    lfs f6, 0x4(r10)
    fmuls f10, f1, f5
    cmpw r5, r8
    fmr f1, f2
    lfs f7, 0x8(r10)
    fmadds f10, f2, f6, f10
    fmr f2, f3
    lfs f8, 0xc(r10)
    fmadds f10, f3, f7, f10
    addi r30, r30, 0x4
    fmr f3, f4
    bne+ input_pos_checked
    mr r5, r7
input_pos_checked:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz finish
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b sample_loop
advance_two_inputs:
    cmpw r5, r8
    lfs f6, 0x4(r10)
    bne+ first_pos_checked
    mr r5, r7
first_pos_checked:
    slwi r11, r5, 2
    addi r5, r5, 0x1
    lwzx r29, r11, r31
    fmuls f10, f1, f5
    cmpw r5, r8
    xoris r29, r29, 0x8000
    fmr f1, f3
    lfs f7, 0x8(r10)
    stw r29, 0xc(r1)
    fmadds f10, f2, f6, f10
    lfs f8, 0xc(r10)
    fmadds f10, f3, f7, f10
    lfd f3, 0x8(r1)
    fmr f2, f4
    addi r30, r30, 0x4
    fsubs f3, f3, f9
    bne+ second_pos_checked
    mr r5, r7
second_pos_checked:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz finish
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b sample_loop
finish:
    fctiwz f10, f10
    stfiwx f10, r26, r30
    lwz r9, 0x8(r3)
    fctiwz f1, f1
    fctiwz f2, f2
    fctiwz f3, f3
    stfiwx f1, r0, r9
    addi r10, r9, 0x4
    stfiwx f2, r0, r10
    addi r10, r9, 0x8
    stfiwx f3, r0, r10
    stw r4, 0xc(r3)
    stw r5, 0x10(r3)
    lmw r26, 0x28(r1)
    addi r1, r1, 0x40
    blr
}
#else
void do_src2(void *info) { host_resample(info, 1); }
#endif

u32 AXFXChorusSettings(AXFX_CHORUS *chorus);

s32 AXFXChorusInit(AXFX_CHORUS *c) {
    s32 *left;
    s32 *right;
    s32 *sur;
    u32 i;
    BOOL old;

#if VERSION == VERSION_PAL
    if (c->baseDelay < 5 || c->baseDelay > 15 || c->variation < 0 || c->variation > 5 || c->period < 500 || c->period > 10000) {
        return 0;
    }
#endif

    old = OSDisableInterrupts();
    c->lastLeft[0] = __AXFXAlloc(0x1680);
    if (c->lastLeft[0] != NULL) {
        c->lastRight[0] = c->lastLeft[0] + 480;
        c->lastSur[0] = c->lastRight[0] + 480;
        for (i = 1; i < 3; i++) {
            c->lastLeft[i] = c->lastLeft[0] + i * 160;
            c->lastRight[i] = c->lastRight[0] + i * 160;
            c->lastSur[i] = c->lastSur[0] + i * 160;
        }
        left = c->lastLeft[0];
        right = c->lastRight[0];
        sur = c->lastSur[0];
        for (i = 0; i < 320; i++) {
            *left++ = 0;
            *right++ = 0;
            *sur++ = 0;
        }
        c->currentLast = 1;
        c->oldLeft[0] = c->oldLeft[1] = c->oldLeft[2] = c->oldLeft[3] = 0;
        c->oldRight[0] = c->oldRight[1] = c->oldRight[2] = c->oldRight[3] = 0;
        c->oldSur[0] = c->oldSur[1] = c->oldSur[2] = c->oldSur[3] = 0;
        c->trigger = 480;
        c->target = 0;
        OSRestoreInterrupts(old);
        return AXFXChorusSettings(c);
    }
    OSRestoreInterrupts(old);
    return 0;
}

s32 AXFXChorusShutdown(AXFX_CHORUS *chorus) {
    u32 interrupt_state;
    interrupt_state = OSDisableInterrupts();
    __AXFXFree(chorus->lastLeft[0]);
    OSRestoreInterrupts(interrupt_state);
    return 1;
}

u32 AXFXChorusSettings(AXFX_CHORUS *chorus) {
    u32 interrupt_state;

#if VERSION == VERSION_PAL
    if (chorus->baseDelay < 5 || chorus->baseDelay > 15 || chorus->variation < 0 || chorus->variation > 5 ||
        chorus->period < 500 || chorus->period > 10000) {
        return 0;
    }
#endif

    interrupt_state = OSDisableInterrupts();
    chorus->currentPosHi = 0x140 - ((chorus->baseDelay - 5) * 32);
    chorus->currentPosLo = 0;
    chorus->currentPosHi = (chorus->currentPosHi + ((chorus->currentLast - 1) * 160)) % 480;
    chorus->pitchOffsetPeriod = (((chorus->period / 5) + 1) & ~1);
    chorus->pitchOffsetPeriodCount = chorus->pitchOffsetPeriod / 2;
    chorus->pitchOffset = (chorus->variation << 16) / (chorus->pitchOffsetPeriod * 5);
    OSRestoreInterrupts(interrupt_state);
    return 1;
}

void AXFXChorusCallback(AXFXChorusBufferUpdate *bufferUpdate, AXFX_CHORUS *chorus) {
    u8 nextLast;

    u32 *leftDest;
    u32 *rightDest;
    u32 *surDest;
    u32 *leftSrc;
    u32 *rightSrc;
    u32 *surSrc;
    u32 i;
    s32 chan;

    leftSrc = bufferUpdate->left;
    rightSrc = bufferUpdate->right;
    surSrc = bufferUpdate->surround;
    nextLast = (chorus->currentLast + 1) % 3;
    leftDest = (u32 *)chorus->lastLeft[nextLast];
    rightDest = (u32 *)chorus->lastRight[nextLast];
    surDest = (u32 *)chorus->lastSur[nextLast];
    for (i = 0; i < 160; i++) {
        *leftDest++ = *leftSrc++;
        *rightDest++ = *rightSrc++;
        *surDest++ = *surSrc++;
    }
    chorus->srcPitchHi = ((chorus->pitchOffset >> 16) + 1);
    chorus->srcPitchLo = ((chorus->pitchOffset & 0xFFFF) << 16);
    if (--chorus->pitchOffsetPeriodCount == 0) {
        chorus->pitchOffsetPeriodCount = chorus->pitchOffsetPeriod;
        chorus->pitchOffset = (-chorus->pitchOffset);
    }
    for (chan = 0; (u32)chan < 3; chan++) {
        chorus->srcPosHi = chorus->currentPosHi;
        chorus->srcPosLo = chorus->currentPosLo;
        switch (chan) {
        case 0:
            chorus->srcSmpBase = (u32 *)chorus->lastLeft[0];
            chorus->srcDest = bufferUpdate->left;
            chorus->srcOld = chorus->oldLeft;
            break;
        case 1:
            chorus->srcSmpBase = (u32 *)chorus->lastRight[0];
            chorus->srcDest = bufferUpdate->right;
            chorus->srcOld = chorus->oldRight;
            break;
        case 2:
            chorus->srcSmpBase = (u32 *)chorus->lastSur[0];
            chorus->srcDest = bufferUpdate->surround;
            chorus->srcOld = chorus->oldSur;
            break;
        }
        switch (chorus->srcPitchHi) {
        case 0:
            do_src1(&chorus->srcDest);
            break;
        case 1:
            do_src2(&chorus->srcDest);
            break;
        }
    }
    chorus->currentPosHi = chorus->srcPosHi % 480;
    chorus->currentPosLo = chorus->srcPosLo;
    chorus->currentLast = nextLast;
}
