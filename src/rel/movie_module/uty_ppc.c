#include "sofdec/uty_ppc.h"

#ifdef __MWERKS__
/* Original Gekko GQR restore/save leaves; see the movie GQR assembly audit. */
asm void fn_12_33664(const u32 saved[8]) {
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

asm void fn_12_33698(u32 saved[8]) {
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
void fn_12_33664(const u32 saved[8]) {
    (void)saved;
}

void fn_12_33698(u32 saved[8]) {
    (void)saved;
}
#endif

extern void *fn_12_3310C(const void *, u32);
extern int fn_12_32EAC(void *, s32 *);
extern void fn_12_330E0(void *);
extern int fn_12_321E8(void *, s32 *);

void UTY_GetHeaderInfo(const void *data, u32 size, MwsHeaderInf *inf) {
    s32 value;
    s32 result;
    void *movie;
    s32 output;
    int i;

    inf->field_1C = -1;
    if (size < 0x800 || data == 0) {
        return;
    }
    for (i = 2; i <= 3; i++) {
        movie = fn_12_3310C((const u8 *)data + (i - 1) * 0x800,
                            size - (i - 1) * 0x800);
        if (movie == 0) {
            continue;
        }
        if (fn_12_32EAC(movie, &value) == 0 || value == 0) {
            fn_12_330E0(movie);
            continue;
        }
        if (fn_12_321E8(movie, &result) == 0) {
            output = -1;
        } else {
            output = result;
        }
        inf->field_1C = output;
        fn_12_330E0(movie);
        return;
    }
}
