#include "types.h"
#include "msl/string.h"
#include "version.h"
#include <dolphin/os.h>

/* The C follows zeldaret/tp (CC0, state/sdkimports/licenses/tp.txt).
 * Built with -fp_contract off, a build setting of the whole library: reverb_std.c
 * needs it too, and chorus.c, delay.c and axfx.c compile to the same code under it. */

typedef struct AXFX_REVHI_DELAYLINE {
    /* 0x00 */ s32 inPoint;
    /* 0x04 */ s32 outPoint;
    /* 0x08 */ s32 length;
    /* 0x0C */ f32* inputs;
    /* 0x10 */ f32 lastOutput;
} AXFX_REVHI_DELAYLINE;

typedef struct AXFX_REVHI_WORK {
    /* 0x000 */ AXFX_REVHI_DELAYLINE AP[9];
    /* 0x0B4 */ AXFX_REVHI_DELAYLINE C[9];
    /* 0x168 */ f32 allPassCoeff;
    /* 0x16C */ f32 combCoef[9];
    /* 0x190 */ f32 lpLastout[3];
    /* 0x19C */ f32 level;
    /* 0x1A0 */ f32 damping;
    /* 0x1A4 */ s32 preDelayTime;
    /* 0x1A8 */ f32 crosstalk;
    /* 0x1AC */ f32* preDelayLine[3];
    /* 0x1B8 */ f32* preDelayPtr[3];
} AXFX_REVHI_WORK;

typedef struct AXFX_REVERBHI {
    /* 0x000 */ AXFX_REVHI_WORK rv;
    /* 0x1C4 */ u8 tempDisableFX;
    /* 0x1C8 */ f32 coloration;
    /* 0x1CC */ f32 mix;
    /* 0x1D0 */ f32 time;
    /* 0x1D4 */ f32 damping;
    /* 0x1D8 */ f32 preDelay;
    /* 0x1DC */ f32 crosstalk;
} AXFX_REVERBHI;

typedef struct AXFX_BUFFERUPDATE {
    /* 0x00 */ s32* left;
    /* 0x04 */ s32* right;
    /* 0x08 */ s32* surround;
} AXFX_BUFFERUPDATE;

extern void *(*__AXFXAlloc)(u32 bytes);
extern void (*__AXFXFree)(void *p);
extern f32 powf(f32, f32);

static void ReverbHIFree(AXFX_REVHI_WORK* rv);

static s32 lbl_80128160[8] = {
    0x000006FD,
    0x000007CF,
    0x0000091D,
    0x000001B1,
    0x00000095,
    0x0000002F,
    0x00000049,
    0x00000043
};

static void DLsetdelay(AXFX_REVHI_DELAYLINE* dl, s32 lag) {
    dl->outPoint = dl->inPoint - (lag * 4);
    while (dl->outPoint < 0) {
        dl->outPoint += dl->length;
    }
}

