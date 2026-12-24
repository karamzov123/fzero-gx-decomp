#include "msl/math_functions.h"
#include "types.h"
#include "dolphin/axfx.h"
#include "msl/string.h"
#include "version.h"
#include <dolphin/os.h>

/* The C follows zeldaret/tp (CC0, state/sdkimports/licenses/tp.txt). */

/* Name the reviewed assembly body below (config/original_assembly.json) uses for it. */
typedef AXFX_REVSTD_WORK Fn800244C8_ReverbStd;

extern void *(*__AXFXAlloc)(u32 bytes);
extern void (*__AXFXFree)(void *p);

static void ReverbSTDFree(AXFX_REVSTD_WORK* rv);

static s32 lens[4] = {
    0x000006FD,
    0x000007CF,
    0x000001B1,
    0x00000095,
};

static void DLsetdelay(AXFX_REVSTD_DELAYLINE* dl, s32 lag) {
    dl->outPoint = dl->inPoint - (lag * 4);
    while (dl->outPoint < 0) {
        dl->outPoint += dl->length;
    }
}

static int DLcreate(AXFX_REVSTD_DELAYLINE* dl, s32 max_length) {
    dl->length = (max_length * 4);
    dl->inputs = __AXFXAlloc(max_length << 2);
#if VERSION == VERSION_PAL
    if (dl->inputs == NULL) {
        return 0;
    }
#endif

    memset(dl->inputs, 0, max_length << 2);
    dl->lastOutput = 0.0f;
    DLsetdelay(dl, max_length >> 1);
    dl->inPoint = 0;
    dl->outPoint = 0;
    return 1;
}

static void DLdelete(AXFX_REVSTD_DELAYLINE* dl) {
    __AXFXFree(dl->inputs);
}

static int ReverbSTDCreate(AXFX_REVSTD_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 predelay) {
    u8 i;
    u8 k;

    if ((coloration < 0.0f ) || (coloration > 1.0f ) 
     || (time       < 0.01f) || (time       > 10.0f) 
     || (mix        < 0.0f ) || (mix        > 1.0f ) 
     || (damping    < 0.0f ) || (damping    > 1.0f ) 
     || (predelay   < 0.0f ) || (predelay   > 0.1f )) {
        return 0;
    }

    memset(rv, 0, sizeof(AXFX_REVSTD_WORK));

    for (k = 0; k < 3; k++) {
        for (i = 0; i < 2; i++) {
#if VERSION == VERSION_PAL
            if (DLcreate(&rv->C[i + (k * 2)], lens[i] + 2) == 0) {
                ReverbSTDFree(rv);
                return 0;
            }
#else
            DLcreate(&rv->C[i + (k * 2)], lens[i] + 2);
#endif
            DLsetdelay(&rv->C[i + (k * 2)], lens[i]);
            rv->combCoef[i + (k * 2)] = powf(10.0f, (lens[i] * -3) / (32000.0f * time));
        }

        for (i = 0; i < 2; i++) {
#if VERSION == VERSION_PAL
            if (DLcreate(&rv->AP[i + (k * 2)], lens[i + 2] + 2) == 0) {
                ReverbSTDFree(rv);
                return 0;
            }
#else
            DLcreate(&rv->AP[i + (k * 2)], lens[i + 2] + 2);
#endif
            DLsetdelay(&rv->AP[i + (k * 2)], lens[i + 2]);
        }
        rv->lpLastout[k] = 0.0f;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));

    if (0.0f != predelay) {
        rv->preDelayTime = (32000.0f * predelay);
        for (i = 0; i < 3; i++) {
            rv->preDelayLine[i] = __AXFXAlloc(rv->preDelayTime * 4);
#if VERSION == VERSION_PAL
            if (rv->preDelayLine[i] == NULL) {
                ReverbSTDFree(rv);
                return 0;
            }
#endif
            
            memset(rv->preDelayLine[i], 0, rv->preDelayTime * 4);
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for (i = 0; i < 3; i++) {
            rv->preDelayPtr[i] = 0;
            rv->preDelayLine[i] = 0;
        }
    }

    return 1;
}

static const f32 value0_3 = 0.3f;
static const f32 value0_6 = 0.6f;
static const f64 i2fMagic = 4503601774854144.0;

/* Dolphin SDK axfx/reverb_std.c: the per-frame reverb kernel is a CodeWarrior asm function
 * in the original (hand-scheduled FPR code with its own stmw/stfd frame and the 2^52
 * int-to-float bias); the rest is C. */
