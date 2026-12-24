/* Dolphin SDK AX studio parameter block: the depop sums of the nine mix buses. Follows zeldaret/tp
   (CC0, libs/dolphin/src/ax/AXSPB.c, state/sdkimports/licenses/tp.txt). */
#include "types.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/ax.h"

AXSPB __AXStudio __attribute__((aligned(32))); /* __AXStudio */

s32 __AXSpbABS; /* __AXSpbABS */
s32 __AXSpbABR; /* __AXSpbABR */
s32 __AXSpbABL; /* __AXSpbABL */
s32 __AXSpbAAS; /* __AXSpbAAS */
s32 __AXSpbAAR; /* __AXSpbAAR */
s32 __AXSpbAAL; /* __AXSpbAAL */
s32 __AXSpbAS; /* __AXSpbAS */
s32 __AXSpbAR; /* __AXSpbAR */
s32 __AXSpbAL; /* __AXSpbAL */

uintptr_t __AXGetStudio(void) {
    return (uintptr_t)&__AXStudio;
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
    __AXDepopFade(&__AXSpbAL, (void *)&__AXStudio.dpopLHi, &__AXStudio.dpopLDelta);
    __AXDepopFade(&__AXSpbAR, (void *)&__AXStudio.dpopRHi, &__AXStudio.dpopRDelta);
    __AXDepopFade(&__AXSpbAS, (void *)&__AXStudio.dpopSHi, &__AXStudio.dpopSDelta);
    __AXDepopFade(&__AXSpbAAL, (void *)&__AXStudio.dpopALHi, &__AXStudio.dpopALDelta);
    __AXDepopFade(&__AXSpbAAR, (void *)&__AXStudio.dpopARHi, &__AXStudio.dpopARDelta);
    __AXDepopFade(&__AXSpbAAS, (void *)&__AXStudio.dpopASHi, &__AXStudio.dpopASDelta);
    __AXDepopFade(&__AXSpbABL, (void *)&__AXStudio.dpopBLHi, &__AXStudio.dpopBLDelta);
    __AXDepopFade(&__AXSpbABR, (void *)&__AXStudio.dpopBRHi, &__AXStudio.dpopBRDelta);
    __AXDepopFade(&__AXSpbABS, (void *)&__AXStudio.dpopBSHi, &__AXStudio.dpopBSDelta);
    DCFlushRange(&__AXStudio, sizeof(__AXStudio));
}

void __AXSPBInit(void) {
    __AXSpbAL = __AXSpbAR = __AXSpbAS = __AXSpbAAL = __AXSpbAAR = __AXSpbAAS = __AXSpbABL =
        __AXSpbABR = __AXSpbABS = 0;
}

void __AXSPBQuit(void) {
}

void __AXDepopVoice(AXPB *p) {
    __AXSpbAL += p->dpop.aL;
    __AXSpbAAL += p->dpop.aAuxAL;
    __AXSpbABL += p->dpop.aAuxBL;
    __AXSpbAR += p->dpop.aR;
    __AXSpbAAR += p->dpop.aAuxAR;
    __AXSpbABR += p->dpop.aAuxBR;
    __AXSpbAS += p->dpop.aS;
    __AXSpbAAS += p->dpop.aAuxAS;
    __AXSpbABS += p->dpop.aAuxBS;
}
