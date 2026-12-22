#include "types.h"
#include "dolphin/os/OSInterrupt.h"
#include "version.h"
#ifndef __MWERKS__
#include <stddef.h>
#endif

typedef struct AXFXChorusSrc {
    u32 *unk_0;
    u32 *unk_4;
    u32 *unk_8;
} AXFXChorusSrc;

typedef struct AXFXChorus {
    s32 *lastLeft[3];
    s32 *lastRight[3];
    s32 *lastSur[3];
    u8 currentLast;
    u8 pad_25[3];
    s32 oldLeft[4];
    s32 oldRight[4];
    s32 oldSur[4];
    u32 unk_58;
    u32 unk_5c;
    s32 unk_60;
    u32 unk_64;
    u32 unk_68;
    u32 *unk_6c;
    u32 *unk_70;
    void *unk_74;
    u32 unk_78;
    u32 unk_7c;
    u32 unk_80;
    s32 unk_84;
    u32 trigger;
    u32 target;
    u32 baseDelay;
    u32 variation;
    u32 period;
} AXFXChorus;

extern void *(*__AXFXAlloc)(u32);
extern u32 (*__AXFXFree)(void *);
const f64 lbl_801A6FF8 = 4503601774854144.0;
static f32 lbl_80128190[512] = {
    0.0975036621f, 0.802215576f, 0.101593018f, -0.0009765625f, 0.0935058594f, 0.802032471f, 0.105804443f, -0.00103759766f, 0.0895996094f, 0.801696777f, 0.110107422f, -0.00115966797f, 0.0857849121f, 0.801177979f, 0.114471436f, -0.00128173828f, 0.08203125f, 0.800476074f, 0.118927002f, -0.00140380859f, 0.0783691406f, 0.799621582f, 0.123474121f, -0.00152587891f, 0.074798584f, 0.798614502f, 0.128143311f, -0.00164794922f, 0.0713500977f, 0.797424316f, 0.132873535f, -0.00177001953f, 0.0679626465f, 0.796051025f, 0.137695312f, -0.00192260742f, 0.0646972656f, 0.794525146f, 0.142608643f, -0.00204467773f, 0.0614929199f, 0.79284668f, 0.147613525f, -0.00219726562f, 0.0583496094f, 0.790985107f, 0.152709961f, -0.00231933594f, 0.0553283691f, 0.78894043f, 0.157897949f, -0.00247192383f, 0.0523681641f, 0.786743164f, 0.16317749f, -0.0026550293f, 0.0494995117f, 0.784423828f, 0.168518066f, -0.00280761719f, 0.0467224121f, 0.781890869f, 0.173980713f, -0.00299072266f, 0.0440063477f, 0.779205322f, 0.179504395f, -0.00314331055f, 0.0414123535f, 0.776367188f, 0.185119629f, -0.00332641602f, 0.0388793945f, 0.773376465f, 0.190826416f, -0.00350952148f, 0.0364074707f, 0.770233154f, 0.196594238f, -0.00369262695f, 0.0340270996f, 0.766937256f, 0.202484131f, -0.00387573242f, 0.0317382812f, 0.76348877f, 0.208435059f, -0.00405883789f, 0.029510498f, 0.759857178f, 0.214447021f, -0.00427246094f, 0.0273742676f, 0.756103516f, 0.220550537f, -0.00445556641f, 0.0252990723f, 0.752197266f, 0.226745605f, -0.00466918945f, 0.0233154297f, 0.748168945f, 0.233001709f, -0.00485229492f, 0.0213928223f, 0.743988037f, 0.239318848f, -0.00506591797f, 0.0195617676f, 0.739654541f, 0.245727539f, -0.00531005859f, 0.017791748f, 0.735198975f, 0.252197266f, -0.00552368164f, 0.0160522461f, 0.73059082f, 0.258728027f, -0.00570678711f, 0.0144042969f, 0.725860596f, 0.265350342f, -0.00592041016f, 0.0128173828f, 0.721008301f, 0.272033691f, -0.00616455078f, 0.0113220215f, 0.716003418f, 0.278778076f, -0.00637817383f, 0.00988769531f, 0.710906982f, 0.285583496f, -0.0065612793f, 0.0085144043f, 0.705657959f, 0.292449951f, -0.00677490234f, 0.00720214844f, 0.700317383f, 0.299346924f, -0.00701904297f, 0.00592041016f, 0.694854736f, 0.306335449f, -0.00723266602f, 0.00469970703f, 0.68927002f, 0.31338501f, -0.00741577148f, 0.00357055664f, 0.683563232f, 0.320465088f, -0.00762939453f, 0.00247192383f, 0.677734375f, 0.327606201f, -0.00787353516f, 0.00143432617f, 0.671844482f, 0.334777832f, -0.0080871582f, 0.000457763672f, 0.66583252f, 0.34197998f, -0.00827026367f, -0.00048828125f, 0.659729004f, 0.349243164f, -0.00845336914f, -0.00134277344f, 0.653533936f, 0.356567383f, -0.00863647461f, -0.00216674805f, 0.647216797f, 0.363891602f, -0.00885009766f, -0.00296020508f, 0.640838623f, 0.371276855f, -0.00903320312f, -0.00369262695f, 0.634338379f, 0.378692627f, -0.00921630859f, -0.00436401367f, 0.6277771f, 0.386138916f, -0.00933837891f, -0.00497436523f, 0.621154785f, 0.393615723f, -0.0094909668f, -0.0055847168f, 0.614440918f, 0.401092529f, -0.00964355469f, -0.0061340332f, 0.607635498f, 0.408599854f, -0.00979614258f, -0.00665283203f, 0.600769043f, 0.416107178f, -0.00991821289f, -0.00714111328f, 0.593841553f, 0.42364502f, -0.0100097656f, -0.00756835938f, 0.586853027f, 0.431213379f, -0.0101318359f, -0.00796508789f, 0.579772949f, 0.438751221f, -0.0102233887f, -0.00833129883f, 0.572662354f, 0.44631958f, -0.0102844238f, -0.00866699219f, 0.56552124f, 0.453887939f, -0.010345459f, -0.00897216797f, 0.558319092f, 0.461456299f, -0.0104064941f, -0.00921630859f, 0.551055908f, 0.469024658f, -0.0104064941f, -0.00946044922f, 0.543731689f, 0.476593018f, -0.0104064941f, -0.00967407227f, 0.536407471f, 0.484130859f, -0.0103759766f, -0.00985717773f, 0.529022217f, 0.491668701f, -0.0103759766f, -0.0100097656f, 0.521606445f, 0.499176025f, -0.0103149414f, -0.0101318359f, 0.514160156f, 0.50668335f, -0.0102539062f, -0.0102539062f, 0.50668335f, 0.514160156f, -0.0101318359f, -0.0103149414f, 0.499176025f, 0.521606445f, -0.0100097656f, -0.0103759766f, 0.491668701f, 0.529022217f, -0.00985717773f, -0.0103759766f, 0.484130859f, 0.536407471f, -0.00967407227f, -0.0104064941f, 0.476593018f, 0.543731689f, -0.00946044922f, -0.0104064941f, 0.469024658f, 0.551055908f, -0.00921630859f, -0.0104064941f, 0.461456299f, 0.558319092f, -0.00897216797f, -0.010345459f, 0.453887939f, 0.56552124f, -0.00866699219f, -0.0102844238f, 0.44631958f, 0.572662354f, -0.00833129883f, -0.0102233887f, 0.438751221f, 0.579772949f, -0.00796508789f, -0.0101318359f, 0.431213379f, 0.586853027f, -0.00756835938f, -0.0100097656f, 0.42364502f, 0.593841553f, -0.00714111328f, -0.00991821289f, 0.416107178f, 0.600769043f, -0.00665283203f, -0.00979614258f, 0.408599854f, 0.607635498f, -0.0061340332f, -0.00964355469f, 0.401092529f, 0.614440918f, -0.0055847168f, -0.0094909668f, 0.393615723f, 0.621154785f, -0.00497436523f, -0.00933837891f, 0.386138916f, 0.6277771f, -0.00436401367f, -0.00921630859f, 0.378692627f, 0.634338379f, -0.00369262695f, -0.00903320312f, 0.371276855f, 0.640838623f, -0.00296020508f, -0.00885009766f, 0.363891602f, 0.647216797f, -0.00216674805f, -0.00863647461f, 0.356567383f, 0.653533936f, -0.00134277344f, -0.00845336914f, 0.349243164f, 0.659729004f, -0.00048828125f, -0.00827026367f, 0.34197998f, 0.66583252f, 0.000457763672f, -0.0080871582f, 0.334777832f, 0.671844482f, 0.00143432617f, -0.00787353516f, 0.327606201f, 0.677734375f, 0.00247192383f, -0.00762939453f, 0.320465088f, 0.683563232f, 0.00357055664f, -0.00741577148f, 0.31338501f, 0.68927002f, 0.00469970703f, -0.00723266602f, 0.306335449f, 0.694854736f, 0.00592041016f, -0.00701904297f, 0.299346924f, 0.700317383f, 0.00720214844f, -0.00677490234f, 0.292449951f, 0.705657959f, 0.0085144043f, -0.0065612793f, 0.285583496f, 0.710906982f, 0.00988769531f, -0.00637817383f, 0.278778076f, 0.716003418f, 0.0113220215f, -0.00616455078f, 0.272033691f, 0.721008301f, 0.0128173828f, -0.00592041016f, 0.265350342f, 0.725860596f, 0.0144042969f, -0.00570678711f, 0.258728027f, 0.73059082f, 0.0160522461f, -0.00552368164f, 0.252197266f, 0.735198975f, 0.017791748f, -0.00531005859f, 0.245727539f, 0.739654541f, 0.0195617676f, -0.00506591797f, 0.239318848f, 0.743988037f, 0.0213928223f, -0.00485229492f, 0.233001709f, 0.748168945f, 0.0233154297f, -0.00466918945f, 0.226745605f, 0.752197266f, 0.0252990723f, -0.00445556641f, 0.220550537f, 0.756103516f, 0.0273742676f, -0.00427246094f, 0.214447021f, 0.759857178f, 0.029510498f, -0.00405883789f, 0.208435059f, 0.76348877f, 0.0317382812f, -0.00387573242f, 0.202484131f, 0.766937256f, 0.0340270996f, -0.00369262695f, 0.196594238f, 0.770233154f, 0.0364074707f, -0.00350952148f, 0.190826416f, 0.773376465f, 0.0388793945f, -0.00332641602f, 0.185119629f, 0.776367188f, 0.0414123535f, -0.00314331055f, 0.179504395f, 0.779205322f, 0.0440063477f, -0.00299072266f, 0.173980713f, 0.781890869f, 0.0467224121f, -0.00280761719f, 0.168518066f, 0.784423828f, 0.0494995117f, -0.0026550293f, 0.16317749f, 0.786743164f, 0.0523681641f, -0.00247192383f, 0.157897949f, 0.78894043f, 0.0553283691f, -0.00231933594f, 0.152709961f, 0.790985107f, 0.0583496094f, -0.00219726562f, 0.147613525f, 0.79284668f, 0.0614929199f, -0.00204467773f, 0.142608643f, 0.794525146f, 0.0646972656f, -0.00192260742f, 0.137695312f, 0.796051025f, 0.0679626465f, -0.00177001953f, 0.132873535f, 0.797424316f, 0.0713500977f, -0.00164794922f, 0.128143311f, 0.798614502f, 0.074798584f, -0.00152587891f, 0.123474121f, 0.799621582f, 0.0783691406f, -0.00140380859f, 0.118927002f, 0.800476074f, 0.08203125f, -0.00128173828f, 0.114471436f, 0.801177979f, 0.0857849121f, -0.00115966797f, 0.110107422f, 0.801696777f, 0.0895996094f, -0.00103759766f, 0.105804443f, 0.802032471f, 0.0935058594f, -0.0009765625f, 0.101593018f, 0.802215576f, 0.0975036621f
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
    lis r10, lbl_801A6FF8@ha
    lfd f9, lbl_801A6FF8@l(r10)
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
    lis r12, lbl_80128190@ha
    addi r12, r12, lbl_80128190@l
    li r9, 0xa0
    mtctr r9
L_80024F18:
    rlwinm r10, r4, 7, 21, 27
    addc r4, r4, r6
    add r10, r10, r12
    mcrxr cr0
    lfs f5, 0x0(r10)
    beq L_80024F60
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
    bdnz L_80024F18
    b L_80024FCC
L_80024F60:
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
    bne+ L_80024F98
    mr r5, r7
L_80024F98:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz L_80024FC4
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b L_80024F18
L_80024FC4:
    fctiwz f10, f10
    stfiwx f10, r26, r30
L_80024FCC:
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
    AXFXChorus *c = (AXFXChorus *)((u8 *)info - offsetof(AXFXChorus, unk_6c));
    const s32 *ring = (const s32 *)c->unk_70;
    s32 *out = (s32 *)c->unk_6c;
    s32 *last = c->unk_74;
    f32 s0 = last[0], s1 = last[1], s2 = last[2], s3 = ring[c->unk_7c];
    s32 i;

    for (i = 0; i < 160; i++) {
        const f32 *h = &lbl_80128190[((c->unk_78 & 0xF) << 3 | c->unk_78 >> 29) * 4];
        u32 position = c->unk_78 + c->unk_80;
        s32 steps = whole + (position < c->unk_78);

        c->unk_78 = position;
        out[i] = (s32)(h[0] * s0 + h[1] * s1 + h[2] * s2 + h[3] * s3);
        while (steps-- > 0) {
            if (++c->unk_7c == c->trigger) c->unk_7c = c->target;
            s0 = s1;
            s1 = s2;
            s2 = s3;
            s3 = ring[c->unk_7c];
        }
    }
    last[0] = s0;
    last[1] = s1;
    last[2] = s2;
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
    lis r10, lbl_801A6FF8@ha
    lfd f9, lbl_801A6FF8@l(r10)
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
    lis r12, lbl_80128190@ha
    addi r12, r12, lbl_80128190@l
    li r9, 0xa0
    mtctr r9
L_800250B0:
    rlwinm r10, r4, 7, 21, 27
    addc r4, r4, r6
    add r10, r10, r12
    mcrxr cr0
    addi r5, r5, 0x1
    lfs f5, 0x0(r10)
    beq L_8002512C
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
    bne+ L_80025100
    mr r5, r7
L_80025100:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz L_800251B0
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b L_800250B0
L_8002512C:
    cmpw r5, r8
    lfs f6, 0x4(r10)
    bne+ L_8002513C
    mr r5, r7
L_8002513C:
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
    bne+ L_80025184
    mr r5, r7
L_80025184:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz L_800251B0
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b L_800250B0
L_800251B0:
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

u32 AXFXChorusSettings(AXFXChorus *arg0);

s32 AXFXChorusInit(AXFXChorus *c) {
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

s32 AXFXChorusShutdown(AXFXChorus *arg0) {
    u32 t0;
    t0 = OSDisableInterrupts();
    __AXFXFree(arg0->lastLeft[0]);
    OSRestoreInterrupts(t0);
    return 1;
}

u32 AXFXChorusSettings(AXFXChorus *arg0) {
    u32 t0;

#if VERSION == VERSION_PAL
    if (arg0->baseDelay < 5 || arg0->baseDelay > 15 || arg0->variation < 0 || arg0->variation > 5 || arg0->period < 500 || arg0->period > 10000) {
        return 0;
    }
#endif

    t0 = OSDisableInterrupts();
    arg0->unk_5c = 0x140 - ((arg0->baseDelay - 5) * 32);
    arg0->unk_58 = 0;
    arg0->unk_5c = (arg0->unk_5c + ((arg0->currentLast - 1) * 160)) % 480;
    arg0->unk_68 = (((arg0->period / 5) + 1) & ~1);
    arg0->unk_64 = arg0->unk_68 / 2;
    arg0->unk_60 = (arg0->variation << 16) / (arg0->unk_68 * 5);
    OSRestoreInterrupts(t0);
    return 1;
}

void AXFXChorusCallback(AXFXChorusSrc *arg0, AXFXChorus *arg1) {
    u8 v5;

    u32 *v12;
    u32 *v13;
    u32 *v14;
    u32 *v15;
    u32 *v16;
    u32 *v17;
    u32 v11;
    s32 v43;

    v15 = arg0->unk_0;
    v16 = arg0->unk_4;
    v17 = arg0->unk_8;
    v5 = (arg1->currentLast + 1) % 3;
    v12 = (u32 *)arg1->lastLeft[v5];
    v13 = (u32 *)arg1->lastRight[v5];
    v14 = (u32 *)arg1->lastSur[v5];
    for (v11 = 0; v11 < 160; v11++) {
        *v12++ = *v15++;
        *v13++ = *v16++;
        *v14++ = *v17++;
    }
    arg1->unk_84 = ((arg1->unk_60 >> 16) + 1);
    arg1->unk_80 = ((arg1->unk_60 & 0xFFFF) << 16);
    if (--arg1->unk_64 == 0) {
        arg1->unk_64 = arg1->unk_68;
        arg1->unk_60 = (-arg1->unk_60);
    }
    for (v43 = 0; (u32)v43 < 3; v43++) {
        arg1->unk_7c = arg1->unk_5c;
        arg1->unk_78 = arg1->unk_58;
        switch (v43) {
        case 0:
            arg1->unk_70 = (u32 *)arg1->lastLeft[0];
            arg1->unk_6c = arg0->unk_0;
            arg1->unk_74 = arg1->oldLeft;
            break;
        case 1:
            arg1->unk_70 = (u32 *)arg1->lastRight[0];
            arg1->unk_6c = arg0->unk_4;
            arg1->unk_74 = arg1->oldRight;
            break;
        case 2:
            arg1->unk_70 = (u32 *)arg1->lastSur[0];
            arg1->unk_6c = arg0->unk_8;
            arg1->unk_74 = arg1->oldSur;
            break;
        }
        switch (arg1->unk_84) {
        case 0:
            do_src1(&arg1->unk_6c);
            break;
        case 1:
            do_src2(&arg1->unk_6c);
            break;
        }
    }
    arg1->unk_5c = arg1->unk_7c % 480;
    arg1->unk_58 = arg1->unk_78;
    arg1->currentLast = v5;
}