#ifdef __MWERKS__
asm void HandleReverb_reverb_std(register s32 *input, register Fn800244C8_ReverbStd *rv) {
    nofralloc
    stwu r1, -0x90(r1)
    stmw r17, 0x8(r1)
    stfd f14, 0x58(r1)
    stfd f15, 0x60(r1)
    stfd f16, 0x68(r1)
    stfd f17, 0x70(r1)
    stfd f18, 0x78(r1)
    stfd f19, 0x80(r1)
    stfd f20, 0x88(r1)
    lis r31, value0_3@ha
    lfs f6, value0_3@l(r31)
    lis r31, value0_6@ha
    lfs f9, value0_6@l(r31)
    lis r31, i2fMagic@ha
    lfd f5, i2fMagic@l(r31)
    lfs f2, 0xf0(r4)
    lfs f11, 0x11c(r4)
    lfs f8, 0x118(r4)
    fmuls f3, f8, f9
    fsubs f4, f9, f3
    lis r30, 0x4330
    stw r30, 0x50(r1)
    li r5, 0x0
channel_loop:
    slwi r31, r5, 3
    add r31, r31, r4
    lfs f19, 0xf4(r31)
    lfs f20, 0xf8(r31)
    slwi r31, r5, 2
    add r31, r31, r4
    lfs f7, 0x10c(r31)
    lwz r27, 0x124(r31)
    lwz r28, 0x130(r31)
    lwz r31, 0x120(r4)
    subi r22, r31, 0x1
    slwi r22, r22, 2
    add r22, r22, r27
    cmpwi cr7, r31, 0x0
    mulli r31, r5, 0x28
    addi r29, r4, 0x78
    add r29, r29, r31
    addi r30, r4, 0x0
    add r30, r30, r31
    lwz r21, 0x0(r29)
    lwz r20, 0x4(r29)
    lwz r19, 0x14(r29)
    lwz r18, 0x18(r29)
    lfs f15, 0x10(r29)
    lfs f16, 0x24(r29)
    lwz r26, 0x8(r29)
    lwz r25, 0x1c(r29)
    lwz r7, 0xc(r29)
    lwz r8, 0x20(r29)
    lwz r12, 0x0(r30)
    lwz r11, 0x4(r30)
    lwz r10, 0x14(r30)
    lwz r9, 0x18(r30)
    lfs f17, 0x10(r30)
    lfs f18, 0x24(r30)
    lwz r24, 0x8(r30)
    lwz r23, 0x1c(r30)
    lwz r17, 0xc(r30)
    lwz r6, 0x20(r30)
    lwz r30, 0x0(r3)
    xoris r30, r30, 0x8000
    stw r30, 0x54(r1)
    lfd f12, 0x50(r1)
    fsubs f12, f12, f5
    li r31, 0x9f
    mtctr r31
sample_loop:
    fmr f13, f12
    beq cr7, predelay_done
    lfs f13, 0x0(r28)
    addi r28, r28, 0x4
    cmpw r28, r22
    stfs f12, -0x4(r28)
    bne+ predelay_done
    mr r28, r27
predelay_done:
    fmadds f8, f19, f15, f13
    lwzu r29, 0x4(r3)
    fmadds f9, f20, f16, f13
    stfsx f8, r7, r21
    addi r21, r21, 0x4
    stfsx f9, r8, r19
    lfsx f14, r7, r20
    addi r20, r20, 0x4
    lfsx f16, r8, r18
    cmpw r21, r26
    cmpw cr1, r20, r26
    addi r19, r19, 0x4
    addi r18, r18, 0x4
    fmr f15, f14
    cmpw cr5, r19, r25
    fadds f14, f14, f16
    cmpw cr6, r18, r25
    bne+ comb0_in_checked
    li r21, 0x0
comb0_in_checked:
    xoris r29, r29, 0x8000
    fmadds f9, f2, f17, f14
    bne+ cr1, comb0_out_checked
    li r20, 0x0
comb0_out_checked:
    stw r29, 0x54(r1)
    bne+ cr5, comb1_in_checked
    li r19, 0x0
comb1_in_checked:
    stfsx f9, r17, r12
    fnmsubs f14, f2, f9, f17
    addi r12, r12, 0x4
    bne+ cr6, comb1_out_checked
    li r18, 0x0
comb1_out_checked:
    lfsx f17, r17, r11
    cmpw cr5, r12, r24
    addi r11, r11, 0x4
    cmpw cr6, r11, r24
    bne+ cr5, allpass0_in_checked
    li r12, 0x0
allpass0_in_checked:
    bne+ cr6, allpass0_out_checked
    li r11, 0x0
allpass0_out_checked:
    fmuls f14, f14, f6
    lfd f10, 0x50(r1)
    fmadds f14, f11, f7, f14
    fmadds f9, f2, f18, f14
    fmr f7, f14
    stfsx f9, r6, r10
    fnmsubs f14, f2, f9, f18
    fmuls f8, f4, f12
    lfsx f18, r6, r9
    addi r10, r10, 0x4
    addi r9, r9, 0x4
    fmadds f14, f3, f14, f8
    cmpw cr5, r10, r23
    cmpw cr6, r9, r23
    fctiwz f14, f14
    bne+ cr5, allpass1_in_checked
    li r10, 0x0
allpass1_in_checked:
    bne+ cr6, allpass1_out_checked
    li r9, 0x0
allpass1_out_checked:
    li r31, -0x4
    fsubs f12, f10, f5
    stfiwx f14, r3, r31
    bdnz sample_loop
    fmr f13, f12
    beq cr7, tail_predelay_done
    lfs f13, 0x0(r28)
    addi r28, r28, 0x4
    cmpw r28, r22
    stfs f12, -0x4(r28)
    bne+ tail_predelay_done
    mr r28, r27
tail_predelay_done:
    fmadds f8, f19, f15, f13
    fmadds f9, f20, f16, f13
    stfsx f8, r7, r21
    addi r21, r21, 0x4
    stfsx f9, r8, r19
    lfsx f14, r7, r20
    addi r20, r20, 0x4
    lfsx f16, r8, r18
    cmpw r21, r26
    cmpw cr1, r20, r26
    addi r19, r19, 0x4
    addi r18, r18, 0x4
    fmr f15, f14
    cmpw cr5, r19, r25
    fadds f14, f14, f16
    cmpw cr6, r18, r25
    bne+ tail_comb0_in_checked
    li r21, 0x0
tail_comb0_in_checked:
    fmadds f9, f2, f17, f14
    bne+ cr1, tail_comb0_out_checked
    li r20, 0x0
tail_comb0_out_checked:
    bne+ cr5, tail_comb1_in_checked
    li r19, 0x0
tail_comb1_in_checked:
    stfsx f9, r17, r12
    fnmsubs f14, f2, f9, f17
    addi r12, r12, 0x4
    bne+ cr6, tail_comb1_out_checked
    li r18, 0x0
tail_comb1_out_checked:
    lfsx f17, r17, r11
    cmpw cr5, r12, r24
    addi r11, r11, 0x4
    cmpw cr6, r11, r24
    bne+ cr5, tail_allpass0_in_checked
    li r12, 0x0
tail_allpass0_in_checked:
    bne+ cr6, tail_allpass0_out_checked
    li r11, 0x0
tail_allpass0_out_checked:
    fmuls f14, f14, f6
    fmadds f14, f11, f7, f14
    mulli r31, r5, 0x28
    fmadds f9, f2, f18, f14
    fmr f7, f14
    addi r29, r4, 0x78
    add r29, r29, r31
    stfsx f9, r6, r10
    fnmsubs f14, f2, f9, f18
    fmuls f8, f4, f12
    lfsx f18, r6, r9
    addi r10, r10, 0x4
    addi r9, r9, 0x4
    fmadds f14, f3, f14, f8
    cmpw cr5, r10, r23
    cmpw cr6, r9, r23
    fctiwz f14, f14
    bne+ cr5, tail_allpass1_in_checked
    li r10, 0x0
tail_allpass1_in_checked:
    bne+ cr6, tail_allpass1_out_checked
    li r9, 0x0
tail_allpass1_out_checked:
    addi r30, r4, 0x0
    add r30, r30, r31
    stfiwx f14, r0, r3
    stw r21, 0x0(r29)
    stw r20, 0x4(r29)
    stw r19, 0x14(r29)
    stw r18, 0x18(r29)
    addi r3, r3, 0x4
    stfs f15, 0x10(r29)
    stfs f16, 0x24(r29)
    slwi r31, r5, 2
    add r31, r31, r4
    addi r5, r5, 0x1
    stw r12, 0x0(r30)
    stw r11, 0x4(r30)
    stw r10, 0x14(r30)
    stw r9, 0x18(r30)
    cmpwi r5, 0x3
    stfs f17, 0x10(r30)
    stfs f18, 0x24(r30)
    stfs f7, 0x10c(r31)
    stw r28, 0x130(r31)
    bne channel_loop
    lfd f14, 0x58(r1)
    lfd f15, 0x60(r1)
    lfd f16, 0x68(r1)
    lfd f17, 0x70(r1)
    lfd f18, 0x78(r1)
    lfd f19, 0x80(r1)
    lfd f20, 0x88(r1)
    lmw r17, 0x8(r1)
    addi r1, r1, 0x90
    blr
}
#else
#define AXFX_HOST_LINE AXFX_REVSTD_DELAYLINE
#include "dol/axfx_host.h"

