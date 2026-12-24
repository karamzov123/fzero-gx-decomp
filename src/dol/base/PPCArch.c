#include <dolphin/base/PPCArch.h>

/* Dolphin SDK base/PPCArch.c. The register accessors are CodeWarrior asm functions in the
 * original (privileged mfspr/mtspr/mtmsr and sc, no compiler frame); the FPSCR accessors and
 * PPCDisableSpeculation are C. */

#ifdef __MWERKS__
asm u32 PPCMfmsr(void) {
    nofralloc
    mfmsr r3
    blr
}
#else
u32 PPCMfmsr(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMtmsr(register u32 newMSR) {
    nofralloc
    mtmsr newMSR
    blr
}
#else
void PPCMtmsr(u32 newMSR) { (void)newMSR; }
#endif

#ifdef __MWERKS__
asm u32 PPCMfhid0(void) {
    nofralloc
    mfspr r3, HID0
    blr
}
#else
u32 PPCMfhid0(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMthid0(register u32 newHID0) {
    nofralloc
    mtspr HID0, newHID0
    blr
}
#else
void PPCMthid0(u32 newHID0) { (void)newHID0; }
#endif

#ifdef __MWERKS__
asm u32 PPCMfl2cr(void) {
    nofralloc
    mfspr r3, L2CR
    blr
}
#else
u32 PPCMfl2cr(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMtl2cr(register u32 newL2cr) {
    nofralloc
    mtspr L2CR, newL2cr
    blr
}
#else
void PPCMtl2cr(u32 newL2cr) { (void)newL2cr; }
#endif

#ifdef __MWERKS__
asm void PPCMtdec(register u32 newDec) {
    nofralloc
    mtdec newDec
    blr
}
#else
void PPCMtdec(u32 newDec) { (void)newDec; }
#endif

#ifdef __MWERKS__
asm void PPCSync(void) {
    nofralloc
    sc
    blr
}
#else
void PPCSync(void) {  }
#endif

#ifdef __MWERKS__
asm void PPCHalt(void) {
    nofralloc
    sync
loop:
    nop
    li r3, 0
    nop
    b loop
}
#else
void PPCHalt(void) {  }
#endif

#ifdef __MWERKS__
asm void PPCMtmmcr0(register u32 newMmcr0) {
    nofralloc
    mtspr MMCR0, newMmcr0
    blr
}
#else
void PPCMtmmcr0(u32 newMmcr0) { (void)newMmcr0; }
#endif

#ifdef __MWERKS__
asm void PPCMtmmcr1(register u32 newMmcr1) {
    nofralloc
    mtspr MMCR1, newMmcr1
    blr
}
#else
void PPCMtmmcr1(u32 newMmcr1) { (void)newMmcr1; }
#endif

#ifdef __MWERKS__
asm u32 PPCMfpmc1(void) {
    nofralloc
    mfspr r3, PMC1
    blr
}
#else
u32 PPCMfpmc1(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMtpmc1(register u32 newPmc1) {
    nofralloc
    mtspr PMC1, newPmc1
    blr
}
#else
void PPCMtpmc1(u32 newPmc1) { (void)newPmc1; }
#endif

#ifdef __MWERKS__
asm u32 PPCMfpmc2(void) {
    nofralloc
    mfspr r3, PMC2
    blr
}
#else
u32 PPCMfpmc2(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMtpmc2(register u32 newPmc2) {
    nofralloc
    mtspr PMC2, newPmc2
    blr
}
#else
void PPCMtpmc2(u32 newPmc2) { (void)newPmc2; }
#endif

#ifdef __MWERKS__
asm u32 PPCMfpmc3(void) {
    nofralloc
    mfspr r3, PMC3
    blr
}
#else
u32 PPCMfpmc3(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMtpmc3(register u32 newPmc3) {
    nofralloc
    mtspr PMC3, newPmc3
    blr
}
#else
void PPCMtpmc3(u32 newPmc3) { (void)newPmc3; }
#endif

#ifdef __MWERKS__
asm u32 PPCMfpmc4(void) {
    nofralloc
    mfspr r3, PMC4
    blr
}
#else
u32 PPCMfpmc4(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMtpmc4(register u32 newPmc4) {
    nofralloc
    mtspr PMC4, newPmc4
    blr
}
#else
void PPCMtpmc4(u32 newPmc4) { (void)newPmc4; }
#endif

union FpscrUnion {
    f64 f;
    struct {
        u32 fpscr_pad;
        u32 fpscr;
    } u;
};

u32 PPCMffpscr(void) {
    union FpscrUnion m;

#ifdef __MWERKS__
    asm {
        mffs f31
        stfd f31, m.f
    }
#else
    m.u.fpscr = 0;
#endif
    return m.u.fpscr;
}

void PPCMtfpscr(register u32 newFPSCR) {
    union FpscrUnion m;

#ifdef __MWERKS__
    asm {
        li r4, 0
        stw r4, m.u.fpscr_pad
        stw newFPSCR, m.u.fpscr
        lfd f31, m.f
        mtfsf 255, f31
    }
#endif
}

#ifdef __MWERKS__
asm u32 PPCMfhid2(void) {
    nofralloc
    mfspr r3, HID2
    blr
}
#else
u32 PPCMfhid2(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMthid2(register u32 newHID2) {
    nofralloc
    mtspr HID2, newHID2
    blr
}
#else
void PPCMthid2(u32 newHID2) { (void)newHID2; }
#endif

#ifdef __MWERKS__
asm u32 PPCMfwpar(void) {
    nofralloc
    sync
    mfspr r3, WPAR
    blr
}
#else
u32 PPCMfwpar(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void PPCMtwpar(register u32 newWPAR) {
    nofralloc
    mtspr WPAR, newWPAR
    blr
}
#else
void PPCMtwpar(u32 newWPAR) { (void)newWPAR; }
#endif

void PPCDisableSpeculation(void) {
    PPCMthid0(PPCMfhid0() | HID0_SPD);
}

#ifdef __MWERKS__
asm void PPCSetFpNonIEEEMode(void) {
    nofralloc
    mtfsb1 29
    blr
}
#else
void PPCSetFpNonIEEEMode(void) {  }
#endif
