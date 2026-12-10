#include "types.h"
#include "ppc_intrinsics.h"
extern s32 memcmp(u32, const char *, s32);
extern s32 strncmp(const char *s1, const char *s2, size_t n);

const char lbl_12_rodata_0[] __attribute__((aligned(8))) = "\nCRI SUD/GC Ver.0.02 Build:May  9 2003 15:19:52\n";
const char lbl_12_rodata_34[] __attribute__((aligned(4))) = "D";
const char lbl_12_rodata_38[] __attribute__((aligned(4))) = "C";
const char lbl_12_rodata_3C[] __attribute__((aligned(4))) = "<";
const char lbl_12_rodata_40[] __attribute__((aligned(4))) = "<SUDPS_>";

extern s32 lbl_12_bss_0;
extern const void *lbl_12_bss_4;



__declspec(section ".data") const void *lbl_12_bss_4 __attribute__((aligned(4)));



__declspec(section ".data") s32 lbl_12_bss_0 __attribute__((aligned(32)));

/* --- rel/movie_module/fn_12_4D4.c --- */

void fn_12_4D4(u32 movie, s32 count, u32 *result, u32 *duration) {
    s32 i;
    u32 p;

    p = movie;
    *result = 0;
    *duration = 0;
    if (movie == 0 || count <= 0) {
        return;
    }
    i = 0;
    while (i < count) {
        if (memcmp(p, lbl_12_rodata_3C, 1) == 0 &&
            memcmp(p, lbl_12_rodata_40, 8) == 0) {
            *result = p;
            *duration = (*result == 0) ? 0 : 20;
        }
        p++;
        i++;
    }
}

/* --- rel/movie_module/fn_12_59C.c --- */

s32 fn_12_59C(void *movie, s32 index) {
    if (movie == 0 || index < 0) {
        return 0;
    }
    return strncmp( (const char *)(void *)((char *)movie + 0x13), lbl_12_rodata_38, 1) == 0;
}

/* --- rel/movie_module/fn_12_5EC.c --- */
/* --- rel/movie_module/fn_12_5EC.c --- */
/* --- rel/movie_module/fn_12_5EC.c --- */

u32 fn_12_5EC(u32 arg0, u32 arg1) {
    u32 v0;
    u32 t0;
    v0 = arg0;
    if (arg0 == 0 || (s32)arg1 < 0) {
    v0 = 0;
    } else {
    v0 += 18;
    t0 = ((u32)strncmp( (const char *)(u32)(v0), lbl_12_rodata_34, 1));
    v0 = t0;
    v0 = ((u32)PPC_CNTLZW(v0) >> 5);
    }
    return v0;
}

/* --- rel/movie_module/fn_12_63C.c --- */

void fn_12_63C(void) {
    if (lbl_12_bss_0 > 0) {
        lbl_12_bss_0--;
    }
}

/* --- rel/movie_module/fn_12_65C.c --- */

void fn_12_65C(void) {
    if (lbl_12_bss_0 < 1) {
        lbl_12_bss_4 = &lbl_12_rodata_0;
        lbl_12_bss_0 = lbl_12_bss_0 + 1;
    }
}