/* The three channels lie one after the other, 160 samples each, and are changed in place: a
   pre-delay, two combs, an all-pass filter, a low-pass and a second all-pass. */
void HandleReverb_reverb_std(s32 *input, Fn800244C8_ReverbStd *rv) {
    f32 g = rv->allPassCoeff;
    f32 wet = rv->level * value0_6;
    f32 dry = value0_6 - wet;
    s32 channel;
    s32 i;

    for (channel = 0; channel < 3; channel++) {
        AXFX_REVSTD_DELAYLINE *ap = &rv->AP[channel * 2];
        AXFX_REVSTD_DELAYLINE *comb = &rv->C[channel * 2];

        for (i = 0; i < 160; i++, input++) {
            f32 in = *input;
            f32 x = in;
            f32 sum;

            if (rv->preDelayTime != 0) {
                f32 *p = rv->preDelayPtr[channel];

                x = *p;
                *p++ = in;
                if (p == rv->preDelayLine[channel] + (rv->preDelayTime - 1)) p = rv->preDelayLine[channel];
                rv->preDelayPtr[channel] = p;
            }
            sum = axfx_comb(&comb[0], rv->combCoef[channel * 2], x);
            sum += axfx_comb(&comb[1], rv->combCoef[channel * 2 + 1], x);
            sum = axfx_all_pass(&ap[0], g, sum) * value0_3;
            sum += rv->damping * rv->lpLastout[channel];
            rv->lpLastout[channel] = sum;
            *input = (s32)(wet * axfx_all_pass(&ap[1], g, sum) + dry * in);
        }
    }
}
#endif

