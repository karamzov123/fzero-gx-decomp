/* Dolphin SDK AX studio parameter block: the depop sums of the nine mix buses. Follows zeldaret/tp
   (CC0, libs/dolphin/src/ax/AXSPB.c, state/sdkimports/licenses/tp.txt). */
#include "types.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/ax.h"

AXSPB lbl_80164D20 __attribute__((aligned(32))); /* __AXStudio */

s32 lbl_801A6B58; /* __AXSpbABS */
s32 lbl_801A6B54; /* __AXSpbABR */
s32 lbl_801A6B50; /* __AXSpbABL */
s32 lbl_801A6B4C; /* __AXSpbAAS */
s32 lbl_801A6B48; /* __AXSpbAAR */
s32 lbl_801A6B44; /* __AXSpbAAL */
s32 lbl_801A6B40; /* __AXSpbAS */
s32 lbl_801A6B3C; /* __AXSpbAR */
s32 lbl_801A6B38; /* __AXSpbAL */

uintptr_t __AXGetStudio(void) {
    return (uintptr_t)&lbl_80164D20;
}

void __AXDepopFade(s32 *hostSum, s32 *dspVolume, s16 *dspDelta) {
    int frames;
    s32 delta;

    frames = *hostSum / 160;
    if (frames) {
        delta = *hostSum / 160;
        if (delta > 20) {
            delta = 20;
        }
        if (delta < -20) {
            delta = -20;
        }
        *dspVolume = *hostSum;
        *hostSum -= delta * 160;
        *dspDelta = delta * -1;
        return;
    }
    *hostSum = 0;
    *dspVolume = 0;
    *dspDelta = 0;
}

void __AXPrintStudio(void) {
    __AXDepopFade(&lbl_801A6B38, (void *)&lbl_80164D20.dpopLHi, &lbl_80164D20.dpopLDelta);
    __AXDepopFade(&lbl_801A6B3C, (void *)&lbl_80164D20.dpopRHi, &lbl_80164D20.dpopRDelta);
    __AXDepopFade(&lbl_801A6B40, (void *)&lbl_80164D20.dpopSHi, &lbl_80164D20.dpopSDelta);
    __AXDepopFade(&lbl_801A6B44, (void *)&lbl_80164D20.dpopALHi, &lbl_80164D20.dpopALDelta);
    __AXDepopFade(&lbl_801A6B48, (void *)&lbl_80164D20.dpopARHi, &lbl_80164D20.dpopARDelta);
    __AXDepopFade(&lbl_801A6B4C, (void *)&lbl_80164D20.dpopASHi, &lbl_80164D20.dpopASDelta);
    __AXDepopFade(&lbl_801A6B50, (void *)&lbl_80164D20.dpopBLHi, &lbl_80164D20.dpopBLDelta);
    __AXDepopFade(&lbl_801A6B54, (void *)&lbl_80164D20.dpopBRHi, &lbl_80164D20.dpopBRDelta);
    __AXDepopFade(&lbl_801A6B58, (void *)&lbl_80164D20.dpopBSHi, &lbl_80164D20.dpopBSDelta);
    DCFlushRange(&lbl_80164D20, sizeof(lbl_80164D20));
}

void __AXSPBInit(void) {
    lbl_801A6B38 = lbl_801A6B3C = lbl_801A6B40 = lbl_801A6B44 = lbl_801A6B48 = lbl_801A6B4C = lbl_801A6B50 =
        lbl_801A6B54 = lbl_801A6B58 = 0;
}

void __AXSPBQuit(void) {
}

void __AXDepopVoice(AXPB *p) {
    lbl_801A6B38 += p->dpop.aL;
    lbl_801A6B44 += p->dpop.aAuxAL;
    lbl_801A6B50 += p->dpop.aAuxBL;
    lbl_801A6B3C += p->dpop.aR;
    lbl_801A6B48 += p->dpop.aAuxAR;
    lbl_801A6B54 += p->dpop.aAuxBR;
    lbl_801A6B40 += p->dpop.aS;
    lbl_801A6B4C += p->dpop.aAuxAS;
    lbl_801A6B58 += p->dpop.aAuxBS;
}
