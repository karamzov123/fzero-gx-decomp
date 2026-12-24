#include "sofdec/uty_ppc.h"

#ifdef __MWERKS__
/* Original Gekko GQR restore/save leaves; see the movie GQR assembly audit. */
asm void UTY_RestoreGqr(const u32 saved[8]) {
    nofralloc
    lwz r0, 8(r3)
    lwz r4, 12(r3)
    lwz r5, 16(r3)
    lwz r6, 20(r3)
    lwz r7, 24(r3)
    lwz r3, 28(r3)
    mtspr GQR2, r0
    mtspr GQR3, r4
    mtspr GQR4, r5
    mtspr GQR5, r6
    mtspr GQR6, r7
    mtspr GQR7, r3
    blr
}

asm void UTY_SaveGqr(u32 saved[8]) {
    nofralloc
    mfspr r0, GQR2
    mfspr r4, GQR3
    mfspr r5, GQR4
    mfspr r6, GQR5
    mfspr r7, GQR6
    mfspr r8, GQR7
    stw r0, 8(r3)
    stw r4, 12(r3)
    stw r5, 16(r3)
    stw r6, 20(r3)
    stw r7, 24(r3)
    stw r8, 28(r3)
    blr
}
#else
/* The quantization registers do not exist on a host: there is nothing to keep. */
void UTY_RestoreGqr(const u32 saved[8]) {
    (void)saved;
}

void UTY_SaveGqr(u32 saved[8]) {
    (void)saved;
}
#endif

extern void *SFH_Create(const void *, u32);
extern int SFH_IsSfdHeader(void *, s32 *);
extern void SFH_Destroy(void *);
extern int SFH_AnlyMaxFrmNum(void *, s32 *);

void UTY_GetMaxFrmNum(const void *data, u32 size, MwsHeaderInf *inf) {
    s32 value;
    s32 result;
    void *handle;
    s32 output;
    int i;

    inf->max_frame_number = -1;
    if (size < 0x800 || data == 0) {
        return;
    }
    for (i = 2; i <= 3; i++) {
        handle = SFH_Create((const u8 *)data + (i - 1) * 0x800,
                            size - (i - 1) * 0x800);
        if (handle == 0) {
            continue;
        }
        if (SFH_IsSfdHeader(handle, &value) == 0 || value == 0) {
            SFH_Destroy(handle);
            continue;
        }
        if (SFH_AnlyMaxFrmNum(handle, &result) == 0) {
            output = -1;
        } else {
            output = result;
        }
        inf->max_frame_number = output;
        SFH_Destroy(handle);
        return;
    }
}