#if VERSION == VERSION_PAL
static void ReverbSTDFree(AXFX_REVSTD_WORK* rv) {
    u8 i;

    for (i = 0; i < 6; i++) {
        if (rv->AP[i].inputs != 0) {
            DLdelete(&rv->AP[i]);
            rv->AP[i].inputs = NULL;
        }
    }

    for (i = 0; i < 6; i++) {
        if (rv->C[i].inputs != 0) {
            DLdelete(&rv->C[i]);
            rv->C[i].inputs = NULL;
        }
    }

    if (rv->preDelayTime) {
        for (i = 0; i < 3; i++) {
            if (rv->preDelayLine[i] != 0) {
                __AXFXFree(rv->preDelayLine[i]);
                rv->preDelayLine[i] = NULL;
            }
        }
    }
}
#else
static void ReverbSTDFree(AXFX_REVSTD_WORK* rv) {
    u8 i;

    for (i = 0; i < 6; i++) {
        DLdelete(&rv->AP[i]);
    }

    for (i = 0; i < 6; i++) {
        DLdelete(&rv->C[i]);
    }

    if (rv->preDelayTime) {
        for (i = 0; i < 3; i++) {
            __AXFXFree(rv->preDelayLine[i]);
        }
    }
}
#endif

int AXFXReverbStdInit(AXFX_REVERBSTD* rev) {
    int ret;
    BOOL old;

    old = OSDisableInterrupts();
    rev->tempDisableFX = 0;
    ret = ReverbSTDCreate(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay);
    OSRestoreInterrupts(old);
    return ret;
}

int AXFXReverbStdShutdown(AXFX_REVERBSTD* rev) {
    BOOL old;

    old = OSDisableInterrupts();
    ReverbSTDFree(&rev->rv);
    OSRestoreInterrupts(old);
    return 1;
}

static void ReverbSTDCallback(s32* left, s32* right, s32* surround, AXFX_REVSTD_WORK* rv) {
    HandleReverb_reverb_std(left, rv);
}

void AXFXReverbStdCallback(AXFX_BUFFERUPDATE* bufferUpdate, AXFX_REVERBSTD* reverb) {
    if (reverb->tempDisableFX == 0) {
        ReverbSTDCallback(bufferUpdate->left, bufferUpdate->right, bufferUpdate->surround, &reverb->rv);
    }
}