static int DLcreate(AXFX_REVHI_DELAYLINE* dl, s32 max_length) {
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

static void DLdelete(AXFX_REVHI_DELAYLINE* dl) {
    __AXFXFree(dl->inputs);
}

static int ReverbHICreate(AXFX_REVHI_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay, f32 crosstalk) {
    u8 i;
    u8 k;

    if ((coloration < 0.0f ) || (coloration > 1.0f )
     || (time       < 0.01f) || (time       > 10.0f)
     || (mix        < 0.0f ) || (mix        > 1.0f )
     || (crosstalk  < 0.0f ) || (crosstalk  > 1.0f )
     || (damping    < 0.0f ) || (damping    > 1.0f )
     || (preDelay   < 0.0f ) || (preDelay   > 0.1f )) {
        return 0;
    }

    memset(rv, 0, sizeof(AXFX_REVHI_WORK));

    for (k = 0; k < 3; k++) {
        for (i = 0; i < 3; i++) {
#if VERSION == VERSION_PAL
            if (DLcreate(&rv->C[i + (k * 3)], lbl_80128160[i] + 2) == 0) {
                ReverbHIFree(rv);
                return 0;
            }
#else
            DLcreate(&rv->C[i + (k * 3)], lbl_80128160[i] + 2);
#endif

            DLsetdelay(&rv->C[i + (k * 3)], lbl_80128160[i]);
            rv->combCoef[i + (k * 3)] = powf(10.0f, (lbl_80128160[i] * -3) / (32000.0f * time));
        }

        for (i = 0; i < 2; i++) {
#if VERSION == VERSION_PAL
            if (DLcreate(&rv->AP[i + (k * 3)], lbl_80128160[i + 3] + 2) == 0) {
                ReverbHIFree(rv);
                return 0;
            }
#else
            DLcreate(&rv->AP[i + (k * 3)], lbl_80128160[i + 3] + 2);
#endif
            DLsetdelay(&rv->AP[i + (k * 3)], lbl_80128160[i + 3]);
        }

#if VERSION == VERSION_PAL
        if (DLcreate(&rv->AP[2 + (k * 3)], lbl_80128160[k + 5] + 2) == 0) {
            ReverbHIFree(rv);
            return 0;
        }
#else
        DLcreate(&rv->AP[2 + (k * 3)], lbl_80128160[k + 5] + 2);
#endif
        DLsetdelay(&rv->AP[2 + (k * 3)], lbl_80128160[k + 5]);
        rv->lpLastout[k] = 0.0f;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->crosstalk = crosstalk;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));

    if (0.0f != preDelay) {
        rv->preDelayTime = (32000.0f * preDelay);
        for(i = 0; i < 3; i++) {
            rv->preDelayLine[i] = __AXFXAlloc(rv->preDelayTime * 4);
#if VERSION == VERSION_PAL
            if (rv->preDelayLine[i] == NULL) {
                ReverbHIFree(rv);
                return 0;
            }
#endif

            memset(rv->preDelayLine[i], 0, rv->preDelayTime * 4);
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for(i = 0; i < 3; i++) {
            rv->preDelayPtr[i] = 0;
            rv->preDelayLine[i] = 0;
        }
    }

    return 1;
}

/* The SDK's constants for the asm kernels below (the int-to-float magic, 1.0, 0.3 and 0.6). */
static const f64 lbl_801A6FA8 = 4503601774854144.0;
static const f32 lbl_801A6FB0 = 1.0f;
static const f32 lbl_801A6FB4 = 0.3f;
static const f32 lbl_801A6FB8 = 0.6f;

/* Dolphin SDK axfx/reverb_hi.c: the cross-talk and reverb kernels are CodeWarrior asm
 * functions in the original (hand-scheduled FPR code with their own frames and the 2^52
 * int-to-float bias); the rest is C. */
#ifdef __MWERKS__
asm void DoCrossTalk(register u32 left, register u32 right, register f32 a, register f32 b) {
    nofralloc
    stwu r1, -0x30(r1)
    stfd f14, 0x28(r1)
    lis r5, lbl_801A6FA8@ha
    lfd f0, lbl_801A6FA8@l(r5)
    lis r5, 0x4330
    stw r5, 0x8(r1)
    stw r5, 0x10(r1)
    stw r5, 0x18(r1)
    stw r5, 0x20(r1)
    ps_merge00 f3, f2, f1
    ps_merge00 f4, f1, f2
    lis r5, lbl_801A6FB0@ha
    lfs f5, lbl_801A6FB0@l(r5)
    li r5, 0x4f
    mtctr r5
    li r10, -0x8
    li r11, -0x4
    ps_muls0 f4, f4, f5
    lwz r6, 0x0(r3)
    lwz r7, 0x0(r4)
    xoris r6, r6, 0x8000
    lwz r8, 0x4(r3)
    xoris r7, r7, 0x8000
    lwz r9, 0x4(r4)
    xoris r8, r8, 0x8000
    stw r6, 0xc(r1)
    xoris r9, r9, 0x8000
    stw r7, 0x14(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x24(r1)
    lfd f5, 0x8(r1)
    lfd f6, 0x10(r1)
    fsubs f5, f5, f0
    lfd f7, 0x18(r1)
    fsubs f6, f6, f0
    lfd f8, 0x20(r1)
    fsubs f7, f7, f0
    fsubs f8, f8, f0
L_80023C08:
    ps_merge00 f9, f5, f6
    lwzu r6, 0x8(r3)
    ps_merge00 f10, f7, f8
    lwzu r7, 0x8(r4)
    xoris r6, r6, 0x8000
    lwz r8, 0x4(r3)
    ps_mul f11, f9, f3
    xoris r7, r7, 0x8000
    ps_mul f12, f9, f4
    lwz r9, 0x4(r4)
    ps_mul f13, f10, f3
    xoris r8, r8, 0x8000
    ps_mul f14, f10, f4
    stw r6, 0xc(r1)
    ps_sum0 f11, f11, f11, f11
    xoris r9, r9, 0x8000
    ps_sum0 f12, f12, f12, f12
    stw r7, 0x14(r1)
    ps_sum0 f13, f13, f13, f13
    stw r8, 0x1c(r1)
    ps_sum0 f14, f14, f14, f14
    stw r9, 0x24(r1)
    fctiw f11, f11
    lfd f5, 0x8(r1)
    fctiw f12, f12
    lfd f6, 0x10(r1)
    fctiw f13, f13
    fsubs f5, f5, f0
    fctiw f14, f14
    lfd f7, 0x18(r1)
    stfiwx f11, r10, r3
    fsubs f6, f6, f0
    stfiwx f12, r10, r4
    lfd f8, 0x20(r1)
    stfiwx f13, r11, r3
    fsubs f7, f7, f0
    stfiwx f14, r11, r4
    fsubs f8, f8, f0
    bdnz L_80023C08
    ps_merge00 f9, f5, f6
    addi r3, r3, 0x8
    ps_merge00 f10, f7, f8
    addi r4, r4, 0x8
    ps_mul f11, f9, f3
    ps_mul f12, f9, f4
    ps_mul f13, f10, f3
    ps_mul f14, f10, f4
    ps_sum0 f11, f11, f11, f11
    ps_sum0 f12, f12, f12, f12
    ps_sum0 f13, f13, f13, f13
    ps_sum0 f14, f14, f14, f14
    fctiw f11, f11
    fctiw f12, f12
    fctiw f13, f13
    fctiw f14, f14
    stfiwx f11, r10, r3
    stfiwx f12, r10, r4
    stfiwx f13, r11, r3
    stfiwx f14, r11, r4
    lfd f14, 0x28(r1)
    addi r1, r1, 0x30
    blr
}
#else
static s32 host_round(f32 x) { /* to nearest, as fctiw */
    return (s32)(((f64)x + 6755399441055744.0) - 6755399441055744.0);
}

/* Mixes a share of each channel into the other. */
void DoCrossTalk(uintptr_t left, uintptr_t right, f32 a, f32 b) {
    s32 *l = (s32 *)left;
    s32 *r = (s32 *)right;
    s32 i;

    for (i = 0; i < 160; i++) {
        f32 x = l[i];
        f32 y = r[i];

        l[i] = host_round(x * b + y * a);
        r[i] = host_round(x * a + y * b);
    }
}
#endif

#ifdef __MWERKS__
asm void HandleReverb_reverb_hi(register u32 input, register u32 rv, register u32 channel) {
    nofralloc
    stwu r1, -0xc0(r1)
    stmw r14, 0x8(r1)
    stfd f14, 0x60(r1)
    stfd f15, 0x68(r1)
    stfd f16, 0x70(r1)
    stfd f17, 0x78(r1)
    stfd f18, 0x80(r1)
    stfd f19, 0x88(r1)
    stfd f20, 0x90(r1)
    stfd f21, 0x98(r1)
    stfd f22, 0xa0(r1)
    stfd f23, 0xa8(r1)
    stfd f24, 0xb0(r1)
    stfd f25, 0xb8(r1)
    stw r5, 0x50(r1)
    stw r4, 0x54(r1)
    lis r31, lbl_801A6FB4@ha
    lfs f6, lbl_801A6FB4@l(r31)
    lis r31, lbl_801A6FB8@ha
    lfs f9, lbl_801A6FB8@l(r31)
    lis r31, lbl_801A6FA8@ha
    lfd f5, lbl_801A6FA8@l(r31)
    lfs f2, 0x168(r4)
    lfs f15, 0x1a0(r4)
    lfs f8, 0x19c(r4)
    fmuls f3, f8, f9
    fsubs f4, f9, f3
    slwi r30, r5, 1
    add r30, r30, r5
    mulli r31, r30, 0x14
    addi r29, r4, 0xb4
    add r29, r29, r31
    addi r27, r4, 0x0
    add r27, r27, r31
    slwi r31, r30, 2
    add r31, r31, r4
    lfs f22, 0x16c(r31)
    lfs f23, 0x170(r31)
    lfs f24, 0x174(r31)
    slwi r31, r5, 2
    add r31, r31, r4
    lfs f25, 0x190(r31)
    lwz r31, 0x1a4(r4)
    lis r30, 0x4330
    stw r30, 0x58(r1)
    subi r22, r31, 0x1
    slwi r22, r22, 2
    slwi r28, r5, 2
    add r28, r28, r4
    cmpwi cr7, r31, 0x0
    lwz r21, 0x0(r29)
    lwz r20, 0x4(r29)
    lwz r19, 0x14(r29)
    lwz r18, 0x18(r29)
    lwz r17, 0x28(r29)
    lwz r16, 0x2c(r29)
    lfs f16, 0x10(r29)
    lfs f17, 0x24(r29)
    lfs f18, 0x38(r29)
    lwz r25, 0x8(r29)
    lwz r24, 0x1c(r29)
    lwz r23, 0x30(r29)
    lwz r4, 0xc(r29)
    lwz r5, 0x20(r29)
    lwz r6, 0x34(r29)
    lwz r12, 0x0(r27)
    lwz r11, 0x4(r27)
    lwz r10, 0x14(r27)
    lwz r9, 0x18(r27)
    lwz r8, 0x28(r27)
    lwz r7, 0x2c(r27)
    lfs f19, 0x10(r27)
    lfs f20, 0x24(r27)
    lfs f21, 0x38(r27)
    lwz r15, 0x8(r27)
    lwz r14, 0x1c(r27)
    lwz r30, 0x0(r3)
    xoris r30, r30, 0x8000
    stw r30, 0x5c(r1)
    lfd f12, 0x58(r1)
    fsubs f12, f12, f5
    li r31, 0x9f
    mtctr r31
L_80023E4C:
    fmr f13, f12
    beq cr7, L_80023E7C
    lwz r30, 0x1ac(r28)
    lwz r29, 0x1b8(r28)
    add r31, r22, r30
    addi r29, r29, 0x4
    lfs f13, -0x4(r29)
    cmpw r29, r31
    stfs f12, -0x4(r29)
    bne+ L_80023E78
    mr r29, r30
L_80023E78:
    stw r29, 0x1b8(r30)
L_80023E7C:
    fmadds f8, f22, f16, f13
    lwzu r29, 0x4(r3)
    fmadds f9, f23, f17, f13
    stfsx f8, r4, r21
    addi r21, r21, 0x4
    stfsx f9, r5, r19
    lfsx f14, r4, r20
    addi r20, r20, 0x4
    lfsx f17, r5, r18
    cmpw r21, r25
    cmpw cr1, r20, r25
    addi r19, r19, 0x4
    addi r18, r18, 0x4
    fmr f16, f14
    cmpw cr5, r19, r24
    fadds f14, f14, f17
    cmpw cr6, r18, r24
    bne+ L_80023EC8
    li r21, 0x0
L_80023EC8:
    fmadds f8, f24, f18, f13
    bne+ cr1, L_80023ED4
    li r20, 0x0
L_80023ED4:
    stfsx f8, r6, r17
    addi r17, r17, 0x4
    bne+ cr5, L_80023EE4
    li r19, 0x0
L_80023EE4:
    lfsx f18, r6, r16
    addi r16, r16, 0x4
    cmpw r17, r23
    bne+ cr6, L_80023EF8
    li r18, 0x0
L_80023EF8:
    fadds f14, f14, f18
    cmpw cr1, r16, r23
    lwz r26, 0xc(r27)
    fmadds f9, f2, f19, f14
    bne+ L_80023F10
    li r17, 0x0
L_80023F10:
    bne+ cr1, L_80023F18
    li r16, 0x0
L_80023F18:
    xoris r29, r29, 0x8000
    stfsx f9, r26, r12
    fnmsubs f14, f2, f9, f19
    addi r12, r12, 0x4
    lfsx f19, r26, r11
    cmpw cr5, r12, r15
    addi r11, r11, 0x4
    lwz r26, 0x20(r27)
    cmpw cr6, r11, r15
    fmadds f8, f2, f20, f14
    bne+ cr5, L_80023F48
    li r12, 0x0
L_80023F48:
    stw r29, 0x5c(r1)
    stfsx f8, r26, r10
    fnmsubs f14, f2, f8, f20
    addi r10, r10, 0x4
    bne+ cr6, L_80023F60
    li r11, 0x0
L_80023F60:
    lfsx f20, r26, r9
    cmpw r10, r14
    fmuls f14, f14, f6
    addi r9, r9, 0x4
    cmpw cr1, r9, r14
    lfd f10, 0x58(r1)
    fmadds f14, f15, f25, f14
    bne+ L_80023F84
    li r10, 0x0
L_80023F84:
    lwz r26, 0x34(r27)
    fmadds f9, f2, f21, f14
    fmr f25, f14
    bne+ cr1, L_80023F98
    li r9, 0x0
L_80023F98:
    stfsx f9, r26, r8
    fnmsubs f14, f2, f9, f21
    lwz r31, 0x30(r27)
    fmuls f8, f4, f12
    lfsx f21, r26, r7
    addi r8, r8, 0x4
    addi r7, r7, 0x4
    fmadds f14, f3, f14, f8
    cmpw cr5, r8, r31
    cmpw cr6, r7, r31
    fctiwz f14, f14
    bne+ cr5, L_80023FCC
    li r8, 0x0
L_80023FCC:
    bne+ cr6, L_80023FD4
    li r7, 0x0
L_80023FD4:
    li r31, -0x4
    fsubs f12, f10, f5
    stfiwx f14, r3, r31
    bdnz L_80023E4C
    fmr f13, f12
    beq cr7, L_80024014
    lwz r30, 0x1ac(r28)
    lwz r29, 0x1b8(r28)
    add r31, r22, r30
    addi r29, r29, 0x4
    lfs f13, -0x4(r29)
    cmpw r29, r31
    stfs f12, -0x4(r29)
    bne+ L_80024010
    mr r29, r30
L_80024010:
    stw r29, 0x1b8(r30)
L_80024014:
    fmadds f8, f22, f16, f13
    fmadds f9, f23, f17, f13
    stfsx f8, r4, r21
    addi r21, r21, 0x4
    stfsx f9, r5, r19
    lfsx f14, r4, r20
    addi r20, r20, 0x4
    lfsx f17, r5, r18
    cmpw r21, r25
    cmpw cr1, r20, r25
    addi r19, r19, 0x4
    addi r18, r18, 0x4
    fmr f16, f14
    cmpw cr5, r19, r24
    fadds f14, f14, f17
    cmpw cr6, r18, r24
    bne+ L_8002405C
    li r21, 0x0
L_8002405C:
    fmadds f8, f24, f18, f13
    bne+ cr1, L_80024068
    li r20, 0x0
L_80024068:
    stfsx f8, r6, r17
    addi r17, r17, 0x4
    bne+ cr5, L_80024078
    li r19, 0x0
L_80024078:
    lfsx f18, r6, r16
    addi r16, r16, 0x4
    cmpw r17, r23
    bne+ cr6, L_8002408C
    li r18, 0x0
L_8002408C:
    fadds f14, f14, f18
    cmpw cr1, r16, r23
    lwz r26, 0xc(r27)
    fmadds f9, f2, f19, f14
    bne+ L_800240A4
    li r17, 0x0
L_800240A4:
    bne+ cr1, L_800240AC
    li r16, 0x0
L_800240AC:
    stfsx f9, r26, r12
    fnmsubs f14, f2, f9, f19
    addi r12, r12, 0x4
    lfsx f19, r26, r11
    cmpw cr5, r12, r15
    addi r11, r11, 0x4
    lwz r26, 0x20(r27)
    cmpw cr6, r11, r15
    fmadds f8, f2, f20, f14
    bne+ cr5, L_800240D8
    li r12, 0x0
L_800240D8:
    stfsx f8, r26, r10
    fnmsubs f14, f2, f8, f20
    addi r10, r10, 0x4
    bne+ cr6, L_800240EC
    li r11, 0x0
L_800240EC:
    lfsx f20, r26, r9
    cmpw r10, r14
    fmuls f14, f14, f6
    addi r9, r9, 0x4
    cmpw cr1, r9, r14
    fmadds f14, f15, f25, f14
    bne+ L_8002410C
    li r10, 0x0
L_8002410C:
    lwz r26, 0x34(r27)
    lwz r5, 0x50(r1)
    lwz r4, 0x54(r1)
    fmadds f9, f2, f21, f14
    fmr f25, f14
    bne+ cr1, L_80024128
    li r9, 0x0
L_80024128:
    stfsx f9, r26, r8
    fnmsubs f14, f2, f9, f21
    lwz r29, 0x30(r27)
    fmuls f8, f4, f12
    lfsx f21, r26, r7
    addi r8, r8, 0x4
    addi r7, r7, 0x4
    fmadds f14, f3, f14, f8
    cmpw cr5, r8, r29
    cmpw cr6, r7, r29
    fctiwz f14, f14
    bne+ cr5, L_8002415C
    li r8, 0x0
L_8002415C:
    bne+ cr6, L_80024164
    li r7, 0x0
L_80024164:
    slwi r30, r5, 1
    add r30, r30, r5
    mulli r31, r30, 0x14
    stfiwx f14, r0, r3
    addi r29, r4, 0xb4
    add r29, r29, r31
    stw r21, 0x0(r29)
    stw r20, 0x4(r29)
    stw r19, 0x14(r29)
    stw r18, 0x18(r29)
    stw r17, 0x28(r29)
    stw r16, 0x2c(r29)
    stfs f16, 0x10(r29)
    stfs f17, 0x24(r29)
    stfs f18, 0x38(r29)
    stw r12, 0x0(r27)
    stw r11, 0x4(r27)
    stw r10, 0x14(r27)
    stw r9, 0x18(r27)
    stw r8, 0x28(r27)
    stw r7, 0x2c(r27)
    stfs f19, 0x10(r27)
    stfs f20, 0x24(r27)
    stfs f21, 0x38(r27)
    slwi r31, r5, 2
    add r31, r31, r4
    stfs f25, 0x190(r31)
    lfd f14, 0x60(r1)
    lfd f15, 0x68(r1)
    lfd f16, 0x70(r1)
    lfd f17, 0x78(r1)
    lfd f18, 0x80(r1)
    lfd f19, 0x88(r1)
    lfd f20, 0x90(r1)
    lfd f21, 0x98(r1)
    lfd f22, 0xa0(r1)
    lfd f23, 0xa8(r1)
    lfd f24, 0xb0(r1)
    lfd f25, 0xb8(r1)
    lmw r14, 0x8(r1)
    addi r1, r1, 0xc0
    blr
}
#else
#define AXFX_HOST_LINE AXFX_REVHI_DELAYLINE
#include "dol/axfx_host.h"

/* One channel, 160 samples in place: three combs, two all-pass filters, a low-pass and a third
   all-pass. Retail stores the advanced pre-delay pointer beside the wrong base register, so the
   pre-delay never moves and is one sample long; the stray store itself is left out here. */
void HandleReverb_reverb_hi(uintptr_t input, uintptr_t rv, u32 channel) {
    s32 *buffer = (s32 *)input;
    AXFX_REVHI_WORK *work = (AXFX_REVHI_WORK *)rv;
    AXFX_REVHI_DELAYLINE *ap = &work->AP[channel * 3];
    AXFX_REVHI_DELAYLINE *comb = &work->C[channel * 3];
    f32 *combCoef = &work->combCoef[channel * 3];
    f32 g = work->allPassCoeff;
    f32 wet = work->level * lbl_801A6FB8;
    f32 dry = lbl_801A6FB8 - wet;
    s32 i;

    for (i = 0; i < 160; i++) {
        f32 in = buffer[i];
        f32 x = in;
        f32 sum;

        if (work->preDelayTime != 0) {
            x = *work->preDelayPtr[channel];
            *work->preDelayPtr[channel] = in;
        }
        sum = axfx_comb(&comb[0], combCoef[0], x);
        sum += axfx_comb(&comb[1], combCoef[1], x);
        sum += axfx_comb(&comb[2], combCoef[2], x);
        sum = axfx_all_pass(&ap[0], g, sum);
        sum = axfx_all_pass(&ap[1], g, sum) * lbl_801A6FB4;
        sum += work->damping * work->lpLastout[channel];
        work->lpLastout[channel] = sum;
        buffer[i] = (s32)(wet * axfx_all_pass(&ap[2], g, sum) + dry * in);
    }
}
#endif

#if VERSION == VERSION_PAL
static void ReverbHIFree(AXFX_REVHI_WORK* rv) {
    u8 i;

    for (i = 0; i < 9; i++) {
        if (rv->AP[i].inputs != 0) {
            DLdelete(&rv->AP[i]);
            rv->AP[i].inputs = NULL;
        }
    }

    for (i = 0; i < 9; i++) {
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
static void ReverbHIFree(AXFX_REVHI_WORK* rv) {
    u8 i;

    for (i = 0; i < 9; i++) {
        DLdelete(&rv->AP[i]);
    }

    for (i = 0; i < 9; i++) {
        DLdelete(&rv->C[i]);
    }

    if (rv->preDelayTime) {
        for (i = 0; i < 3; i++) {
            __AXFXFree(rv->preDelayLine[i]);
        }
    }
}
#endif

int AXFXReverbHiInit(AXFX_REVERBHI* rev) {
    int ret;
    BOOL old;

    old = OSDisableInterrupts();
    rev->tempDisableFX = 0;
    ret = ReverbHICreate(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay, rev->crosstalk);
    OSRestoreInterrupts(old);
    return ret;
}

int AXFXReverbHiShutdown(AXFX_REVERBHI* rev) {
    BOOL old;

    old = OSDisableInterrupts();
    ReverbHIFree(&rev->rv);
    OSRestoreInterrupts(old);
    return 1;
}

static void ReverbHICallback(s32* left, s32* right, s32* surround, AXFX_REVHI_WORK* rv) {
    u8 k;

    for (k = 0; k < 3; k++) {
        switch(k) {
        case 0:
            if (0.0f != rv->crosstalk) {
                DoCrossTalk((uintptr_t)left, (uintptr_t)right, 0.5f * rv->crosstalk, 1.0f - (0.5f * rv->crosstalk));
            }
            HandleReverb_reverb_hi((uintptr_t)left, (uintptr_t)rv, 0);
            break;
        case 1:
            HandleReverb_reverb_hi((uintptr_t)right, (uintptr_t)rv, 1);
            break;
        case 2:
            HandleReverb_reverb_hi((uintptr_t)surround, (uintptr_t)rv, 2);
            break;
        }
    }
}

void AXFXReverbHiCallback(AXFX_BUFFERUPDATE* bufferUpdate, AXFX_REVERBHI* reverb) {
    if (reverb->tempDisableFX == 0) {
        ReverbHICallback(bufferUpdate->left, bufferUpdate->right, bufferUpdate->surround, &reverb->rv);
    }
}
